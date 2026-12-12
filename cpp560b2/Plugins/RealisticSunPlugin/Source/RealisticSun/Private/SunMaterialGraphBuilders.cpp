/*
 * RealisticSunPlugin - сборка графов 5 материалов солнца.
 * Перенесено из RealisticSunMaterialGenerator.cpp (раздел "Material Graph Builders").
 *
 * HLSL полностью переписан (реалистичный визуал звезды):
 *  - custom node Unreal НЕ поддерживает объявление функций внутри ноды — весь код инлайн;
 *  - подключения идут по индексам Inputs[1..N]: AddCustomNode гарантирует один
 *    дефолтный вход (индекс 0) перед именованными — НЕ менять без синхронной правки графов;
 *  - центр солнца берётся из ObjectPositionWS (меш), а не из SunCenter-параметра:
 *    HellionActor никогда не задавал SunCenter (по умолчанию Black = начало координат);
 *  - корона/хромосфера больше не зависят от параметра SunRadius (HellionActor не задавал
 *    его на этих MID): масштаб меша зашит в HellionActor::SetupVisual (1.5 R и 1.05 R),
 *    лимб диска на проекции оболочки считается от этих констант;
 *  - свечения (корона/хромосфера/протуберанцы) — BLEND_Additive: чёрная оболочка
 *    при нулевом эмиссиве больше невозможна, свет просто аддитивно складывается.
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
#include "Materials/MaterialExpressionCameraVectorWS.h"
#include "Materials/MaterialExpressionObjectPositionWS.h"
#include "Materials/MaterialExpressionTextureCoordinate.h"
#include "Materials/MaterialExpressionSceneTexture.h"
#include "Materials/MaterialExpressionViewSize.h"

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
	// Фотосфера: грануляция, солнечные пятна, фракулы, квадратичное лимб-затемнение.
	if (!Material) return;

	Material->BlendMode = BLEND_Opaque;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = false;

	// ---- выражения и параметры ----
	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionVertexNormalWS* VertexNormal = AddVertexNormal(Material, FVector2D(-600, -60));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, 60));
	UMaterialExpressionCameraVectorWS* CameraVec = MakeExpr<UMaterialExpressionCameraVectorWS>(Material, FVector2D(-600, 180));

	UMaterialExpressionScalarParameter* TempParam = AddScalarParameter(Material, TEXT("SurfaceTemperature"), 5778.0f, FVector2D(-600, 300), TEXT("Sun Physics"));
	UMaterialExpressionScalarParameter* GranScaleParam = AddScalarParameter(Material, TEXT("GranulationScale"), 1.0f, FVector2D(-600, 420), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* GranContrastParam = AddScalarParameter(Material, TEXT("GranulationContrast"), 0.3f, FVector2D(-600, 540), TEXT("Surface Features"));
	UMaterialExpressionScalarParameter* RotationParam = AddScalarParameter(Material, TEXT("RotationSpeed"), 0.0042f, FVector2D(-600, 660), TEXT("Sun Physics"));

	// Inline HLSL - инлайн, без функций, return float4
	FString SurfaceHLSL = TEXT(R"(
// Фотосфера: грануляция, пятна, фракулы, лимб-затемнение. Всё инлайн — custom node не поддерживает функции.
float3 rel = WorldPosition - SunCenter;
float3 dir = normalize(rel + float3(1e-5, 0.0, 0.0));
float3 Nrm = normalize(WorldNormal);
float3 ViewDir = normalize(CameraVector);
float mu = saturate(dot(Nrm, ViewDir));

// вращение звезды: образец шума качается вокруг оси Z
float ang = Time * RotationSpeed * 0.0174532925;
float cosA = cos(ang);
float sinA = sin(ang);
float3 rot = float3(dir.x * cosA - dir.y * sinA, dir.x * sinA + dir.y * cosA, dir.z);

// — грануляция: 4 октавы value-noise (инлайн, без функций) —
float3 gq = rot * (55.0 * max(GranScale, 0.05));
float gsum = 0.0;
float gamp = 0.55;
float gtot = 0.0;
float3 gqr = gq;
for (int go = 0; go < 4; go++)
{
	float3 gic = floor(gqr);
	float3 gfc = frac(gqr);
	gfc = gfc * gfc * (3.0 - 2.0 * gfc);
	float3 gsd = float3(127.1, 311.7, 74.7);
	float ga000 = frac(sin(dot(gic + float3(0.0, 0.0, 0.0), gsd)) * 43758.5453);
	float ga100 = frac(sin(dot(gic + float3(1.0, 0.0, 0.0), gsd)) * 43758.5453);
	float ga010 = frac(sin(dot(gic + float3(0.0, 1.0, 0.0), gsd)) * 43758.5453);
	float ga110 = frac(sin(dot(gic + float3(1.0, 1.0, 0.0), gsd)) * 43758.5453);
	float ga001 = frac(sin(dot(gic + float3(0.0, 0.0, 1.0), gsd)) * 43758.5453);
	float ga101 = frac(sin(dot(gic + float3(1.0, 0.0, 1.0), gsd)) * 43758.5453);
	float ga011 = frac(sin(dot(gic + float3(0.0, 1.0, 1.0), gsd)) * 43758.5453);
	float ga111 = frac(sin(dot(gic + float3(1.0, 1.0, 1.0), gsd)) * 43758.5453);
	float gax00 = lerp(ga000, ga100, gfc.x);
	float gax10 = lerp(ga010, ga110, gfc.x);
	float gax01 = lerp(ga001, ga101, gfc.x);
	float gax11 = lerp(ga011, ga111, gfc.x);
	float gaxy0 = lerp(gax00, gax10, gfc.y);
	float gaxy1 = lerp(gax01, gax11, gfc.y);
	gsum += gamp * lerp(gaxy0, gaxy1, gfc.z);
	gtot += gamp;
	gamp *= 0.5;
	gqr = gqr * 2.03 + float3(17.3, 9.1, 3.7);
}
float gran = gsum / max(gtot, 1e-4);
// тёмные межгранулярные дорожки + контраст из параметра
float lane = 1.0 - smoothstep(0.18, 0.40, gran);
float gmod = (1.0 + (gran - 0.5) * 2.0 * GranContrast) * (1.0 - 0.35 * lane);

// — солнечные пятна: низкочастотный шум с порогом —
float3 sq = rot * 6.5 + float3(31.7, 11.3, 5.9);
float ssum = 0.0;
float samp = 0.6;
float stot = 0.0;
float3 sqr = sq;
for (int so = 0; so < 3; so++)
{
	float3 sic = floor(sqr);
	float3 sfc = frac(sqr);
	sfc = sfc * sfc * (3.0 - 2.0 * sfc);
	float3 ssd = float3(19.7, 47.3, 91.1);
	float sa000 = frac(sin(dot(sic + float3(0.0, 0.0, 0.0), ssd)) * 43758.5453);
	float sa100 = frac(sin(dot(sic + float3(1.0, 0.0, 0.0), ssd)) * 43758.5453);
	float sa010 = frac(sin(dot(sic + float3(0.0, 1.0, 0.0), ssd)) * 43758.5453);
	float sa110 = frac(sin(dot(sic + float3(1.0, 1.0, 0.0), ssd)) * 43758.5453);
	float sa001 = frac(sin(dot(sic + float3(0.0, 0.0, 1.0), ssd)) * 43758.5453);
	float sa101 = frac(sin(dot(sic + float3(1.0, 0.0, 1.0), ssd)) * 43758.5453);
	float sa011 = frac(sin(dot(sic + float3(0.0, 1.0, 1.0), ssd)) * 43758.5453);
	float sa111 = frac(sin(dot(sic + float3(1.0, 1.0, 1.0), ssd)) * 43758.5453);
	float sax00 = lerp(sa000, sa100, sfc.x);
	float sax10 = lerp(sa010, sa110, sfc.x);
	float sax01 = lerp(sa001, sa101, sfc.x);
	float sax11 = lerp(sa011, sa111, sfc.x);
	float saxy0 = lerp(sax00, sax10, sfc.y);
	float saxy1 = lerp(sax01, sax11, sfc.y);
	ssum += samp * lerp(saxy0, saxy1, sfc.z);
	stot += samp;
	samp *= 0.5;
	sqr = sqr * 2.11 + float3(7.7, 23.9, 13.1);
}
float spotN = ssum / max(stot, 1e-4);
float umbra = smoothstep(0.66, 0.75, spotN);
float pen = smoothstep(0.56, 0.66, spotN) * (1.0 - umbra);
// локальная температура: ядро пятна ~0.65 T_eff
float Tloc = Temperature * (1.0 - 0.35 * umbra - 0.15 * pen);
float sb = pow(saturate(Tloc / max(Temperature, 1.0)), 4.0); // Стефан-Больцман
// в пятнах грануляция подавлена
gmod = lerp(gmod, 1.0, umbra);

// — фракулы: яркая сеть вблизи активных зон, контраст растёт к лимбу —
float fac = smoothstep(0.50, 0.58, spotN) * (1.0 - umbra) * (1.0 - pen) * (0.35 + 0.65 * (1.0 - mu));

// — чёрное тело (аппроксимация Таннера Хелланда), T в кельвинах —
float bbt = clamp(Tloc, 1000.0, 40000.0) / 100.0;
float3 bb;
if (bbt <= 66.0)
{
	bb.r = 1.0;
}
else
{
	bb.r = saturate(pow(bbt - 60.0, -0.1332047592) * 329.698727446 / 255.0);
}
if (bbt <= 66.0)
{
	bb.g = saturate((log(bbt) * 99.47095288 - 161.1195681661) / 255.0);
}
else
{
	bb.g = saturate(pow(bbt - 60.0, -0.0755148492) * 288.1221695283 / 255.0);
}
if (bbt >= 66.0)
{
	bb.b = 1.0;
}
else if (bbt <= 19.0)
{
	bb.b = 0.0;
}
else
{
	bb.b = saturate((log(bbt - 10.0) * 138.5177312231 - 305.0447927307) / 255.0);
}

// — квадратичное лимб-затемнение (солнечные коэффициенты) —
float om = 1.0 - mu;
float3 uL = float3(0.55, 0.62, 0.70);
float3 vL = float3(0.20, 0.24, 0.28);
float3 limb = saturate(1.0 - uL * om - vL * om * om);

float3 col = bb * gmod * sb * limb;
col += bb * fac * 0.30;
return float4(col, 1.0);
)");

	UMaterialExpressionCustom* SurfaceNode = AddCustomNode(
		Material, TEXT("SunSurface"), SurfaceHLSL,
		{
			TEXT("WorldPosition"), TEXT("WorldNormal"), TEXT("SunCenter"),
			TEXT("CameraVector"), TEXT("Time"), TEXT("Temperature"),
			TEXT("GranScale"), TEXT("GranContrast"), TEXT("RotationSpeed")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4 (return float4)
	);

	if (SurfaceNode)
	{
		// Inputs[1..N]: нулевой индекс занимает дефолтный вход ноды
		SurfaceNode->Inputs[1].Input.Expression = WorldPos;
		SurfaceNode->Inputs[2].Input.Expression = VertexNormal;
		SurfaceNode->Inputs[3].Input.Expression = SunCenter;
		SurfaceNode->Inputs[4].Input.Expression = CameraVec;
		SurfaceNode->Inputs[5].Input.Expression = TimeParam;
		SurfaceNode->Inputs[6].Input.Expression = TempParam;
		SurfaceNode->Inputs[7].Input.Expression = GranScaleParam;
		SurfaceNode->Inputs[8].Input.Expression = GranContrastParam;
		SurfaceNode->Inputs[9].Input.Expression = RotationParam;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = SurfaceNode;
	Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildCoronaMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
	// Корона: аддитивное свечение на оболочке 1.5 R (масштаб меша — HellionActor::SetupVisual).
	if (!Material) return;

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	// ---- выражения и параметры ----
	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, -60));
	UMaterialExpressionCameraVectorWS* CameraVec = MakeExpr<UMaterialExpressionCameraVectorWS>(Material, FVector2D(-600, 60));

	UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("CoronaIntensity"), 1.0f, FVector2D(-600, 180), TEXT("Corona"));
	UMaterialExpressionScalarParameter* ExtentParam = AddScalarParameter(Material, TEXT("CoronaExtent"), 2.5f, FVector2D(-600, 300), TEXT("Corona"));
	UMaterialExpressionScalarParameter* CoronaTempParam = AddScalarParameter(Material, TEXT("CoronaTemperature"), 2000000.0f, FVector2D(-600, 420), TEXT("Corona"));

	FString CoronaHLSL = TEXT(R"(
// Корона: оболочка меша — 1.5 R☉ (масштаб зашит в HellionActor), лимб диска на proj = 1/1.5.
float3 rel = WorldPosition - SunCenter;
float3 rd = normalize(rel + float3(1e-5, 0.0, 0.0));
float3 ViewDir = normalize(CameraVector);
float mu = clamp(dot(rd, ViewDir), -1.0, 1.0);
float proj = sqrt(max(0.0, 1.0 - mu * mu));   // 0 — по оси взгляда, 1 — силуэт оболочки

float edge = 0.6667;                          // диск R☉ на проекции оболочки 1.5 R☉
float t = saturate((proj - edge) / max(1.0 - edge, 1e-3));
float reach = 2.5 / max(Extent, 0.5);         // Extent управляет крутизной затухания
float fall = pow(max(1.0 - t, 0.0), 1.2 * reach);
float inner = smoothstep(edge - 0.02, edge + 0.03, proj);   // мягкий вход от лимба
float outerFade = 1.0 - smoothstep(0.93, 1.0, proj);        // гасим у силуэта меша

// структура: лучи-стремена, медленная эволюция во времени
float3 nq = rd * 5.5 + float3(Time * 0.01, Time * 0.007, -Time * 0.005);
float nsum = 0.0;
float namp = 0.55;
float ntot = 0.0;
float3 nqr = nq;
for (int no = 0; no < 3; no++)
{
	float3 nic = floor(nqr);
	float3 nfc = frac(nqr);
	nfc = nfc * nfc * (3.0 - 2.0 * nfc);
	float3 nsd = float3(127.1, 311.7, 74.7);
	float na000 = frac(sin(dot(nic + float3(0.0, 0.0, 0.0), nsd)) * 43758.5453);
	float na100 = frac(sin(dot(nic + float3(1.0, 0.0, 0.0), nsd)) * 43758.5453);
	float na010 = frac(sin(dot(nic + float3(0.0, 1.0, 0.0), nsd)) * 43758.5453);
	float na110 = frac(sin(dot(nic + float3(1.0, 1.0, 0.0), nsd)) * 43758.5453);
	float na001 = frac(sin(dot(nic + float3(0.0, 0.0, 1.0), nsd)) * 43758.5453);
	float na101 = frac(sin(dot(nic + float3(1.0, 0.0, 1.0), nsd)) * 43758.5453);
	float na011 = frac(sin(dot(nic + float3(0.0, 1.0, 1.0), nsd)) * 43758.5453);
	float na111 = frac(sin(dot(nic + float3(1.0, 1.0, 1.0), nsd)) * 43758.5453);
	float nax00 = lerp(na000, na100, nfc.x);
	float nax10 = lerp(na010, na110, nfc.x);
	float nax01 = lerp(na001, na101, nfc.x);
	float nax11 = lerp(na011, na111, nfc.x);
	float naxy0 = lerp(nax00, nax10, nfc.y);
	float naxy1 = lerp(nax01, nax11, nfc.y);
	nsum += namp * lerp(naxy0, naxy1, nfc.z);
	ntot += namp;
	namp *= 0.5;
	nqr = nqr * 2.03 + float3(17.3, 9.1, 3.7);
}
float stream = 0.55 + 0.9 * (nsum / max(ntot, 1e-4));

// полярные дыры (ось Z — мировая конвенция)
float polar = 1.0 - 0.45 * smoothstep(0.55, 0.95, abs(rd.z));

float bri = fall * inner * outerFade * stream * polar * Intensity;

// цвет: у лимба белая K-корона, наружу теплее — F-корона (пыль)
float3 col = lerp(float3(0.97, 0.98, 1.0), float3(1.0, 0.93, 0.84), t);
// высокая температура короны → лёгкий голубоватый оттенок
float hot = saturate(log2(max(CoronaTemperature, 1.0) / 5778.0) / 18.0);
col = lerp(col, col * float3(0.93, 0.97, 1.06), hot * 0.5);

return float4(col * bri, 1.0);
)");

	UMaterialExpressionCustom* CoronaNode = AddCustomNode(
		Material, TEXT("SunCorona"), CoronaHLSL,
		{
			TEXT("WorldPosition"), TEXT("SunCenter"), TEXT("CameraVector"),
			TEXT("Time"), TEXT("Intensity"), TEXT("Extent"), TEXT("CoronaTemperature")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (CoronaNode)
	{
		CoronaNode->Inputs[1].Input.Expression = WorldPos;
		CoronaNode->Inputs[2].Input.Expression = SunCenter;
		CoronaNode->Inputs[3].Input.Expression = CameraVec;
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
	// Хромосфера: аддитивное свечение на оболочке 1.05 R (масштаб меша — HellionActor::SetupVisual).
	if (!Material) return;

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	// ---- выражения и параметры ----
	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, -60));
	UMaterialExpressionCameraVectorWS* CameraVec = MakeExpr<UMaterialExpressionCameraVectorWS>(Material, FVector2D(-600, 60));

	UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("ChromosphereIntensity"), 0.5f, FVector2D(-600, 180), TEXT("Chromosphere"));

	FString ChromosphereHLSL = TEXT(R"(
// Хромосфера: оболочка меша — 1.05 R☉, лимб диска на proj = 1/1.05.
float3 rel = WorldPosition - SunCenter;
float3 rd = normalize(rel + float3(1e-5, 0.0, 0.0));
float3 ViewDir = normalize(CameraVector);
float mu = clamp(dot(rd, ViewDir), -1.0, 1.0);
float proj = sqrt(max(0.0, 1.0 - mu * mu));

float edge = 0.9524;   // лимб диска R☉ на проекции оболочки 1.05 R☉
// узкое кольцо у лимба + слабая вуаль над диском (H-альфа видна и по диску)
float ring = smoothstep(edge - 0.055, edge, proj) * (1.0 - smoothstep(edge, 0.995, proj));
float veil = (1.0 - smoothstep(0.55, edge, proj)) * 0.12;

// спикулы: мелкая угловая структура с быстрой эволюцией
float3 mq = rd * 85.0 + float3(Time * 0.06, Time * 0.05, -Time * 0.04);
float msum = 0.0;
float mamp = 0.6;
float mtot = 0.0;
float3 mqr = mq;
for (int mo = 0; mo < 2; mo++)
{
	float3 mic = floor(mqr);
	float3 mfc = frac(mqr);
	mfc = mfc * mfc * (3.0 - 2.0 * mfc);
	float3 msd = float3(41.3, 17.9, 63.7);
	float ma000 = frac(sin(dot(mic + float3(0.0, 0.0, 0.0), msd)) * 43758.5453);
	float ma100 = frac(sin(dot(mic + float3(1.0, 0.0, 0.0), msd)) * 43758.5453);
	float ma010 = frac(sin(dot(mic + float3(0.0, 1.0, 0.0), msd)) * 43758.5453);
	float ma110 = frac(sin(dot(mic + float3(1.0, 1.0, 0.0), msd)) * 43758.5453);
	float ma001 = frac(sin(dot(mic + float3(0.0, 0.0, 1.0), msd)) * 43758.5453);
	float ma101 = frac(sin(dot(mic + float3(1.0, 0.0, 1.0), msd)) * 43758.5453);
	float ma011 = frac(sin(dot(mic + float3(0.0, 1.0, 1.0), msd)) * 43758.5453);
	float ma111 = frac(sin(dot(mic + float3(1.0, 1.0, 1.0), msd)) * 43758.5453);
	float max00 = lerp(ma000, ma100, mfc.x);
	float max10 = lerp(ma010, ma110, mfc.x);
	float max01 = lerp(ma001, ma101, mfc.x);
	float max11 = lerp(ma011, ma111, mfc.x);
	float maxy0 = lerp(max00, max10, mfc.y);
	float maxy1 = lerp(max01, max11, mfc.y);
	msum += mamp * lerp(maxy0, maxy1, mfc.z);
	mtot += mamp;
	mamp *= 0.5;
	mqr = mqr * 2.07 + float3(11.7, 5.3, 7.1);
}
float spic = msum / max(mtot, 1e-4);
float spMod = 0.65 + 0.8 * spic;

float bri = (ring * spMod + veil * spMod * 0.5) * Intensity;

// H-альфа 656 нм: глубокий красный, в ярких ядрах — оранжевый
float3 col = lerp(float3(1.0, 0.14, 0.09), float3(1.0, 0.45, 0.25), saturate(ring * spic * 1.4));
return float4(col * bri, 1.0);
)");

	UMaterialExpressionCustom* ChromosphereNode = AddCustomNode(
		Material, TEXT("SunChromosphere"), ChromosphereHLSL,
		{
			TEXT("WorldPosition"), TEXT("SunCenter"), TEXT("CameraVector"),
			TEXT("Time"), TEXT("Intensity")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (ChromosphereNode)
	{
		ChromosphereNode->Inputs[1].Input.Expression = WorldPos;
		ChromosphereNode->Inputs[2].Input.Expression = SunCenter;
		ChromosphereNode->Inputs[3].Input.Expression = CameraVec;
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
	// Протуберанцы: аддитивное свечение, видны только вне диска (против тёмного неба).
	if (!Material) return;

	Material->BlendMode = BLEND_Additive;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = true;

	// ---- выражения и параметры ----
	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));
	UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-600, -180));
	UMaterialExpressionObjectPositionWS* SunCenter = MakeExpr<UMaterialExpressionObjectPositionWS>(Material, FVector2D(-600, -60));
	UMaterialExpressionCameraVectorWS* CameraVec = MakeExpr<UMaterialExpressionCameraVectorWS>(Material, FVector2D(-600, 60));

	UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-600, 180), TEXT("Sun Physics"));

	FString ProminenceHLSL = TEXT(R"(
// Протуберанцы: видны только вне диска, H-альфа нити с медленной эволюцией.
float3 rel = WorldPosition - SunCenter;
float r = length(rel);
float3 rd = rel / max(r, 1e-5);
float3 ViewDir = normalize(CameraVector);
float mu = clamp(dot(rd, ViewDir), -1.0, 1.0);
float rn = r / max(SunRadius, 1.0);           // высота в радиусах солнца
float proj = rn * sqrt(max(0.0, 1.0 - mu * mu));   // экранный радиус, R☉

float outside = smoothstep(1.0, 1.1, proj);   // против тёмного неба — иначе не видно
float height = 1.0 - smoothstep(1.45, 1.9, rn);   // затухание к верхушке

// редкие очаги: пороговый шум по направлению с дрейфом
float3 cq = rd * 6.0 + float3(Time * 0.02, -Time * 0.015, Time * 0.01);
float csum = 0.0;
float camp = 0.55;
float ctot = 0.0;
float3 cqr = cq;
for (int co = 0; co < 3; co++)
{
	float3 cic = floor(cqr);
	float3 cfc = frac(cqr);
	cfc = cfc * cfc * (3.0 - 2.0 * cfc);
	float3 csd = float3(53.1, 29.7, 11.9);
	float ca000 = frac(sin(dot(cic + float3(0.0, 0.0, 0.0), csd)) * 43758.5453);
	float ca100 = frac(sin(dot(cic + float3(1.0, 0.0, 0.0), csd)) * 43758.5453);
	float ca010 = frac(sin(dot(cic + float3(0.0, 1.0, 0.0), csd)) * 43758.5453);
	float ca110 = frac(sin(dot(cic + float3(1.0, 1.0, 0.0), csd)) * 43758.5453);
	float ca001 = frac(sin(dot(cic + float3(0.0, 0.0, 1.0), csd)) * 43758.5453);
	float ca101 = frac(sin(dot(cic + float3(1.0, 0.0, 1.0), csd)) * 43758.5453);
	float ca011 = frac(sin(dot(cic + float3(0.0, 1.0, 1.0), csd)) * 43758.5453);
	float ca111 = frac(sin(dot(cic + float3(1.0, 1.0, 1.0), csd)) * 43758.5453);
	float cax00 = lerp(ca000, ca100, cfc.x);
	float cax10 = lerp(ca010, ca110, cfc.x);
	float cax01 = lerp(ca001, ca101, cfc.x);
	float cax11 = lerp(ca011, ca111, cfc.x);
	float caxy0 = lerp(cax00, cax10, cfc.y);
	float caxy1 = lerp(cax01, cax11, cfc.y);
	csum += camp * lerp(caxy0, caxy1, cfc.z);
	ctot += camp;
	camp *= 0.5;
	cqr = cqr * 2.03 + float3(17.3, 9.1, 3.7);
}
float clump = csum / max(ctot, 1e-4);

// мелкие нити: одна октава высокой частоты
float3 dq = rd * 28.0 + float3(3.3, 19.1, 41.7);
float3 dic = floor(dq);
float3 dfc = frac(dq);
dfc = dfc * dfc * (3.0 - 2.0 * dfc);
float3 dsd = float3(71.3, 13.7, 57.1);
float da000 = frac(sin(dot(dic + float3(0.0, 0.0, 0.0), dsd)) * 43758.5453);
float da100 = frac(sin(dot(dic + float3(1.0, 0.0, 0.0), dsd)) * 43758.5453);
float da010 = frac(sin(dot(dic + float3(0.0, 1.0, 0.0), dsd)) * 43758.5453);
float da110 = frac(sin(dot(dic + float3(1.0, 1.0, 0.0), dsd)) * 43758.5453);
float da001 = frac(sin(dot(dic + float3(0.0, 0.0, 1.0), dsd)) * 43758.5453);
float da101 = frac(sin(dot(dic + float3(1.0, 0.0, 1.0), dsd)) * 43758.5453);
float da011 = frac(sin(dot(dic + float3(0.0, 1.0, 1.0), dsd)) * 43758.5453);
float da111 = frac(sin(dot(dic + float3(1.0, 1.0, 1.0), dsd)) * 43758.5453);
float dax00 = lerp(da000, da100, dfc.x);
float dax10 = lerp(da010, da110, dfc.x);
float dax01 = lerp(da001, da101, dfc.x);
float dax11 = lerp(da011, da111, dfc.x);
float detail = lerp(lerp(dax00, dax10, dfc.y), lerp(dax01, dax11, dfc.y), dfc.z);

float shape = smoothstep(0.55, 0.78, clump) * (0.45 + 0.55 * detail);
float bri = shape * outside * height * 0.9;

// H-альфа: красные нити, яркие сердцевины — розово-оранжевые
float3 col = lerp(float3(1.0, 0.13, 0.08), float3(1.0, 0.55, 0.35), saturate(shape * 1.6));
return float4(col * bri, 1.0);
)");

	UMaterialExpressionCustom* ProminenceNode = AddCustomNode(
		Material, TEXT("SunProminence"), ProminenceHLSL,
		{
			TEXT("WorldPosition"), TEXT("SunCenter"), TEXT("SunRadius"),
			TEXT("CameraVector"), TEXT("Time")
		},
		FVector2D(0, 0),
		3 // CMOT_Float4
	);

	if (ProminenceNode)
	{
		ProminenceNode->Inputs[1].Input.Expression = WorldPos;
		ProminenceNode->Inputs[2].Input.Expression = SunCenter;
		ProminenceNode->Inputs[3].Input.Expression = SunRadiusParam;
		ProminenceNode->Inputs[4].Input.Expression = CameraVec;
		ProminenceNode->Inputs[5].Input.Expression = TimeParam;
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
	// Назначение: PostProcessVolume → Material = PP_SolarOpticalEffects (blendable).
	// SunScreenPos — экранная позиция солнца (задаётся из кода), по умолчанию центр.
	if (!Material) return;

	Material->MaterialDomain = EMaterialDomain::MD_PostProcess;
	Material->BlendMode = BLEND_Opaque;
	Material->SetShadingModel(MSM_Unlit);
	Material->TwoSided = false;

	// ---- выражения и параметры ----
	UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-600, -300));

	UMaterialExpressionSceneTexture* SceneTex = MakeExpr<UMaterialExpressionSceneTexture>(Material, FVector2D(-600, -180));
	SceneTex->SceneTextureId = PPI_SceneColor;

	UMaterialExpressionTextureCoordinate* TexCoord = MakeExpr<UMaterialExpressionTextureCoordinate>(Material, FVector2D(-600, -60));

	UMaterialExpressionViewSize* ViewSize = MakeExpr<UMaterialExpressionViewSize>(Material, FVector2D(-600, 60));

	UMaterialExpressionVectorParameter* SunScreenPosParam = AddVectorParameter(
		Material, TEXT("SunScreenPos"), FLinearColor(0.5f, 0.5f, 0.0f, 0.0f),
		FVector2D(-600, 180), TEXT("God Rays"));

	UMaterialExpressionScalarParameter* GodRayIntensity = AddScalarParameter(
		Material, TEXT("GodRayIntensity"), 1.0f, FVector2D(-600, 300), TEXT("God Rays"));

	FString OpticalHLSL = TEXT(R"(
// Пост-процесс: гало, аномарфная полоса, гости объектива, радиальные лучи диафрагмы.
float aspect = ViewSize.x / max(ViewSize.y, 1.0);
float2 p = float2(ScreenUV.x * aspect, ScreenUV.y);
float2 sp2 = float2(SunScreenPos.x * aspect, SunScreenPos.y);
float2 d = p - sp2;
float r = length(d);

// гало — рассеяние в объективе
float glow = exp(-r * 5.0) * 0.5 + exp(-r * 18.0) * 0.7;

// аномарфная горизонтальная полоса (рассеяжение на цилиндре матрицы)
float streak = exp(-abs(d.y) * 55.0) * exp(-abs(d.x) * 3.2);

// радиальные лучи диафрагмы с медленным вращением
float ang = atan2(d.y, d.x);
float rays = pow(abs(sin(ang * 6.0 + Time * 0.07)), 10.0) * exp(-r * 3.5)
           + pow(abs(sin(ang * 11.0 - Time * 0.05 + 1.3)), 14.0) * exp(-r * 4.5) * 0.6;

// гости — отражения между линзами, вдоль оси «солнце → центр экрана»
float2 axis = float2(0.5 * aspect, 0.5) - sp2;
float3 ghost = float3(0.0, 0.0, 0.0);
float2 gp1 = sp2 + axis * 0.55;
float gr1 = (length(p - gp1) - 0.035) * 18.0;
ghost += float3(0.30, 0.55, 1.00) * exp(-gr1 * gr1) * 0.5;
float2 gp2 = sp2 + axis * 0.95;
float gr2 = length(p - gp2) * 20.0;
ghost += float3(1.00, 0.75, 0.35) * exp(-gr2 * gr2) * 0.4;
float2 gp3 = sp2 + axis * 1.35;
float gr3 = (length(p - gp3) - 0.05) * 14.0;
ghost += float3(0.45, 1.00, 0.60) * exp(-gr3 * gr3) * 0.35;

// мягкое мерцание
float flick = 0.92 + 0.08 * sin(Time * 2.1) * sin(Time * 0.73 + 1.7);

float3 flare = (float3(1.0, 0.97, 0.92) * glow
              + float3(0.75, 0.87, 1.0) * streak * 0.9
              + float3(1.0, 0.96, 0.88) * rays * 0.7
              + ghost) * Intensity * flick;

return float4(SceneColor.rgb + flare, 1.0);
)");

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
		OpticalNode->Inputs[1].Input.Expression = SceneTex;
		OpticalNode->Inputs[2].Input.Expression = TexCoord;
		OpticalNode->Inputs[3].Input.Expression = SunScreenPosParam;
		OpticalNode->Inputs[4].Input.Expression = ViewSize;
		OpticalNode->Inputs[5].Input.Expression = TimeParam;
		OpticalNode->Inputs[6].Input.Expression = GodRayIntensity;
	}

#if WITH_EDITOR
	Material->GetEditorOnlyData()->EmissiveColor.Expression = OpticalNode;
	Material->PostEditChange();
#endif
}
