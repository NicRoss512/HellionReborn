/*
 * RealisticSunPlugin - сборка графов материалов солнца (этап Mat_*).
 *
 * Архитектура (решения D3/R2.* из PLAN-MaterialBuilder.md):
 *  - HLSL собирается НА ЛЕТУ из Shaders/Private/Materials/Mat_*.usf
 *    (LoadMat): файлы — источник истины, правки на диске без перекомпиляции C++;
 *  - #include-строки вырезаются: их роль берёт IncludeFilePaths custom-ноды
 *    (/Plugin/RealisticSun/Private/SunNoise.ush, SunCommon.ush);
 *  - слои с EmissiveOut/OpacityOut получают хвост return float4(...);
 *  - сборочные слои (Фотосфера, Оптика) склеивают несколько Mat_* файлов,
 *    return-выражения заменяются на присваивания (ReplaceOrWarn логирует сбой);
 *  - DistanceLOD вставляется в начало WorldPos-слоёв, Debug — ветка в фотосфере;
 *  - индексация входов нод ДЕТЕРМИНИРОВАННАЯ С 0 (AddCustomNode делает Inputs.Reset()).
 *
 * Референсы: клеточная грануляция (DKIST), пятна (NOAO/SDO), стримеры короны
 * (SDO/ESO), H-альфа кайма, нити протуберанцев.
 */
#include "RealisticSunMaterialGenerator.h"

#include "Materials/Material.h"
#include "Materials/MaterialExpressionConstant.h"
#include "Materials/MaterialExpressionCustom.h"
#include "Materials/MaterialExpressionScalarParameter.h"
#include "Materials/MaterialExpressionVectorParameter.h"
#include "Materials/MaterialExpressionWorldPosition.h"
#include "Materials/MaterialExpressionVertexNormalWS.h"
#include "Materials/MaterialExpressionTime.h"
#include "Materials/MaterialExpressionObjectPositionWS.h"
#include "Materials/MaterialExpressionTextureCoordinate.h"
#include "Materials/MaterialExpressionSceneTexture.h"
#include "Materials/MaterialExpressionViewSize.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Interfaces/IPluginManager.h"

// ============================================
// Загрузка Mat_*.usf на лету
// ============================================

// Читает Shaders/Private/Materials/Mat_<LayerName>.usf, вырезает #include-строки.
static FString LoadMat(const TCHAR* LayerName)
{
	static const FString MatDir = FPaths::Combine(
		IPluginManager::Get().FindPlugin(TEXT("RealisticSun"))->GetBaseDir(),
		TEXT("Shaders/Private/Materials"));
	const FString Path = FPaths::Combine(MatDir, FString::Printf(TEXT("Mat_%s.usf"), LayerName));
	FString Code;
	if (!FFileHelper::LoadFileToString(Code, *Path))
	{
		UE_LOG(LogTemp, Error, TEXT("RealisticSun: Mat file not found: %s"), *Path);
		return FString();
	}
	// #include решает IncludeFilePaths ноды — из тела убираем.
	TArray<FString> Lines;
	Code.ParseIntoArrayLines(Lines, false);
	FString Out;
	for (const FString& L : Lines)
	{
		if (L.TrimStart().StartsWith(TEXT("#include")))
		{
			continue;
		}
		Out += L;
		Out += TEXT("\n");
	}
	return Out;
}

// Читает Shaders/Private/Custom/<Name>.ush — Legacy-шейдеры из ветки pre-mat-adaptation.
static FString LoadOld(const TCHAR* Name)
{
	static const FString OldDir = FPaths::Combine(
		IPluginManager::Get().FindPlugin(TEXT("RealisticSun"))->GetBaseDir(),
		TEXT("Shaders/Private/Custom"));
	const FString Path = FPaths::Combine(OldDir, FString::Printf(TEXT("%s.ush"), Name));
	FString Code;
	if (!FFileHelper::LoadFileToString(Code, *Path))
	{
		UE_LOG(LogTemp, Error, TEXT("RealisticSun: old shader snippet not found: %s"), *Path);
		return FString();
	}
	return Code;
}

// Замена с логом: если From не найден — файл правили, сообщаем об ошибке.
static FString ReplaceOrWarn(FString Code, const TCHAR* From, const TCHAR* To, const TCHAR* Ctx)
{
	if (Code.ReplaceInline(From, To) == 0)
	{
		UE_LOG(LogTemp, Error, TEXT("RealisticSun: [%s] pattern not found: %s"), Ctx, From);
	}
	return Code;
}

// Хвост для слоёв с EmissiveOut/OpacityOut.
static FString WithReturn(FString Body)
{
	// Mat_* присваивают EmissiveOut/OpacityOut — объявляем локально.
	static const TCHAR* Decl = TEXT("float3 EmissiveOut = float3(0.0, 0.0, 0.0);\nfloat OpacityOut = 0.0;\n");
	return FString(Decl) + Body + TEXT("\nreturn float4(EmissiveOut, OpacityOut);\n");
}

// DistanceLOD в начало WorldPos-слоёв (входы LODNear/LODFar ноды).
static FString PrependLOD(FString Code)
{
	FString LOD;
	LOD += TEXT("// --- DistanceLOD (Mat_DistanceLOD) ---\n");
	LOD += TEXT("float lodDist = length(WorldPos - CameraWorldPos.xyz);\n");
	LOD += TEXT("float lodFactor = saturate((lodDist - LODNear) / max(LODFar - LODNear, 1.0));\n");
	LOD += TEXT("float effectiveDetail = lerp(1.0, 0.3, lodFactor);\n");
	LOD += TEXT("int effectiveOctaves = (int)lerp(6, 2, lodFactor);\n");
	return LOD + Code;
}

// ============================================
// Сборки слоёв
// ============================================

