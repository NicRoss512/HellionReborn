/*
 * RealisticSunPlugin - сборка графов 5 материалов солнца (v2).
 * Перенесено из RealisticSunMaterialGenerator.cpp (раздел "Material Graph Builders").
 *
 * Устройство графов:
 *  - custom node Unreal НЕ поддерживает объявление функций внутри ноды — весь HLSL инлайн;
 *  - индексация входов ДЕТЕРМИНИРОВАННАЯ С 0: AddCustomNode делает Inputs.Reset()
 *    и добавляет именованные входы с 0; подключения — Inputs[0..N-1];
 *    НЕ менять без синхронной правки всех 5 графов;
 *  - центр солнца — ObjectPositionWS (позиция меша), а не параметр;
 *  - позиция камеры — вектор-параметр CameraPos (компонент StarVisual обновляет
 *    каждый кадр): по нему считается viewDir, экранный радиус projR в радиусах
 *    солнца и ОККЛЮЗИЯ фотосферой — она корректна и изнутри короны (пролёт
 *    планеты сквозь оболочки без артефактов обратной стороны меша);
 *  - SunRadius задаётся компонентом StarVisual на всех оболочках — шейдеры
 *    не привязаны к масштабам мешей (никаких констант 1/1.5, 1/1.05);
 *  - свечения (корона/хромосфера/протуберанцы) — BLEND_Additive.
 *
 * Референсы (см. референсные изображения): клеточная грануляция с тёмными
 * дорожками (DKIST), кластеры пятен с полутенями-филаментами (NOAO/SDO),
 * радиальные стримеры короны на полном диске (SDO) и во время затмения (ESO),
 * рваная H-альфа кайма хромосферы, радиальные нити протуберанцер.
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
// Этап A: HLSL custom-node читается с диска
// ============================================
static FString LoadShaderSnippet(const TCHAR* Name)
{
	static const FString SnippetDir = FPaths::Combine(
		IPluginManager::Get().FindPlugin(TEXT("RealisticSun"))->GetBaseDir(),
		TEXT("Shaders/Private/Custom"));
	const FString Path = FPaths::Combine(SnippetDir, FString::Printf(TEXT("%s.ush"), Name));
	FString Code;
	if (!FFileHelper::LoadFileToString(Code, *Path))
	{
		UE_LOG(LogTemp, Error, TEXT("RealisticSun: shader snippet not found: %s"), *Path);
		return FString();
	}
	return Code;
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
	// Фотосфера: клеточная грануляция, кластеры пятен, фракулы, лимб-затемнение.
	if (!Material) return;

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

	FString SurfaceHLSL = LoadShaderSnippet(TEXT("Surface"));

	UMaterialExpressionCustom* SurfaceNode = AddCustomNode(
		Material, TEXT("SunSurface"), SurfaceHLSL,
		{
			TEXT("WorldPosition"), TEXT("WorldNormal"), TEXT("SunCenter"),
			TEXT("CameraPos"), TEXT("Time"), TEXT("Temperature"),
			TEXT("GranScale"), TEXT("GranContrast"), TEXT("RotationSpeed")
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
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = SurfaceNode;
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildCoronaMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Корона: аддитивное свечение, окклюзия фотосферой работает изнутри и снаружи.
	if (!Material) return;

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

	FString CoronaHLSL = LoadShaderSnippet(TEXT("Corona"));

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

void URealisticSunMaterialGenerator::BuildChromosphereMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Хромосфера: рваное H-альфа кольцо у лимба + спикулы, аддитивно.
	if (!Material) return;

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

	FString ChromosphereHLSL = LoadShaderSnippet(TEXT("Chromosphere"));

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

void URealisticSunMaterialGenerator::BuildProminenceMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Протуберанцы: аддитивные радиальные нити вне диска (оболочка ~1.4 R).
	if (!Material) return;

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

	FString ProminenceHLSL = LoadShaderSnippet(TEXT("Prominence"));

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

void URealisticSunMaterialGenerator::BuildOpticalEffectsMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Пост-процесс: гало, лучи диафрагмы, гости объектива.
	// ВАЖНО (SM6): в PostProcess-домене SceneColor недоступен — только
	// SceneTexture = PostProcessInput0 (иначе ошибка "Only 'surface' domain...").
	// Назначение: PostProcessVolume (unbound, спавнит StarVisual) → blendable.
	if (!Material) return;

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

	FString OpticalHLSL = LoadShaderSnippet(TEXT("Optical"));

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
