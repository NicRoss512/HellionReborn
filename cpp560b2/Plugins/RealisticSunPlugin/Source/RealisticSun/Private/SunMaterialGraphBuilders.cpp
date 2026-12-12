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

	FString SurfaceHLSL = TEXT(R"(
// Фотосфера: клеточная грануляция, кластеры пятен с филаментами, фракулы,
// чёрное тело, квадратичное лимб-затемнение. Всё инлайн — custom node без функций.
float3 rel = WorldPosition - SunCenter;
float3 dir = normalize(rel + float3(1e-5, 0.0, 0.0));
float3 Nrm = normalize(WorldNormal);
float3 toCam = CameraPos - WorldPosition;
float3 ViewDir = toCam / max(length(toCam), 1e-5);
float mu = saturate(dot(Nrm, ViewDir));

// вращение звезды: образец шума качается вокруг оси Z
float ang = Time * RotationSpeed * 0.0174532925;
float cosA = cos(ang);
float sinA = sin(ang);
float3 rot = float3(dir.x * cosA - dir.y * sinA, dir.x * sinA + dir.y * cosA, dir.z);

// — грануляция: клетки (Worley F1) — яркие центры, тёмные дорожки. 2 октавы. —
float3 wq = rot * (22.0 * max(GranScale, 0.05));
float3 wi = floor(wq);
float3 wf = frac(wq);
float wF1 = 8.0;
for (int wz = -1; wz <= 1; wz++)
{
	for (int wy = -1; wy <= 1; wy++)
	{
		for (int wx = -1; wx <= 1; wx++)
		{
			float3 woff = float3(wx, wy, wz);
			float3 wh = frac(sin(float3(
				dot(wi + woff, float3(127.1, 311.7, 74.7)),
				dot(wi + woff, float3(269.5, 183.3, 246.1)),
				dot(wi + woff, float3(113.5, 271.9, 124.6)))) * 43758.5453);
			wF1 = min(wF1, length(woff + wh - wf));
		}
	}
}
float cell1 = 1.0 - smoothstep(0.08, 0.75, wF1);
float lane1 = smoothstep(0.48, 0.85, wF1);

float3 yq = wq * 3.17 + float3(19.1, 7.3, 31.7);
float3 yi = floor(yq);
float3 yf = frac(yq);
float yF1 = 8.0;
for (int yz = -1; yz <= 1; yz++)
{
	for (int yy = -1; yy <= 1; yy++)
	{
		for (int yx = -1; yx <= 1; yx++)
		{
			float3 yoff = float3(yx, yy, yz);
			float3 yh = frac(sin(float3(
				dot(yi + yoff, float3(127.1, 311.7, 74.7)),
				dot(yi + yoff, float3(269.5, 183.3, 246.1)),
				dot(yi + yoff, float3(113.5, 271.9, 124.6)))) * 43758.5453);
			yF1 = min(yF1, length(yoff + yh - yf));
		}
	}
}
float cell2 = 1.0 - smoothstep(0.05, 0.70, yF1);

float granMix = cell1 * 0.72 + cell2 * 0.42;
float lane = lane1 * (1.0 - cell1 * 0.5);
float gmod = (1.0 + (granMix - 0.55) * 1.6 * GranContrast) * (1.0 - 0.45 * lane);

// — активные зоны: низкочастотный пояс → пятна кластерами (группы пятен) —
float3 aq = rot * 2.1 + float3(5.1, 2.7, 9.9);
float3 ai = floor(aq);
float3 af = frac(aq);
af = af * af * (3.0 - 2.0 * af);
float3 asd = float3(19.7, 47.3, 91.1);
float a000 = frac(sin(dot(ai + float3(0.0, 0.0, 0.0), asd)) * 43758.5453);
float a100 = frac(sin(dot(ai + float3(1.0, 0.0, 0.0), asd)) * 43758.5453);
float a010 = frac(sin(dot(ai + float3(0.0, 1.0, 0.0), asd)) * 43758.5453);
float a110 = frac(sin(dot(ai + float3(1.0, 1.0, 0.0), asd)) * 43758.5453);
float a001 = frac(sin(dot(ai + float3(0.0, 0.0, 1.0), asd)) * 43758.5453);
float a101 = frac(sin(dot(ai + float3(1.0, 0.0, 1.0), asd)) * 43758.5453);
float a011 = frac(sin(dot(ai + float3(0.0, 1.0, 1.0), asd)) * 43758.5453);
float a111 = frac(sin(dot(ai + float3(1.0, 1.0, 1.0), asd)) * 43758.5453);
float ax00 = lerp(a000, a100, af.x);
float ax10 = lerp(a010, a110, af.x);
float ax01 = lerp(a001, a101, af.x);
float ax11 = lerp(a011, a111, af.x);
float act = lerp(lerp(ax00, ax10, af.y), lerp(ax01, ax11, af.y), af.z);
float active = smoothstep(0.50, 0.66, act);

// — солнечные пятна: порог зависит от активности → кластеры —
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
float thresh = 0.82 - 0.16 * active;
float umbra = smoothstep(thresh, thresh + 0.04, spotN);
float pen = smoothstep(thresh - 0.10, thresh, spotN) * (1.0 - umbra);

// филаменты полутени: мелкий шум в зоне полутени (референс DKIST)
float3 fq = rot * 46.0 + float3(Time * 0.01, 0.0, 0.0);
float3 fi = floor(fq);
float3 ff = frac(fq);
ff = ff * ff * (3.0 - 2.0 * ff);
float3 fsd = float3(71.3, 13.7, 57.1);
float f000 = frac(sin(dot(fi + float3(0.0, 0.0, 0.0), fsd)) * 43758.5453);
float f100 = frac(sin(dot(fi + float3(1.0, 0.0, 0.0), fsd)) * 43758.5453);
float f010 = frac(sin(dot(fi + float3(0.0, 1.0, 0.0), fsd)) * 43758.5453);
float f110 = frac(sin(dot(fi + float3(1.0, 1.0, 0.0), fsd)) * 43758.5453);
float f001 = frac(sin(dot(fi + float3(0.0, 0.0, 1.0), fsd)) * 43758.5453);
float f101 = frac(sin(dot(fi + float3(1.0, 0.0, 1.0), fsd)) * 43758.5453);
float f011 = frac(sin(dot(fi + float3(0.0, 1.0, 1.0), fsd)) * 43758.5453);
float f111 = frac(sin(dot(fi + float3(1.0, 1.0, 1.0), fsd)) * 43758.5453);
float fx00 = lerp(f000, f100, ff.x);
float fx10 = lerp(f010, f110, ff.x);
float fx01 = lerp(f001, f101, ff.x);
float fx11 = lerp(f011, f111, ff.x);
float fil = lerp(lerp(fx00, fx10, ff.y), lerp(fx01, fx11, ff.y), ff.z);
float penTex = pen * (0.55 + 0.9 * fil);

// локальная температура: умбра ~0.62 T_eff → Стефан-Больцман
float Tloc = Temperature * (1.0 - 0.38 * umbra - 0.16 * penTex);
float sb = pow(saturate(Tloc / max(Temperature, 1.0)), 4.0);
// в пятнах грануляция гаснет
gmod = lerp(gmod, 0.9, umbra);

// — фракулы: яркие очаги вблизи активных зон, контраст растёт к лимбу —
float fac = smoothstep(thresh - 0.14, thresh - 0.05, spotN) * active * (1.0 - umbra) * (0.35 + 0.65 * (1.0 - mu));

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

// — квадратичное лимб-затемнение (солнечные коэффициенты, синий гаснет сильнее) —
float om = 1.0 - mu;
float3 uL = float3(0.58, 0.66, 0.74);
float3 vL = float3(0.22, 0.26, 0.30);
float3 limb = saturate(1.0 - uL * om - vL * om * om);

float3 col = bb * gmod * sb * limb;
col += bb * fac * 0.35;
// тёплый грейд по референсам SDO (оранжевый диск) + умеренный HDR под bloom
col *= float3(1.0, 0.86, 0.68) * 1.35;
return float4(col, 1.0);
)");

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

	FString CoronaHLSL = TEXT(R"(
// Корона: стримеры + радиальные нити, окклюзия фотосферой, режим изнутри
// оболочки (пролёт планеты) обработан — без артефактов обратной стороны меша.
float3 rel = WorldPosition - SunCenter;
float r = length(rel);
float3 rd = rel / max(r, 1e-5);
float3 toCam = CameraPos - WorldPosition;
float camDist = length(toCam);
float3 ViewDir = toCam / max(camDist, 1e-5);
float mu = dot(rd, ViewDir);
float rn = r / max(SunRadius, 1.0);
float projR = rn * sqrt(max(0.0, 1.0 - mu * mu));   // экранный радиус, R☉ (0 — центр, 1 — лимб)

// закрыт ли пиксель фотосферой: луч камера→пиксель пересекает диск?
float3 RayDir = -ViewDir;
float tHit = dot(SunCenter - CameraPos, RayDir);
float3 rayClosest = CameraPos + RayDir * tHit;
float occluded = (tHit > 0.0 && tHit < camDist && length(rayClosest - SunCenter) < SunRadius) ? 1.0 : 0.0;

// камера вне оболочки? (тогда гасим свечение поверх диска; изнутри — не гасим)
float camR = length(CameraPos - SunCenter) / max(SunRadius, 1.0);
float outsideCam = saturate((camR - rn) * 4.0 / max(rn, 1.0));
float diskGuard = 1.0 - outsideCam * (1.0 - smoothstep(0.97, 1.05, projR));

// затухание от лимба наружу и у силуэта меша
float t = saturate((projR - 1.0) / max(rn - 1.0, 1e-3));
float reach = 2.5 / max(Extent, 0.5);
float fall = pow(max(1.0 - t, 0.0), 1.15 * reach);
float outerFade = 1.0 - smoothstep(0.90, 1.0, projR / max(rn, 1e-3));

// плавное затухание при проходе камеры сквозь оболочку
float nearFade = saturate(camDist / max(0.01 * SunRadius, 1.0));

// крупные стримеры — шум по направлению (низкая частота, медленный дрейф)
float3 nq = rd * 3.4 + float3(Time * 0.010, Time * 0.007, -Time * 0.005);
float nsum = 0.0;
float namp = 0.55;
float ntot = 0.0;
float3 nqr = nq;
for (int no = 0; no < 2; no++)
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
float bigStream = nsum / max(ntot, 1e-4);

// тонкие радиальные лучи: шум по направлению, перпендикулярному взгляду —
// постоянен вдоль экранного луча → радиальные нити без швов и стыков
float3 pr = rd - ViewDir * mu;
float3 prN = normalize(pr + float3(1e-5, 1e-5, 1e-5));
float3 yq = prN * 8.0 + float3(0.0, 0.0, Time * 0.06);
float ysum = 0.0;
float yamp = 0.6;
float ytot = 0.0;
float3 yqr = yq;
for (int yo = 0; yo < 2; yo++)
{
	float3 yic = floor(yqr);
	float3 yfc = frac(yqr);
	yfc = yfc * yfc * (3.0 - 2.0 * yfc);
	float3 ysd = float3(41.3, 17.9, 63.7);
	float ya000 = frac(sin(dot(yic + float3(0.0, 0.0, 0.0), ysd)) * 43758.5453);
	float ya100 = frac(sin(dot(yic + float3(1.0, 0.0, 0.0), ysd)) * 43758.5453);
	float ya010 = frac(sin(dot(yic + float3(0.0, 1.0, 0.0), ysd)) * 43758.5453);
	float ya110 = frac(sin(dot(yic + float3(1.0, 1.0, 0.0), ysd)) * 43758.5453);
	float ya001 = frac(sin(dot(yic + float3(0.0, 0.0, 1.0), ysd)) * 43758.5453);
	float ya101 = frac(sin(dot(yic + float3(1.0, 0.0, 1.0), ysd)) * 43758.5453);
	float ya011 = frac(sin(dot(yic + float3(0.0, 1.0, 1.0), ysd)) * 43758.5453);
	float ya111 = frac(sin(dot(yic + float3(1.0, 1.0, 1.0), ysd)) * 43758.5453);
	float yax00 = lerp(ya000, ya100, yfc.x);
	float yax10 = lerp(ya010, ya110, yfc.x);
	float yax01 = lerp(ya001, ya101, yfc.x);
	float yax11 = lerp(ya011, ya111, yfc.x);
	float yaxy0 = lerp(yax00, yax10, yfc.y);
	float yaxy1 = lerp(yax01, yax11, yfc.y);
	ysum += yamp * lerp(yaxy0, yaxy1, yfc.z);
	ytot += yamp;
	yamp *= 0.5;
	yqr = yqr * 2.11 + float3(7.7, 23.9, 13.1);
}
float fineRay = ysum / max(ytot, 1e-4);

float stream = 0.42 + 0.85 * bigStream * (0.5 + 0.8 * fineRay);

// полярные дыры: у полюсов структура короче (ось Z — мировая конвенция)
float polar = 1.0 - 0.42 * smoothstep(0.45, 0.92, abs(rd.z));

float bri = fall * outerFade * diskGuard * stream * polar * nearFade * Intensity;
bri *= 1.0 - occluded;

// цвет: у лимба белая K-корона, наружу теплее — F-корона (пыль)
float3 col = lerp(float3(0.98, 0.99, 1.0), float3(1.0, 0.93, 0.85), saturate(t * 1.2));
// высокая температура короны → лёгкий голубоватый оттенок
float hot = saturate(log2(max(CoronaTemperature, 1.0) / 5778.0) / 18.0);
col = lerp(col, col * float3(0.94, 0.97, 1.05), hot * 0.5);

return float4(col * bri * 1.2, 1.0);
)");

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

	FString ChromosphereHLSL = TEXT(R"(
// Хромосфера: H-альфа кольцо на лимбе (projR = 1) с рваным краем спикул,
// работает и изнутри оболочки (пролёт планеты).
float3 rel = WorldPosition - SunCenter;
float r = length(rel);
float3 rd = rel / max(r, 1e-5);
float3 toCam = CameraPos - WorldPosition;
float camDist = length(toCam);
float3 ViewDir = toCam / max(camDist, 1e-5);
float mu = dot(rd, ViewDir);
float rn = r / max(SunRadius, 1.0);
float projR = rn * sqrt(max(0.0, 1.0 - mu * mu));

// окклюзия фотосферой (дальняя сторона оболочки за диском)
float3 RayDir = -ViewDir;
float tHit = dot(SunCenter - CameraPos, RayDir);
float3 rayClosest = CameraPos + RayDir * tHit;
float occluded = (tHit > 0.0 && tHit < camDist && length(rayClosest - SunCenter) < SunRadius) ? 1.0 : 0.0;

float nearFade = saturate(camDist / max(0.01 * SunRadius, 1.0));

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

// кольцо у лимба: гаусс по projR со сдвигом от спикул → рваный край (SDO)
float ringX = (projR - 1.0 + (spic - 0.5) * 0.035) * 9.0;
float ring = exp(-ringX * ringX);
// тонкая вуаль над диском (H-альфа видна и по диску)
float veil = (1.0 - smoothstep(0.45, 0.97, projR)) * 0.14;

float spMod = 0.6 + 0.85 * spic;
float bri = (ring * spMod + veil * (0.5 + 0.5 * spic)) * Intensity * nearFade;
bri *= 1.0 - occluded;

// H-альфа 656 нм: глубокий красный, в ярких ядрах — оранжевый
float3 col = lerp(float3(1.0, 0.14, 0.09), float3(1.0, 0.5, 0.28), saturate(ring * spic * 1.5));
col *= 1.25; // HDR под bloom
return float4(col * bri, 1.0);
)");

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

	FString ProminenceHLSL = TEXT(R"(
// Протуберанцы: кластеры очагов с радиальными нитями, видны только вне диска.
float3 rel = WorldPosition - SunCenter;
float r = length(rel);
float3 rd = rel / max(r, 1e-5);
float3 toCam = CameraPos - WorldPosition;
float camDist = length(toCam);
float3 ViewDir = toCam / max(camDist, 1e-5);
float mu = dot(rd, ViewDir);
float rn = r / max(SunRadius, 1.0);
float projR = rn * sqrt(max(0.0, 1.0 - mu * mu));

float3 RayDir = -ViewDir;
float tHit = dot(SunCenter - CameraPos, RayDir);
float3 rayClosest = CameraPos + RayDir * tHit;
float occluded = (tHit > 0.0 && tHit < camDist && length(rayClosest - SunCenter) < SunRadius) ? 1.0 : 0.0;

float outside = smoothstep(1.0, 1.08, projR);        // против тёмного неба
float height = 1.0 - smoothstep(1.42, 1.85, rn);     // затухание к верхушке
float nearFade = saturate(camDist / max(0.01 * SunRadius, 1.0));

// очаги: крупный шум по направлению (кластеры у активных долгот)
float3 cq = rd * 5.0 + float3(Time * 0.02, -Time * 0.015, Time * 0.01);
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

// радиальные нити: шум по направлению ⊥ взгляду — постоянен вдоль луча
float3 pr = rd - ViewDir * mu;
float3 prN = normalize(pr + float3(1e-5, 1e-5, 1e-5));
float3 yq = prN * 15.0 + float3(0.0, 0.0, Time * 0.05);
float ysum = 0.0;
float yamp = 0.6;
float ytot = 0.0;
float3 yqr = yq;
for (int yo = 0; yo < 2; yo++)
{
	float3 yic = floor(yqr);
	float3 yfc = frac(yqr);
	yfc = yfc * yfc * (3.0 - 2.0 * yfc);
	float3 ysd = float3(71.3, 13.7, 57.1);
	float ya000 = frac(sin(dot(yic + float3(0.0, 0.0, 0.0), ysd)) * 43758.5453);
	float ya100 = frac(sin(dot(yic + float3(1.0, 0.0, 0.0), ysd)) * 43758.5453);
	float ya010 = frac(sin(dot(yic + float3(0.0, 1.0, 0.0), ysd)) * 43758.5453);
	float ya110 = frac(sin(dot(yic + float3(1.0, 1.0, 0.0), ysd)) * 43758.5453);
	float ya001 = frac(sin(dot(yic + float3(0.0, 0.0, 1.0), ysd)) * 43758.5453);
	float ya101 = frac(sin(dot(yic + float3(1.0, 0.0, 1.0), ysd)) * 43758.5453);
	float ya011 = frac(sin(dot(yic + float3(0.0, 1.0, 1.0), ysd)) * 43758.5453);
	float ya111 = frac(sin(dot(yic + float3(1.0, 1.0, 1.0), ysd)) * 43758.5453);
	float yax00 = lerp(ya000, ya100, yfc.x);
	float yax10 = lerp(ya010, ya110, yfc.x);
	float yax01 = lerp(ya001, ya101, yfc.x);
	float yax11 = lerp(ya011, ya111, yfc.x);
	float yaxy0 = lerp(yax00, yax10, yfc.y);
	float yaxy1 = lerp(yax01, yax11, yfc.y);
	ysum += yamp * lerp(yaxy0, yaxy1, yfc.z);
	ytot += yamp;
	yamp *= 0.5;
	yqr = yqr * 2.07 + float3(11.7, 5.3, 7.1);
}
float strand = ysum / max(ytot, 1e-4);

float shape = smoothstep(0.56, 0.74, clump) * (0.30 + 1.1 * strand);
float bri = shape * outside * height * nearFade * Intensity;
bri *= 1.0 - occluded;

// H-альфа: красные нити, яркие сердцевины — розово-оранжевые
float3 col = lerp(float3(1.0, 0.13, 0.08), float3(1.0, 0.55, 0.35), saturate(shape * 1.4));
col *= 1.3; // HDR под bloom
return float4(col * bri, 1.0);
)");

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