static FString BuildSurfaceLayerCode()
{
	// Фотосфера: пролог (UV+вращение) + Granulation + Sunspots + LimbDarkening
	// + Blackbody + DistanceLOD + Debug-ветка + склейка.
	FString Code;
	Code += PrependLOD(TEXT(""));
	Code += TEXT("// --- пролог: сферический UV + вращение звезды ---\n");
	Code += TEXT(
		"float3 rel = WorldPos - SunCenter;\n"
		"float3 dir = normalize(rel + float3(1e-5, 0.0, 0.0));\n"
		"float3 Nrm = normalize(Normal);\n"
		"float3 toCam = CameraDir - WorldPos;\n"
		"float3 ViewDir = toCam / max(length(toCam), 1e-5);\n"
		"float mu = saturate(dot(Nrm, ViewDir));\n"
		"float ang = Time * RotationSpeed * 0.0174532925;\n"
		"float2 suv;\n"
		"suv.x = atan2(dir.y, dir.x) * 0.1591549431 + 0.5 + ang * 0.1591549431;\n"
		"suv.y = acos(clamp(dir.z, -1.0, 1.0)) * 0.3183098862;\n\n");

	// Mat_Granulation: UV -> suv, return -> float3 gran
	FString Gran = LoadMat(TEXT("Granulation"));
	Gran = ReplaceOrWarn(Gran, TEXT("UV"), TEXT("suv"), TEXT("Granulation UV"));
	Gran = ReplaceOrWarn(Gran,
		TEXT("return float3(result, edgePattern, superGranulation);"),
		TEXT("float3 gran = float3(result, edgePattern, superGranulation);"),
		TEXT("Granulation return"));
	Code += TEXT("// --- Mat_Granulation ---\n") + Gran + TEXT("\n");
	Code = ReplaceOrWarn(Code,
		TEXT("FBM(spherePos * Scale * 3.0 + 0.2 * float3(sin(Time * Speed * 6.0 + 0.7), sin(Time * Speed * 5.0 + 2.9), sin(Time * Speed * 7.0 + 5.1)), 3, 2.2, 0.45)"),
		TEXT("FBM(spherePos * Scale * 3.0 + float3(0,0,Time * Speed * 0.25), effectiveOctaves, 2.2, 0.45)"),
		TEXT("Granulation FBM"));

	// Mat_Sunspots: UV -> suv, return -> float3 spots
	FString Spots = LoadMat(TEXT("Sunspots"));
	Spots = ReplaceOrWarn(Spots, TEXT("UV"), TEXT("suv"), TEXT("Sunspots UV"));
	Spots = ReplaceOrWarn(Spots,
		TEXT("return float3(totalDark, totalPenumbra, totalFaculae);"),
		TEXT("float3 spots = float3(totalDark, totalPenumbra, totalFaculae);"),
		TEXT("Sunspots return"));
	Code += TEXT("// --- Mat_Sunspots ---\n") + Spots + TEXT("\n");

	// Mat_LimbDarkening: Mu -> mu (Strength = вход LimbStrength)
	FString Limb = LoadMat(TEXT("LimbDarkening"));
	Limb = ReplaceOrWarn(Limb, TEXT("saturate(Mu)"), TEXT("saturate(mu)"), TEXT("LimbDarkening Mu"));
	Limb = ReplaceOrWarn(Limb,
		TEXT("return lerp(1.0, ld, Strength);"),
		TEXT("float limbF = lerp(1.0, ld, Strength);"),
		TEXT("LimbDarkening return"));
	Code += TEXT("// --- Mat_LimbDarkening ---\n") + Limb + TEXT("\n");

	// Mat_BlackbodyColor: return -> float3 bb (Temperature = вход)
	FString BB = LoadMat(TEXT("BlackbodyColor"));
	BB = ReplaceOrWarn(BB,
		TEXT("return BlackbodyColor(Temperature);"),
		TEXT("float3 bb = BlackbodyColor(Temperature);"),
		TEXT("BlackbodyColor return"));
	Code += TEXT("// --- Mat_BlackbodyColor ---\n") + BB + TEXT("\n");

	// Mat_Debug: ветка визуализации (DebugMode = вход), стоит перед склейкой
	FString Dbg = LoadMat(TEXT("Debug"));
	Dbg = ReplaceOrWarn(Dbg, TEXT("granulation"), TEXT("gran.x"), TEXT("Debug granulation"));
	Dbg = ReplaceOrWarn(Dbg, TEXT("sunspotDark"), TEXT("spots.x"), TEXT("Debug sunspotDark"));
	Dbg = ReplaceOrWarn(Dbg, TEXT("limbDark"), TEXT("limbF"), TEXT("Debug limbDark"));
	Dbg = ReplaceOrWarn(Dbg, TEXT("blackbodyColor"), TEXT("bb"), TEXT("Debug blackbody"));
	Dbg = ReplaceOrWarn(Dbg, TEXT("UV"), TEXT("suv"), TEXT("Debug UV"));
	Dbg = ReplaceOrWarn(Dbg, TEXT("Normal"), TEXT("Nrm"), TEXT("Debug Normal"));
	Code += TEXT("// --- Mat_Debug ---\n") + Dbg + TEXT("\n");

	// Склейка (финал фотосферы, сохранён из оттюненного Surface.ush)
	Code += TEXT(
		"// --- склейка фотосферы ---\n"
		"float gmod = (1.0 + (gran.x - 0.55) * 1.6 * Contrast) * (1.0 - 0.45 * gran.y);\n"
		"float umbra = spots.x;\n"
		"float penTex = spots.y;\n"
		"float Tloc = Temperature * (1.0 - 0.38 * umbra - 0.16 * penTex);\n"
		"float sb = pow(saturate(Tloc / max(Temperature, 1.0)), 4.0);\n"
		"gmod = lerp(gmod, 0.9, umbra);\n"
		"float fac = spots.z * FaculaeIntensity;\n"
		"float limb = limbF;\n"
		"float3 col = bb * gmod * sb * limb;\n"
		"col += bb * fac * 0.35;\n"
		"col *= float3(1.0, 0.86, 0.68) * 1.35;\n"
		"col *= EmissiveIntensity;\n"
		"return float4(col, 1.0);\n");
	return Code;
}

static FString BuildCoronaLayerCode()
{
	FString Code = LoadMat(TEXT("Corona"));
	Code = ReplaceOrWarn(Code, TEXT("CameraDir"), TEXT("normalize(CameraDir - WorldPos)"), TEXT("Corona CameraDir"));
	Code = ReplaceOrWarn(Code,
		TEXT("FBM(dir * 5.0 + float3(0, 0, Time * 0.01), 4, 2.0, 0.5)"),
		TEXT("FBM(dir * 5.0 + float3(0, 0, Time * 0.01), effectiveOctaves, 2.0, 0.5)"),
		TEXT("Corona FBM"));
	Code = PrependLOD(Code);
	return WithReturn(Code);
}

static FString BuildChromosphereLayerCode()
{
	FString Code = LoadMat(TEXT("Chromosphere"));
	Code = ReplaceOrWarn(Code, TEXT("CameraDir"), TEXT("normalize(CameraDir - WorldPos)"), TEXT("Chromosphere CameraDir"));
	return WithReturn(PrependLOD(Code));
}

static FString BuildProminenceLayerCode()
{
	FString Code = LoadMat(TEXT("Prominences"));
	Code = ReplaceOrWarn(Code, TEXT("CameraDir"), TEXT("normalize(CameraDir - WorldPos)"), TEXT("Prominence CameraDir"));
	return WithReturn(PrependLOD(Code));
}

static FString BuildOpticalLayerCode()
{
	// Сборка: GodRays + LensFlare в изолированных скоупах, общий sceneColor.
	FString Rays = LoadMat(TEXT("GodRays"));
	Rays = ReplaceOrWarn(Rays,
		TEXT("return float4(sceneColor + color, 1.0);"),
		TEXT("godRays = color;"),
		TEXT("GodRays return"));
	FString Flare = LoadMat(TEXT("LensFlare"));
	Flare = ReplaceOrWarn(Flare,
		TEXT("return float4(sceneColor + flareTotal * activation, 1.0);"),
		TEXT("lensFlare = flareTotal * activation;"),
		TEXT("LensFlare return"));

	FString Code;
	Code += TEXT("float3 godRays = 0.0;\n{\n");
	Code += Rays;
	Code += TEXT("\n}\nfloat3 lensFlare = 0.0;\n{\n");
	Code += Flare;
	Code += TEXT("\n}\n");
	Code += TEXT("float2 outUV = GetDefaultSceneTextureUV(Parameters, 14);\n");
	Code += TEXT("float3 outScene = SceneTextureLookup(outUV, 14, false).rgb;\n");
	Code += TEXT("return float4(outScene + godRays + lensFlare, 1.0);\n");
	return Code;
}

static FString BuildGlowLayerCode()
{
	FString Code = LoadMat(TEXT("Glow"));
	Code = ReplaceOrWarn(Code, TEXT("CameraDir"), TEXT("normalize(CameraDir - WorldPos)"), TEXT("Glow CameraDir"));
	return WithReturn(PrependLOD(Code));
}

static FString BuildFlareLayerCode()
{
	return WithReturn(LoadMat(TEXT("Flare")));
}

static FString BuildCMELayerCode()
{
	FString Code = LoadMat(TEXT("CME"));
	Code = ReplaceOrWarn(Code,
		TEXT("FBM(dir * 8.0 + float3(0, 0, Time * 0.5), 3, 2.0, 0.5)"),
		TEXT("FBM(dir * 8.0 + float3(0, 0, Time * 0.5), effectiveOctaves, 2.0, 0.5)"),
		TEXT("CME FBM"));
	Code = PrependLOD(Code);
	return WithReturn(Code);
}

static FString BuildSolarWindLayerCode()
{
	return WithReturn(LoadMat(TEXT("SolarWind")));
}

namespace
{
	// Создание + добавление в граф выражения (паттерн Add*Helper из генератора).
	template <typename T>
	T* MakeExpr(UMaterial* Material, FVector2D NodePosition)
	{
		T* Node = NewObject<T>(Material);
		Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
		Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);
#if WITH_EDITOR
		Material->GetExpressionCollection().AddExpression(Node);
#endif
		return Node;
	}
}

// ============================================
// Material Graph Builders
// ============================================

void URealisticSunMaterialGenerator::BuildSurfaceMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Фотосфера: Mat_Granulation+Sunspots+LimbDarkening+Blackbody, склейка, Debug, LOD.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Opaque;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = false;

	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionVertexNormalWS* VertexNormal = AddVertexNormal(Material, FVector2D(-600, -60));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, 60));

	UMaterialExpressionVectorParameter* CameraPosParam = AddVectorParameter(
		Material, TEXT("CameraPos"), FLinearColor(0.0f, 0.0f, 100000.0f, 0.0f),
		FVector2D(-600, 180), TEXT("Runtime"));

	UMaterialExpressionScalarParameter* TempParam = AddScalarParameter(Material, TEXT("SurfaceTemperature"), 5778.0f, FVector2D(-600, 300), TEXT("Sun Physics"));
	UMaterialExpressionScalarParameter* GranScaleParam = AddScalarParameter(Material, TEXT("GranulationScale"), 60.0f, FVector2D(-600, 420), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* GranContrastParam = AddScalarParameter(Material, TEXT("GranulationContrast"), 0.35f, FVector2D(-600, 540), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* RotationParam = AddScalarParameter(Material, TEXT("RotationSpeed"), 0.0042f, FVector2D(-600, 660), TEXT("Sun Physics"));
	UMaterialExpressionScalarParameter* GranSpeedParam = AddScalarParameter(Material, TEXT("GranulationSpeed"), 0.8f, FVector2D(-600, 780), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* SpotCountParam = AddScalarParameter(Material, TEXT("Count"), 5.0f, FVector2D(-600, 900), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* SpotSizeParam = AddScalarParameter(Material, TEXT("Size"), 0.03f, FVector2D(-600, 1020), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* SpotDarkParam = AddScalarParameter(Material, TEXT("Darkness"), 1.0f, FVector2D(-600, 1140), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* PenRatioParam = AddScalarParameter(Material, TEXT("PenumbraRatio"), 1.5f, FVector2D(-600, 1260), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* ActivityParam = AddScalarParameter(Material, TEXT("Activity"), 0.5f, FVector2D(-600, 1380), TEXT("Sun Physics"));
	UMaterialExpressionScalarParameter* LimbParam = AddScalarParameter(Material, TEXT("LimbDarkeningStrength"), 0.6f, FVector2D(-600, 1500), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* FacParam = AddScalarParameter(Material, TEXT("FaculaeIntensity"), 0.5f, FVector2D(-600, 1620), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* EmisParam = AddScalarParameter(Material, TEXT("EmissiveIntensity"), 1.0f, FVector2D(-600, 1740), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* DebugParam = AddScalarParameter(Material, TEXT("DebugMode"), 0.0f, FVector2D(-600, 1860), TEXT("Debug"));
	UMaterialExpressionScalarParameter* LODNearParam = AddScalarParameter(Material, TEXT("LODNear"), 1.0e10f, FVector2D(-600, 1980), TEXT("LOD"));
	UMaterialExpressionScalarParameter* LODFarParam = AddScalarParameter(Material, TEXT("LODFar"), 1.0e11f, FVector2D(-600, 2100), TEXT("LOD"));

	FString SurfaceHLSL = BuildSurfaceLayerCode();

	UMaterialExpressionCustom* SurfaceNode = AddCustomNode(
		Material, TEXT("SunSurface"), SurfaceHLSL,
		{
			TEXT("WorldPos"), TEXT("Normal"), TEXT("SunCenter"),
			TEXT("CameraDir"), TEXT("Time"), TEXT("Temperature"),
			TEXT("Scale"), TEXT("Contrast"), TEXT("RotationSpeed"),
			TEXT("Speed"), TEXT("Count"), TEXT("Size"),
			TEXT("Darkness"), TEXT("PenumbraRatio"), TEXT("Activity"),
			TEXT("Strength"), TEXT("FaculaeIntensity"), TEXT("EmissiveIntensity"),
			TEXT("DebugMode"), TEXT("LODNear"), TEXT("LODFar"), TEXT("CameraWorldPos")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4 (return float4)
	);

	if (SurfaceNode)
	{
		SurfaceNode->Inputs[0].Input.Expression = WorldPos;
		SurfaceNode->Inputs[1].Input.Expression = VertexNormal;
		SurfaceNode->Inputs[2].Input.Expression = SunCenter;
		SurfaceNode->Inputs[3].Input.Expression = CameraPosParam;
		SurfaceNode->Inputs[4].Input.Expression = TimeParam;
		SurfaceNode->Inputs[5].Input.Expression = TempParam;
		SurfaceNode->Inputs[6].Input.Expression = GranScaleParam;
		SurfaceNode->Inputs[7].Input.Expression = GranContrastParam;
		SurfaceNode->Inputs[8].Input.Expression = RotationParam;
		SurfaceNode->Inputs[9].Input.Expression = GranSpeedParam;
		SurfaceNode->Inputs[10].Input.Expression = SpotCountParam;
		SurfaceNode->Inputs[11].Input.Expression = SpotSizeParam;
		SurfaceNode->Inputs[12].Input.Expression = SpotDarkParam;
		SurfaceNode->Inputs[13].Input.Expression = PenRatioParam;
		SurfaceNode->Inputs[14].Input.Expression = ActivityParam;
		SurfaceNode->Inputs[15].Input.Expression = LimbParam;
		SurfaceNode->Inputs[16].Input.Expression = FacParam;
		SurfaceNode->Inputs[17].Input.Expression = EmisParam;
		SurfaceNode->Inputs[18].Input.Expression = DebugParam;
		SurfaceNode->Inputs[19].Input.Expression = LODNearParam;
		SurfaceNode->Inputs[20].Input.Expression = LODFarParam;
		SurfaceNode->Inputs[21].Input.Expression = CameraPosParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = SurfaceNode;
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildCoronaMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Корона: Mat_Corona (K/F-корона, стримеры, петли, турбулентность), аддитивно.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionVertexNormalWS* VertexNormal = AddVertexNormal(Material, FVector2D(-600, -60));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, 60));

	UMaterialExpressionVectorParameter* CameraPosParam = AddVectorParameter(
		Material, TEXT("CameraPos"), FLinearColor(0.0f, 0.0f, 100000.0f, 0.0f),
		FVector2D(-600, 180), TEXT("Runtime"));
	UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-600, 300), TEXT("Sun Physics"));

	UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("CoronaIntensity"), 1.0f, FVector2D(-600, 420), TEXT("Corona"));
	UMaterialExpressionScalarParameter* SizeParam = AddScalarParameter(Material, TEXT("CoronaSize"), 2.5f, FVector2D(-600, 540), TEXT("Corona"));
	UMaterialExpressionVectorParameter* ColorParam = AddVectorParameter(
		Material, TEXT("CoronaColor"), FLinearColor(1.0f, 1.0f, 1.0f, 1.0f),
		FVector2D(-600, 660), TEXT("Corona"));
	UMaterialExpressionScalarParameter* StreamerCountParam = AddScalarParameter(Material, TEXT("StreamerCount"), 8.0f, FVector2D(-600, 780), TEXT("Corona"));
	UMaterialExpressionScalarParameter* StreamerLengthParam = AddScalarParameter(Material, TEXT("StreamerLength"), 2.0f, FVector2D(-600, 900), TEXT("Corona"));
	UMaterialExpressionScalarParameter* StreamerWidthParam = AddScalarParameter(Material, TEXT("StreamerWidth"), 0.3f, FVector2D(-600, 1020), TEXT("Corona"));
	UMaterialExpressionScalarParameter* LoopCountParam = AddScalarParameter(Material, TEXT("LoopCount"), 6.0f, FVector2D(-600, 1140), TEXT("Corona"));
	UMaterialExpressionScalarParameter* LoopHeightParam = AddScalarParameter(Material, TEXT("LoopHeight"), 0.5f, FVector2D(-600, 1260), TEXT("Corona"));
	UMaterialExpressionScalarParameter* KFalloffParam = AddScalarParameter(Material, TEXT("KFalloff"), 2.5f, FVector2D(-600, 1380), TEXT("Corona"));
	UMaterialExpressionScalarParameter* FFalloffParam = AddScalarParameter(Material, TEXT("FFalloff"), 3.0f, FVector2D(-600, 1500), TEXT("Corona"));
	UMaterialExpressionScalarParameter* TurbParam = AddScalarParameter(Material, TEXT("Turbulence"), 0.5f, FVector2D(-600, 1620), TEXT("Corona"));
	UMaterialExpressionScalarParameter* ActivityParam = AddScalarParameter(Material, TEXT("Activity"), 0.5f, FVector2D(-600, 1740), TEXT("Sun Physics"));
	UMaterialExpressionScalarParameter* LODNearParam = AddScalarParameter(Material, TEXT("LODNear"), 1.0e10f, FVector2D(-600, 1860), TEXT("LOD"));
	UMaterialExpressionScalarParameter* LODFarParam = AddScalarParameter(Material, TEXT("LODFar"), 1.0e11f, FVector2D(-600, 1980), TEXT("LOD"));

	FString CoronaHLSL = BuildCoronaLayerCode();

	UMaterialExpressionCustom* CoronaNode = AddCustomNode(
		Material, TEXT("SunCorona"), CoronaHLSL,
		{
			TEXT("WorldPos"), TEXT("SunCenter"), TEXT("SunRadius"),
			TEXT("CameraDir"), TEXT("Normal"), TEXT("Time"),
			TEXT("CoronaSize"), TEXT("CoronaIntensity"), TEXT("CoronaColor"),
			TEXT("StreamerCount"), TEXT("StreamerLength"), TEXT("StreamerWidth"),
			TEXT("LoopCount"), TEXT("LoopHeight"), TEXT("KFalloff"),
			TEXT("FFalloff"), TEXT("Turbulence"), TEXT("Activity"),
			TEXT("LODNear"), TEXT("LODFar"), TEXT("CameraWorldPos")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (CoronaNode)
	{
		CoronaNode->Inputs[0].Input.Expression = WorldPos;
		CoronaNode->Inputs[1].Input.Expression = SunCenter;
		CoronaNode->Inputs[2].Input.Expression = SunRadiusParam;
		CoronaNode->Inputs[3].Input.Expression = CameraPosParam;
		CoronaNode->Inputs[4].Input.Expression = VertexNormal;
		CoronaNode->Inputs[5].Input.Expression = TimeParam;
		CoronaNode->Inputs[6].Input.Expression = SizeParam;
		CoronaNode->Inputs[7].Input.Expression = IntensityParam;
		CoronaNode->Inputs[8].Input.Expression = ColorParam;
		CoronaNode->Inputs[9].Input.Expression = StreamerCountParam;
		CoronaNode->Inputs[10].Input.Expression = StreamerLengthParam;
		CoronaNode->Inputs[11].Input.Expression = StreamerWidthParam;
		CoronaNode->Inputs[12].Input.Expression = LoopCountParam;
		CoronaNode->Inputs[13].Input.Expression = LoopHeightParam;
		CoronaNode->Inputs[14].Input.Expression = KFalloffParam;
		CoronaNode->Inputs[15].Input.Expression = FFalloffParam;
		CoronaNode->Inputs[16].Input.Expression = TurbParam;
		CoronaNode->Inputs[17].Input.Expression = ActivityParam;
		CoronaNode->Inputs[18].Input.Expression = LODNearParam;
		CoronaNode->Inputs[19].Input.Expression = LODFarParam;
		CoronaNode->Inputs[20].Input.Expression = CameraPosParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = CoronaNode;
	// аддитивный бленд: непрозрачность 1, яркость целиком в RGB
	Material->GetEditorOnlyData()->Opacity.Expression = AddConstant(Material, 1.0f, FVector2D(600, 260));
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildChromosphereMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Хромосфера: Mat_Chromosphere (Hα свечение + спикулы), аддитивно.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionVertexNormalWS* VertexNormal = AddVertexNormal(Material, FVector2D(-600, -60));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, 60));

	UMaterialExpressionVectorParameter* CameraPosParam = AddVectorParameter(
		Material, TEXT("CameraPos"), FLinearColor(0.0f, 0.0f, 100000.0f, 0.0f),
		FVector2D(-600, 180), TEXT("Runtime"));
	UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-600, 300), TEXT("Sun Physics"));

	UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("ChromosphereIntensity"), 15.0f, FVector2D(-600, 420), TEXT("Chromosphere"));
	UMaterialExpressionVectorParameter* ColorParam = AddVectorParameter(
		Material, TEXT("ChromosphereColor"), FLinearColor(1.0f, 0.15f, 0.05f, 1.0f),
		FVector2D(-600, 540), TEXT("Chromosphere"));
	UMaterialExpressionScalarParameter* SpiculeScaleParam = AddScalarParameter(Material, TEXT("SpiculeScale"), 80.0f, FVector2D(-600, 660), TEXT("Chromosphere"));
	UMaterialExpressionScalarParameter* SpiculeHeightParam = AddScalarParameter(Material, TEXT("SpiculeHeight"), 0.03f, FVector2D(-600, 780), TEXT("Chromosphere"));
	UMaterialExpressionScalarParameter* LODNearParam = AddScalarParameter(Material, TEXT("LODNear"), 1.0e10f, FVector2D(-600, 900), TEXT("LOD"));
	UMaterialExpressionScalarParameter* LODFarParam = AddScalarParameter(Material, TEXT("LODFar"), 1.0e11f, FVector2D(-600, 1020), TEXT("LOD"));

	FString ChromosphereHLSL = BuildChromosphereLayerCode();

	UMaterialExpressionCustom* ChromosphereNode = AddCustomNode(
		Material, TEXT("SunChromosphere"), ChromosphereHLSL,
		{
			TEXT("WorldPos"), TEXT("SunCenter"), TEXT("SunRadius"),
			TEXT("CameraDir"), TEXT("Normal"), TEXT("Time"),
			TEXT("Color"), TEXT("Intensity"),
			TEXT("SpiculeScale"), TEXT("SpiculeHeight"),
			TEXT("LODNear"), TEXT("LODFar"), TEXT("CameraWorldPos")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (ChromosphereNode)
	{
		ChromosphereNode->Inputs[0].Input.Expression = WorldPos;
		ChromosphereNode->Inputs[1].Input.Expression = SunCenter;
		ChromosphereNode->Inputs[2].Input.Expression = SunRadiusParam;
		ChromosphereNode->Inputs[3].Input.Expression = CameraPosParam;
		ChromosphereNode->Inputs[4].Input.Expression = VertexNormal;
		ChromosphereNode->Inputs[5].Input.Expression = TimeParam;
		ChromosphereNode->Inputs[6].Input.Expression = ColorParam;
		ChromosphereNode->Inputs[7].Input.Expression = IntensityParam;
		ChromosphereNode->Inputs[8].Input.Expression = SpiculeScaleParam;
		ChromosphereNode->Inputs[9].Input.Expression = SpiculeHeightParam;
		ChromosphereNode->Inputs[10].Input.Expression = LODNearParam;
		ChromosphereNode->Inputs[11].Input.Expression = LODFarParam;
		ChromosphereNode->Inputs[12].Input.Expression = CameraPosParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = ChromosphereNode;
	Material->GetEditorOnlyData()->Opacity.Expression = AddConstant(Material, 1.0f, FVector2D(600, 260));
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildProminenceMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Протуберанцы: Mat_Prominences (плазменные дуги, curl noise, волокна), аддитивно.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionVertexNormalWS* VertexNormal = AddVertexNormal(Material, FVector2D(-600, -60));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, 60));
	UMaterialExpressionTextureCoordinate* TexCoord = MakeExpr<UMaterialExpressionTextureCoordinate>(Material, FVector2D(-600, -420));

	UMaterialExpressionVectorParameter* CameraPosParam = AddVectorParameter(
		Material, TEXT("CameraPos"), FLinearColor(0.0f, 0.0f, 100000.0f, 0.0f),
		FVector2D(-600, 180), TEXT("Runtime"));
	UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-600, 300), TEXT("Sun Physics"));

	UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("ProminenceIntensity"), 20.0f, FVector2D(-600, 420), TEXT("Prominence"));
	UMaterialExpressionVectorParameter* ColorParam = AddVectorParameter(
		Material, TEXT("ProminenceColor"), FLinearColor(1.0f, 0.3f, 0.1f, 1.0f),
		FVector2D(-600, 540), TEXT("Prominence"));
	UMaterialExpressionScalarParameter* PlasmaSpeedParam = AddScalarParameter(Material, TEXT("PlasmaSpeed"), 0.1f, FVector2D(-600, 660), TEXT("Prominence"));
	UMaterialExpressionScalarParameter* PlasmaScaleParam = AddScalarParameter(Material, TEXT("PlasmaScale"), 5.0f, FVector2D(-600, 780), TEXT("Prominence"));
	UMaterialExpressionScalarParameter* ThicknessParam = AddScalarParameter(Material, TEXT("Thickness"), 0.3f, FVector2D(-600, 900), TEXT("Prominence"));
	UMaterialExpressionScalarParameter* LifePhaseParam = AddScalarParameter(Material, TEXT("LifePhase"), 0.5f, FVector2D(-600, 1020), TEXT("Prominence"));
	UMaterialExpressionScalarParameter* TurbParam = AddScalarParameter(Material, TEXT("Turbulence"), 0.4f, FVector2D(-600, 1140), TEXT("Prominence"));
	UMaterialExpressionScalarParameter* LODNearParam = AddScalarParameter(Material, TEXT("LODNear"), 1.0e10f, FVector2D(-600, 1260), TEXT("LOD"));
	UMaterialExpressionScalarParameter* LODFarParam = AddScalarParameter(Material, TEXT("LODFar"), 1.0e11f, FVector2D(-600, 1380), TEXT("LOD"));

	FString ProminenceHLSL = BuildProminenceLayerCode();

	UMaterialExpressionCustom* ProminenceNode = AddCustomNode(
		Material, TEXT("SunProminence"), ProminenceHLSL,
		{
			TEXT("UV"), TEXT("WorldPos"), TEXT("Normal"),
			TEXT("CameraDir"), TEXT("Time"),
			TEXT("Color"), TEXT("Intensity"),
			TEXT("PlasmaSpeed"), TEXT("PlasmaScale"), TEXT("Thickness"),
			TEXT("LifePhase"), TEXT("Turbulence"),
			TEXT("LODNear"), TEXT("LODFar"), TEXT("CameraWorldPos")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (ProminenceNode)
	{
		ProminenceNode->Inputs[0].Input.Expression = TexCoord;
		ProminenceNode->Inputs[1].Input.Expression = WorldPos;
		ProminenceNode->Inputs[2].Input.Expression = VertexNormal;
		ProminenceNode->Inputs[3].Input.Expression = CameraPosParam;
		ProminenceNode->Inputs[4].Input.Expression = TimeParam;
		ProminenceNode->Inputs[5].Input.Expression = ColorParam;
		ProminenceNode->Inputs[6].Input.Expression = IntensityParam;
		ProminenceNode->Inputs[7].Input.Expression = PlasmaSpeedParam;
		ProminenceNode->Inputs[8].Input.Expression = PlasmaScaleParam;
		ProminenceNode->Inputs[9].Input.Expression = ThicknessParam;
		ProminenceNode->Inputs[10].Input.Expression = LifePhaseParam;
		ProminenceNode->Inputs[11].Input.Expression = TurbParam;
		ProminenceNode->Inputs[12].Input.Expression = LODNearParam;
		ProminenceNode->Inputs[13].Input.Expression = LODFarParam;
		ProminenceNode->Inputs[14].Input.Expression = CameraPosParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = ProminenceNode;
	Material->GetEditorOnlyData()->Opacity.Expression = AddConstant(Material, 1.0f, FVector2D(600, 260));
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildOpticalEffectsMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Пост-процесс: Mat_GodRays (объёмное рассеяние) + Mat_LensFlare (ghosts/halo/starburst).
	// ВАЖНО (SM6): в PostProcess-домене SceneColor недоступен — только
	// SceneTexture = PostProcessInput0. Назначение: PostProcessVolume → blendable.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->MaterialDomain = EMaterialDomain::MD_PostProcess;
	Material->BlendMode = BLEND_Opaque;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = false;

	UMaterialExpressionSceneTexture* SceneTex = MakeExpr<UMaterialExpressionSceneTexture>(Material, FVector2D(-600, -180));
	SceneTex->SceneTextureId = PPI_PostProcessInput0; // ← обязателен для PostProcess-домена

	UMaterialExpressionVectorParameter* SunScreenPosParam = AddVectorParameter(
		Material, TEXT("SunScreenPos"), FLinearColor(0.5f, 0.5f, 0.0f, 0.0f),
		FVector2D(-600, -60), TEXT("Optical"));

	UMaterialExpressionScalarParameter* GodRayIntensity = AddScalarParameter(
		Material, TEXT("GodRayIntensity"), 1.0f, FVector2D(-600, 60), TEXT("God Rays"));
	UMaterialExpressionScalarParameter* RayDecayParam = AddScalarParameter(
		Material, TEXT("RayDecay"), 0.96f, FVector2D(-600, 180), TEXT("God Rays"));
	UMaterialExpressionScalarParameter* RaySamplesParam = AddScalarParameter(
		Material, TEXT("RaySamples"), 48.0f, FVector2D(-600, 300), TEXT("God Rays"));
	UMaterialExpressionScalarParameter* RayDensityParam = AddScalarParameter(
		Material, TEXT("RayDensity"), 0.9f, FVector2D(-600, 420), TEXT("God Rays"));
	UMaterialExpressionVectorParameter* RayColorParam = AddVectorParameter(
		Material, TEXT("RayColor"), FLinearColor(1.0f, 1.0f, 1.0f, 1.0f),
		FVector2D(-600, 540), TEXT("God Rays"));

	UMaterialExpressionScalarParameter* FlareIntensityParam = AddScalarParameter(
		Material, TEXT("FlareIntensity"), 1.0f, FVector2D(-600, 660), TEXT("Lens Flare"));
	UMaterialExpressionScalarParameter* GhostCountParam = AddScalarParameter(
		Material, TEXT("GhostCount"), 4.0f, FVector2D(-600, 780), TEXT("Lens Flare"));
	UMaterialExpressionScalarParameter* GhostSpacingParam = AddScalarParameter(
		Material, TEXT("GhostSpacing"), 0.6f, FVector2D(-600, 900), TEXT("Lens Flare"));
	UMaterialExpressionScalarParameter* HaloRadiusParam = AddScalarParameter(
		Material, TEXT("HaloRadius"), 0.35f, FVector2D(-600, 1020), TEXT("Lens Flare"));
	UMaterialExpressionScalarParameter* HaloThicknessParam = AddScalarParameter(
		Material, TEXT("HaloThickness"), 0.1f, FVector2D(-600, 1140), TEXT("Lens Flare"));
	UMaterialExpressionScalarParameter* ChromaticParam = AddScalarParameter(
		Material, TEXT("ChromaticAberration"), 0.01f, FVector2D(-600, 1260), TEXT("Lens Flare"));
	UMaterialExpressionVectorParameter* FlareColorParam = AddVectorParameter(
		Material, TEXT("FlareColor"), FLinearColor(1.0f, 1.0f, 1.0f, 1.0f),
		FVector2D(-600, 1380), TEXT("Lens Flare"));

	FString OpticalHLSL = BuildOpticalLayerCode();

	UMaterialExpressionCustom* OpticalNode = AddCustomNode(
		Material, TEXT("SolarOpticalEffects"), OpticalHLSL,
		{
			TEXT("SceneColor"), TEXT("SunScreenPosition"),
			TEXT("RayIntensity"), TEXT("RayDecay"), TEXT("RaySamples"),
			TEXT("RayDensity"), TEXT("RayColor"),
			TEXT("FlareIntensity"), TEXT("GhostCount"), TEXT("GhostSpacing"),
			TEXT("HaloRadius"), TEXT("HaloThickness"),
			TEXT("ChromaticAberration"), TEXT("FlareColor")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (OpticalNode)
	{
		OpticalNode->Inputs[0].Input.Expression = SceneTex;
		OpticalNode->Inputs[1].Input.Expression = SunScreenPosParam;
		OpticalNode->Inputs[2].Input.Expression = GodRayIntensity;
		OpticalNode->Inputs[3].Input.Expression = RayDecayParam;
		OpticalNode->Inputs[4].Input.Expression = RaySamplesParam;
		OpticalNode->Inputs[5].Input.Expression = RayDensityParam;
		OpticalNode->Inputs[6].Input.Expression = RayColorParam;
		OpticalNode->Inputs[7].Input.Expression = FlareIntensityParam;
		OpticalNode->Inputs[8].Input.Expression = GhostCountParam;
		OpticalNode->Inputs[9].Input.Expression = GhostSpacingParam;
		OpticalNode->Inputs[10].Input.Expression = HaloRadiusParam;
		OpticalNode->Inputs[11].Input.Expression = HaloThicknessParam;
		OpticalNode->Inputs[12].Input.Expression = ChromaticParam;
		OpticalNode->Inputs[13].Input.Expression = FlareColorParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = OpticalNode;
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildGlowMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Glow: Mat_Glow — мягкая атмосферная ореол-оболочка, аддитивно.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionVertexNormalWS* VertexNormal = AddVertexNormal(Material, FVector2D(-600, -60));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, 60));

	UMaterialExpressionVectorParameter* CameraPosParam = AddVectorParameter(
		Material, TEXT("CameraPos"), FLinearColor(0.0f, 0.0f, 100000.0f, 0.0f),
		FVector2D(-600, 180), TEXT("Runtime"));
	UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-600, 300), TEXT("Sun Physics"));

	UMaterialExpressionScalarParameter* GlowIntensityParam = AddScalarParameter(Material, TEXT("GlowIntensity"), 10.0f, FVector2D(-600, 420), TEXT("Glow"));
	UMaterialExpressionScalarParameter* GlowFalloffParam = AddScalarParameter(Material, TEXT("GlowFalloff"), 3.0f, FVector2D(-600, 540), TEXT("Glow"));
	UMaterialExpressionVectorParameter* GlowColorParam = AddVectorParameter(
		Material, TEXT("GlowColor"), FLinearColor(1.0f, 0.95f, 0.85f, 1.0f),
		FVector2D(-600, 660), TEXT("Glow"));
	UMaterialExpressionScalarParameter* TempParam = AddScalarParameter(Material, TEXT("SurfaceTemperature"), 5778.0f, FVector2D(-600, 780), TEXT("Sun Physics"));
	UMaterialExpressionScalarParameter* LODNearParam = AddScalarParameter(Material, TEXT("LODNear"), 1.0e10f, FVector2D(-600, 900), TEXT("LOD"));
	UMaterialExpressionScalarParameter* LODFarParam = AddScalarParameter(Material, TEXT("LODFar"), 1.0e11f, FVector2D(-600, 1020), TEXT("LOD"));

	FString GlowHLSL = BuildGlowLayerCode();

	UMaterialExpressionCustom* GlowNode = AddCustomNode(
		Material, TEXT("SunGlow"), GlowHLSL,
		{
			TEXT("WorldPos"), TEXT("SunCenter"), TEXT("SunRadius"),
			TEXT("CameraDir"), TEXT("Normal"), TEXT("Time"),
			TEXT("GlowColor"), TEXT("GlowIntensity"), TEXT("GlowFalloff"),
			TEXT("Temperature"),
			TEXT("LODNear"), TEXT("LODFar"), TEXT("CameraWorldPos")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (GlowNode)
	{
		GlowNode->Inputs[0].Input.Expression = WorldPos;
		GlowNode->Inputs[1].Input.Expression = SunCenter;
		GlowNode->Inputs[2].Input.Expression = SunRadiusParam;
		GlowNode->Inputs[3].Input.Expression = CameraPosParam;
		GlowNode->Inputs[4].Input.Expression = VertexNormal;
		GlowNode->Inputs[5].Input.Expression = TimeParam;
		GlowNode->Inputs[6].Input.Expression = GlowColorParam;
		GlowNode->Inputs[7].Input.Expression = GlowIntensityParam;
		GlowNode->Inputs[8].Input.Expression = GlowFalloffParam;
		GlowNode->Inputs[9].Input.Expression = TempParam;
		GlowNode->Inputs[10].Input.Expression = LODNearParam;
		GlowNode->Inputs[11].Input.Expression = LODFarParam;
		GlowNode->Inputs[12].Input.Expression = CameraPosParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = GlowNode;
	Material->GetEditorOnlyData()->Opacity.Expression = AddConstant(Material, 1.0f, FVector2D(600, 260));
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildFlareMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Flare: Mat_Flare — вспышки на поверхности (UV-слой), аддитивно.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionTextureCoordinate* TexCoord = MakeExpr<UMaterialExpressionTextureCoordinate>(Material, FVector2D(-600, -180));

	UMaterialExpressionVectorParameter* PositionParam = AddVectorParameter(
		Material, TEXT("FlarePosition"), FLinearColor(0.5f, 0.5f, 0.0f, 0.0f),
		FVector2D(-600, -60), TEXT("Flare"));
	UMaterialExpressionScalarParameter* PhaseParam = AddScalarParameter(Material, TEXT("FlarePhase"), 0.0f, FVector2D(-600, 60), TEXT("Flare"));
	UMaterialExpressionScalarParameter* SizeParam = AddScalarParameter(Material, TEXT("FlareSize"), 0.05f, FVector2D(-600, 180), TEXT("Flare"));
	UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("FlareIntensity"), 100.0f, FVector2D(-600, 300), TEXT("Flare"));
	UMaterialExpressionVectorParameter* ColorParam = AddVectorParameter(
		Material, TEXT("FlareColor"), FLinearColor(1.0f, 0.9f, 0.7f, 1.0f),
		FVector2D(-600, 420), TEXT("Flare"));
	UMaterialExpressionScalarParameter* RibbonParam = AddScalarParameter(Material, TEXT("FlareRibbonLength"), 0.15f, FVector2D(-600, 540), TEXT("Flare"));

	FString FlareHLSL = BuildFlareLayerCode();

	UMaterialExpressionCustom* FlareNode = AddCustomNode(
		Material, TEXT("SunFlare"), FlareHLSL,
		{
			TEXT("UV"), TEXT("Time"),
			TEXT("FlarePosition"), TEXT("FlarePhase"), TEXT("FlareSize"),
			TEXT("FlareIntensity"), TEXT("FlareColor"), TEXT("RibbonLength")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (FlareNode)
	{
		FlareNode->Inputs[0].Input.Expression = TexCoord;
		FlareNode->Inputs[1].Input.Expression = TimeParam;
		FlareNode->Inputs[2].Input.Expression = PositionParam;
		FlareNode->Inputs[3].Input.Expression = PhaseParam;
		FlareNode->Inputs[4].Input.Expression = SizeParam;
		FlareNode->Inputs[5].Input.Expression = IntensityParam;
		FlareNode->Inputs[6].Input.Expression = ColorParam;
		FlareNode->Inputs[7].Input.Expression = RibbonParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = FlareNode;
	Material->GetEditorOnlyData()->Opacity.Expression = AddConstant(Material, 1.0f, FVector2D(600, 260));
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildCMEMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// CME: Mat_CME — ударная волна, плазменный пузырь, flux rope (применяется к
	// Niagara-мешу/системе, когда ассет будет собран в редакторе), аддитивно.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionVertexNormalWS* VertexNormal = AddVertexNormal(Material, FVector2D(-600, -60));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, 60));

	UMaterialExpressionVectorParameter* CameraPosParam = AddVectorParameter(
		Material, TEXT("CameraPos"), FLinearColor(0.0f, 0.0f, 100000.0f, 0.0f),
		FVector2D(-600, 180), TEXT("Runtime"));
	UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-600, 300), TEXT("Sun Physics"));

	UMaterialExpressionVectorParameter* DirectionParam = AddVectorParameter(
		Material, TEXT("CMEDirection"), FLinearColor(1.0f, 0.0f, 0.0f, 0.0f),
		FVector2D(-600, 420), TEXT("CME"));
	UMaterialExpressionScalarParameter* PhaseParam = AddScalarParameter(Material, TEXT("CMEPhase"), 0.5f, FVector2D(-600, 540), TEXT("CME"));
	UMaterialExpressionScalarParameter* SpeedParam = AddScalarParameter(Material, TEXT("CMESpeed"), 1.0f, FVector2D(-600, 660), TEXT("CME"));
	UMaterialExpressionScalarParameter* SpreadParam = AddScalarParameter(Material, TEXT("CMESpread"), 0.5f, FVector2D(-600, 780), TEXT("CME"));
	UMaterialExpressionVectorParameter* ColorParam = AddVectorParameter(
		Material, TEXT("CMEColor"), FLinearColor(1.0f, 0.8f, 0.5f, 1.0f),
		FVector2D(-600, 900), TEXT("CME"));
	UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("CMEIntensity"), 25.0f, FVector2D(-600, 1020), TEXT("CME"));
	UMaterialExpressionScalarParameter* ShockParam = AddScalarParameter(Material, TEXT("ShockFrontIntensity"), 2.0f, FVector2D(-600, 1140), TEXT("CME"));
	UMaterialExpressionScalarParameter* RopeParam = AddScalarParameter(Material, TEXT("FluxRopeVisibility"), 1.0f, FVector2D(-600, 1260), TEXT("CME"));
	UMaterialExpressionScalarParameter* LODNearParam = AddScalarParameter(Material, TEXT("LODNear"), 1.0e10f, FVector2D(-600, 1380), TEXT("LOD"));
	UMaterialExpressionScalarParameter* LODFarParam = AddScalarParameter(Material, TEXT("LODFar"), 1.0e11f, FVector2D(-600, 1500), TEXT("LOD"));

	FString CMEHLSL = BuildCMELayerCode();

	UMaterialExpressionCustom* CMENode = AddCustomNode(
		Material, TEXT("SunCME"), CMEHLSL,
		{
			TEXT("WorldPos"), TEXT("SunCenter"), TEXT("SunRadius"),
			TEXT("CameraDir"), TEXT("Normal"), TEXT("Time"),
			TEXT("CMEDirection"), TEXT("CMEPhase"), TEXT("CMESpeed"),
			TEXT("CMESpread"), TEXT("CMEColor"), TEXT("CMEIntensity"),
			TEXT("ShockFrontIntensity"), TEXT("FluxRopeVisibility"),
			TEXT("LODNear"), TEXT("LODFar"), TEXT("CameraWorldPos")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (CMENode)
	{
		CMENode->Inputs[0].Input.Expression = WorldPos;
		CMENode->Inputs[1].Input.Expression = SunCenter;
		CMENode->Inputs[2].Input.Expression = SunRadiusParam;
		CMENode->Inputs[3].Input.Expression = CameraPosParam;
		CMENode->Inputs[4].Input.Expression = VertexNormal;
		CMENode->Inputs[5].Input.Expression = TimeParam;
		CMENode->Inputs[6].Input.Expression = DirectionParam;
		CMENode->Inputs[7].Input.Expression = PhaseParam;
		CMENode->Inputs[8].Input.Expression = SpeedParam;
		CMENode->Inputs[9].Input.Expression = SpreadParam;
		CMENode->Inputs[10].Input.Expression = ColorParam;
		CMENode->Inputs[11].Input.Expression = IntensityParam;
		CMENode->Inputs[12].Input.Expression = ShockParam;
		CMENode->Inputs[13].Input.Expression = RopeParam;
		CMENode->Inputs[14].Input.Expression = LODNearParam;
		CMENode->Inputs[15].Input.Expression = LODFarParam;
		CMENode->Inputs[16].Input.Expression = CameraPosParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = CMENode;
	Material->GetEditorOnlyData()->Opacity.Expression = AddConstant(Material, 1.0f, FVector2D(600, 260));
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildSolarWindMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// SolarWind: Mat_SolarWind — мягкая светящаяся частица для Niagara-рендерера,
	// аддитивно; применяется к системе после сборки ассета в редакторе.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = false;

	UMaterialExpressionTextureCoordinate* TexCoord = MakeExpr<UMaterialExpressionTextureCoordinate>(Material, FVector2D(-600, -180));

	UMaterialExpressionVectorParameter* ParticleColorParam = AddVectorParameter(
		Material, TEXT("ParticleColor"), FLinearColor(1.0f, 0.9f, 0.7f, 1.0f),
		FVector2D(-600, -60), TEXT("Solar Wind"));
	UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("Intensity"), 1.0f, FVector2D(-600, 60), TEXT("Solar Wind"));

	FString WindHLSL = BuildSolarWindLayerCode();

	UMaterialExpressionCustom* WindNode = AddCustomNode(
		Material, TEXT("SunSolarWind"), WindHLSL,
		{
			TEXT("ParticleColor"), TEXT("UV"), TEXT("Intensity")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (WindNode)
	{
		WindNode->Inputs[0].Input.Expression = ParticleColorParam;
		WindNode->Inputs[1].Input.Expression = TexCoord;
		WindNode->Inputs[2].Input.Expression = IntensityParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = WindNode;
	Material->GetEditorOnlyData()->Opacity.Expression = AddConstant(Material, 1.0f, FVector2D(600, 260));
	Material->PostEditChange();
#endif
}


// ============================================
// Legacy Build* (Custom/*.ush, ветка pre-mat-adaptation)
// ============================================

void URealisticSunMaterialGenerator::BuildSurfaceMaterialGraphOld(UMaterial* Material, bool bVulkanTarget)
{
	// Фотосфера: клеточная грануляция, кластеры пятен, фракулы, лимб-затемнение.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Opaque;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = false;

	// ---- выражения и параметры ----
	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionVertexNormalWS* VertexNormal = AddVertexNormal(Material, FVector2D(-600, -60));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, 60));

	UMaterialExpressionVectorParameter* CameraPosParam = AddVectorParameter(
		Material, TEXT("CameraPos"), FLinearColor(0.0f, 0.0f, 100000.0f, 0.0f),
		FVector2D(-600, 180), TEXT("Runtime"));

	UMaterialExpressionScalarParameter* TempParam = AddScalarParameter(Material, TEXT("SurfaceTemperature"), 5778.0f, FVector2D(-600, 300), TEXT("Sun Physics"));
	UMaterialExpressionScalarParameter* GranScaleParam = AddScalarParameter(Material, TEXT("GranulationScale"), 1.0f, FVector2D(-600, 420), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* GranContrastParam = AddScalarParameter(Material, TEXT("GranulationContrast"), 0.35f, FVector2D(-600, 540), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* RotationParam = AddScalarParameter(Material, TEXT("RotationSpeed"), 0.0042f, FVector2D(-600, 660), TEXT("Sun Physics"));
	UMaterialExpressionScalarParameter* GranSpeedParam = AddScalarParameter(Material, TEXT("GranSpeed"), 0.05f, FVector2D(-600, 780), TEXT("Surface Features"));

	FString SurfaceHLSL = LoadOld(TEXT("Surface"));

	UMaterialExpressionCustom* SurfaceNode = AddCustomNode(
		Material, TEXT("SunSurface"), SurfaceHLSL,
		{
			TEXT("WorldPosition"), TEXT("WorldNormal"), TEXT("SunCenter"),
			TEXT("CameraPos"), TEXT("Time"), TEXT("Temperature"),
			TEXT("GranScale"), TEXT("GranContrast"), TEXT("RotationSpeed"),
			TEXT("GranSpeed")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4 (return float4)
	);

	if (SurfaceNode)
	{
		// Inputs[0..N-1] — детерминированная индексация (см. AddCustomNode)
		SurfaceNode->Inputs[0].Input.Expression = WorldPos;
		SurfaceNode->Inputs[1].Input.Expression = VertexNormal;
		SurfaceNode->Inputs[2].Input.Expression = SunCenter;
		SurfaceNode->Inputs[3].Input.Expression = CameraPosParam;
		SurfaceNode->Inputs[4].Input.Expression = TimeParam;
		SurfaceNode->Inputs[5].Input.Expression = TempParam;
		SurfaceNode->Inputs[6].Input.Expression = GranScaleParam;
		SurfaceNode->Inputs[7].Input.Expression = GranContrastParam;
		SurfaceNode->Inputs[8].Input.Expression = RotationParam;
		SurfaceNode->Inputs[9].Input.Expression = GranSpeedParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = SurfaceNode;
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildCoronaMaterialGraphOld(UMaterial* Material, bool bVulkanTarget)
{
	// Корона: аддитивное свечение, окклюзия фотосферой работает изнутри и снаружи.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	// ---- выражения и параметры ----
	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, -60));

	UMaterialExpressionVectorParameter* CameraPosParam = AddVectorParameter(
		Material, TEXT("CameraPos"), FLinearColor(0.0f, 0.0f, 100000.0f, 0.0f),
		FVector2D(-600, 60), TEXT("Runtime"));
	UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-600, 180), TEXT("Sun Physics"));

	UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("CoronaIntensity"), 1.0f, FVector2D(-600, 300), TEXT("Corona"));
	UMaterialExpressionScalarParameter* ExtentParam = AddScalarParameter(Material, TEXT("CoronaExtent"), 2.5f, FVector2D(-600, 420), TEXT("Corona"));
	UMaterialExpressionScalarParameter* CoronaTempParam = AddScalarParameter(Material, TEXT("CoronaTemperature"), 2000000.0f, FVector2D(-600, 540), TEXT("Corona"));

	FString CoronaHLSL = LoadOld(TEXT("Corona"));

	UMaterialExpressionCustom* CoronaNode = AddCustomNode(
		Material, TEXT("SunCorona"), CoronaHLSL,
		{
			TEXT("WorldPosition"), TEXT("SunCenter"), TEXT("SunRadius"),
			TEXT("CameraPos"), TEXT("Time"), TEXT("Intensity"),
			TEXT("Extent"), TEXT("CoronaTemperature")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (CoronaNode)
	{
		CoronaNode->Inputs[0].Input.Expression = WorldPos;
		CoronaNode->Inputs[1].Input.Expression = SunCenter;
		CoronaNode->Inputs[2].Input.Expression = SunRadiusParam;
		CoronaNode->Inputs[3].Input.Expression = CameraPosParam;
		CoronaNode->Inputs[4].Input.Expression = TimeParam;
		CoronaNode->Inputs[5].Input.Expression = IntensityParam;
		CoronaNode->Inputs[6].Input.Expression = ExtentParam;
		CoronaNode->Inputs[7].Input.Expression = CoronaTempParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = CoronaNode;
	// аддитивный бленд: непрозрачность 1, яркость целиком в RGB
	Material->GetEditorOnlyData()->Opacity.Expression = AddConstant(Material, 1.0f, FVector2D(600, 260));
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildChromosphereMaterialGraphOld(UMaterial* Material, bool bVulkanTarget)
{
	// Хромосфера: рваное H-альфа кольцо у лимба + спикулы, аддитивно.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	// ---- выражения и параметры ----
	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, -60));

	UMaterialExpressionVectorParameter* CameraPosParam = AddVectorParameter(
		Material, TEXT("CameraPos"), FLinearColor(0.0f, 0.0f, 100000.0f, 0.0f),
		FVector2D(-600, 60), TEXT("Runtime"));
	UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-600, 180), TEXT("Sun Physics"));

	UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("ChromosphereIntensity"), 0.8f, FVector2D(-600, 300), TEXT("Chromosphere"));

	FString ChromosphereHLSL = LoadOld(TEXT("Chromosphere"));

	UMaterialExpressionCustom* ChromosphereNode = AddCustomNode(
		Material, TEXT("SunChromosphere"), ChromosphereHLSL,
		{
			TEXT("WorldPosition"), TEXT("SunCenter"), TEXT("SunRadius"),
			TEXT("CameraPos"), TEXT("Time"), TEXT("Intensity")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (ChromosphereNode)
	{
		ChromosphereNode->Inputs[0].Input.Expression = WorldPos;
		ChromosphereNode->Inputs[1].Input.Expression = SunCenter;
		ChromosphereNode->Inputs[2].Input.Expression = SunRadiusParam;
		ChromosphereNode->Inputs[3].Input.Expression = CameraPosParam;
		ChromosphereNode->Inputs[4].Input.Expression = TimeParam;
		ChromosphereNode->Inputs[5].Input.Expression = IntensityParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = ChromosphereNode;
	Material->GetEditorOnlyData()->Opacity.Expression = AddConstant(Material, 1.0f, FVector2D(600, 260));
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildProminenceMaterialGraphOld(UMaterial* Material, bool bVulkanTarget)
{
	// Протуберанцы: аддитивные радиальные нити вне диска (оболочка ~1.4 R).
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	// ---- выражения и параметры ----
	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, -60));

	UMaterialExpressionVectorParameter* CameraPosParam = AddVectorParameter(
		Material, TEXT("CameraPos"), FLinearColor(0.0f, 0.0f, 100000.0f, 0.0f),
		FVector2D(-600, 60), TEXT("Runtime"));
	UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-600, 180), TEXT("Sun Physics"));
	UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("ProminenceIntensity"), 1.0f, FVector2D(-600, 300), TEXT("Prominence"));

	FString ProminenceHLSL = LoadOld(TEXT("Prominence"));

	UMaterialExpressionCustom* ProminenceNode = AddCustomNode(
		Material, TEXT("SunProminence"), ProminenceHLSL,
		{
			TEXT("WorldPosition"), TEXT("SunCenter"), TEXT("SunRadius"),
			TEXT("CameraPos"), TEXT("Time"), TEXT("Intensity")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (ProminenceNode)
	{
		ProminenceNode->Inputs[0].Input.Expression = WorldPos;
		ProminenceNode->Inputs[1].Input.Expression = SunCenter;
		ProminenceNode->Inputs[2].Input.Expression = SunRadiusParam;
		ProminenceNode->Inputs[3].Input.Expression = CameraPosParam;
		ProminenceNode->Inputs[4].Input.Expression = TimeParam;
		ProminenceNode->Inputs[5].Input.Expression = IntensityParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = ProminenceNode;
	Material->GetEditorOnlyData()->Opacity.Expression = AddConstant(Material, 1.0f, FVector2D(600, 260));
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildOpticalEffectsMaterialGraphOld(UMaterial* Material, bool bVulkanTarget)
{
	// Пост-процесс: гало, лучи диафрагмы, гости объектива.
	// ВАЖНО (SM6): в PostProcess-домене SceneColor недоступен — только
	// SceneTexture = PostProcessInput0 (иначе ошибка "Only 'surface' domain...").
	// Назначение: PostProcessVolume (unbound, спавнит StarVisual) → blendable.
	if (!Material) return;
	// Старый граф — под ногами не нужен (ассет переиспользуется).
	// GetExpressionCollection — editor-only: в Shipping его нет.
#if WITH_EDITOR
	Material->GetExpressionCollection().Empty();
#endif

	Material->MaterialDomain = EMaterialDomain::MD_PostProcess;
	Material->BlendMode = BLEND_Opaque;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = false;

	// ---- выражения и параметры ----
	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));

	UMaterialExpressionSceneTexture* SceneTex = MakeExpr<UMaterialExpressionSceneTexture>(Material, FVector2D(-600, -180));
	SceneTex->SceneTextureId = PPI_PostProcessInput0; // ← обязателен для PostProcess-домена

	UMaterialExpressionTextureCoordinate* TexCoord = MakeExpr<UMaterialExpressionTextureCoordinate>(Material, FVector2D(-600, -60));

	UMaterialExpressionViewSize* ViewSize = MakeExpr<UMaterialExpressionViewSize>(Material, FVector2D(-600, 60));

	UMaterialExpressionVectorParameter* SunScreenPosParam = AddVectorParameter(
		Material, TEXT("SunScreenPos"), FLinearColor(0.5f, 0.5f, 0.0f, 0.0f),
		FVector2D(-600, 180), TEXT("God Rays"));

	UMaterialExpressionScalarParameter* GodRayIntensity = AddScalarParameter(
		Material, TEXT("GodRayIntensity"), 1.0f, FVector2D(-600, 300), TEXT("God Rays"));

	FString OpticalHLSL = LoadOld(TEXT("Optical"));

	UMaterialExpressionCustom* OpticalNode = AddCustomNode(
		Material, TEXT("SolarOpticalEffects"), OpticalHLSL,
		{
			TEXT("SceneColor"), TEXT("ScreenUV"), TEXT("SunScreenPos"),
			TEXT("ViewSize"), TEXT("Time"), TEXT("Intensity")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (OpticalNode)
	{
		OpticalNode->Inputs[0].Input.Expression = SceneTex;
		OpticalNode->Inputs[1].Input.Expression = TexCoord;
		OpticalNode->Inputs[2].Input.Expression = SunScreenPosParam;
		OpticalNode->Inputs[3].Input.Expression = ViewSize;
		OpticalNode->Inputs[4].Input.Expression = TimeParam;
		OpticalNode->Inputs[5].Input.Expression = GodRayIntensity;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = OpticalNode;
	Material->PostEditChange();
#endif
}
