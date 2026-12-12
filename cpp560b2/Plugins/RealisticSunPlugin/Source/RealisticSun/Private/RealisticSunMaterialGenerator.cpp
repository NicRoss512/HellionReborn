// Copyright Epic Games, Inc. All Rights Reserved.

#include "RealisticSunMaterialGenerator.h"
#include "Materials/Material.h"
#include "UObject/SavePackage.h"            // UPackage::SavePackage / FSavePackageArgs
#include "Misc/PackageName.h"               // FPackageName::LongPackageNameToFilename
#include "Misc/Paths.h"                     // FPaths::GetPath
#include "AssetRegistry/AssetRegistryModule.h" // FAssetRegistryModule::AssetCreated
#include "HAL/FileManager.h"                   // IFileManager::Get()
#include "Materials/MaterialExpressionMultiply.h"
#include "Materials/MaterialExpressionScalarParameter.h"
#include "Materials/MaterialExpressionVectorParameter.h"
#include "Materials/MaterialExpressionTextureObjectParameter.h"
#include "Materials/MaterialExpressionCustom.h"
#include "Materials/MaterialExpressionConstant.h"
#include "Materials/MaterialExpressionConstant2Vector.h"
#include "Materials/MaterialExpressionConstant3Vector.h"
#include "Materials/MaterialExpressionConstant4Vector.h"
#include "Materials/MaterialExpressionWorldPosition.h"
#include "Materials/MaterialExpressionVertexNormalWS.h"
#include "Materials/MaterialExpressionPixelNormalWS.h"
#include "Materials/MaterialExpressionTime.h"
#include "Materials/MaterialExpressionAdd.h"
#include "Materials/MaterialExpressionSubtract.h"
#include "Materials/MaterialExpressionDivide.h"
#include "Materials/MaterialExpressionPower.h"
#include "Materials/MaterialExpressionLinearInterpolate.h"
#include "Materials/MaterialExpressionClamp.h"
#include "Materials/MaterialExpressionSaturate.h"
#include "Materials/MaterialExpressionAbs.h"
#include "Materials/MaterialExpressionFloor.h"
#include "Materials/MaterialExpressionFrac.h"
#include "Materials/MaterialExpressionSine.h"
#include "Materials/MaterialExpressionCosine.h"
#include "Materials/MaterialExpressionComponentMask.h"
#include "Materials/MaterialExpressionAppendVector.h"
#include "Materials/MaterialExpressionDotProduct.h"
#include "Materials/MaterialExpressionDistance.h"
#include "Materials/MaterialExpressionNormalize.h"
#include "Materials/MaterialExpressionReflectionVectorWS.h"
#include "Materials/MaterialExpressionCameraVectorWS.h"
#include "Materials/MaterialExpressionObjectPositionWS.h"
#include "Materials/MaterialExpressionObjectBounds.h"
#include "Materials/MaterialExpressionSceneDepth.h"
#include "Materials/MaterialExpressionTextureCoordinate.h"
#include "Materials/MaterialExpressionPixelDepth.h"
#include "Materials/MaterialExpressionDepthOfFieldFunction.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/Package.h"
#include "Misc/PackageName.h"
#include "HAL/PlatformFileManager.h"

#define LOCTEXT_NAMESPACE "RealisticSunMaterialGenerator"

// ============================================
// Vulkan-Compatible Shader Code
// ============================================

FString URealisticSunMaterialGenerator::GetVulkanPreamble()
{
	return FString(
		"// Vulkan-compatible shader code for UE5.6\n"
		"#define PI 3.14159265359\n"
		"#define TWO_PI 6.28318530718\n"
		"#define HALF_PI 1.57079632679\n"
		"#define GOLDEN_RATIO 1.61803398875\n"
		"#define EPSILON 0.00001\n"
		"\n"
	);
}

FString URealisticSunMaterialGenerator::GetPrecisionDefines(bool bHalfPrecision)
{
	if (bHalfPrecision)
	{
		return FString(
			"// Half precision mode for mobile/VR\n"
			"#define REAL half\n"
			"#define REAL2 half2\n"
			"#define REAL3 half3\n"
			"#define REAL4 half4\n"
		);
	}
	return FString(
		"#define REAL float\n"
		"#define REAL2 float2\n"
		"#define REAL3 float3\n"
		"#define REAL4 float4\n"
	);
}

FString URealisticSunMaterialGenerator::FixHLSLForVulkan(const FString& HLSL)
{
	FString Result = HLSL;
	
	// Vulkan uses the same HLSL syntax, but we need to ensure compatibility
	// Remove any DirectX-specific intrinsics that might cause issues
	
	return Result;
}

// ============================================
// Noise Functions (Shared across all shaders)
// ============================================

FString URealisticSunMaterialGenerator::GetNoiseFunctionsHLSL()
{
	return FString(
		// Hash function for procedural noise
		"float3 Hash3(float3 p)\n"
		"{\n"
		"    p = float3(\n"
		"        dot(p, float3(127.1, 311.7, 74.7)),\n"
		"        dot(p, float3(269.5, 183.3, 246.1)),\n"
		"        dot(p, float3(113.5, 271.9, 124.6))\n"
		"    );\n"
		"    return -1.0 + 2.0 * frac(sin(p) * 43758.5453123);\n"
		"}\n"
		"\n"
		// Value noise 3D
		"float ValueNoise3D(float3 p)\n"
		"{\n"
		"    float3 i = floor(p);\n"
		"    float3 f = frac(p);\n"
		"    \n"
		"    // Quintic interpolation\n"
		"    f = f * f * f * (f * (f * 6.0 - 15.0) + 10.0);\n"
		"    \n"
		"    return lerp(\n"
		"        lerp(\n"
		"            lerp(dot(Hash3(i + float3(0, 0, 0)), f - float3(0, 0, 0)),\n"
		"                 dot(Hash3(i + float3(1, 0, 0)), f - float3(1, 0, 0)), f.x),\n"
		"            lerp(dot(Hash3(i + float3(0, 1, 0)), f - float3(0, 1, 0)),\n"
		"                 dot(Hash3(i + float3(1, 1, 0)), f - float3(1, 1, 0)), f.x), f.y),\n"
		"        lerp(\n"
		"            lerp(dot(Hash3(i + float3(0, 0, 1)), f - float3(0, 0, 1)),\n"
		"                 dot(Hash3(i + float3(1, 0, 1)), f - float3(1, 0, 1)), f.x),\n"
		"            lerp(dot(Hash3(i + float3(0, 1, 1)), f - float3(0, 1, 1)),\n"
		"                 dot(Hash3(i + float3(1, 1, 1)), f - float3(1, 1, 1)), f.x), f.y), f.z);\n"
		"}\n"
		"\n"
		// Fractal Brownian Motion
		"float FBM(float3 p, int octaves, float lacunarity, float gain)\n"
		"{\n"
		"    float amplitude = 0.5;\n"
		"    float frequency = 1.0;\n"
		"    float sum = 0.0;\n"
		"    \n"
		"    for (int i = 0; i < 8; i++)\n"
		"    {\n"
		"        if (i >= octaves) break;\n"
		"        sum += amplitude * ValueNoise3D(p * frequency);\n"
		"        frequency *= lacunarity;\n"
		"        amplitude *= gain;\n"
		"    }\n"
		"    return sum;\n"
		"}\n"
		"\n"
		// Worley noise for cell-like structures
		"float WorleyNoise3D(float3 p, float scale)\n"
		"{\n"
		"    p *= scale;\n"
		"    float3 i = floor(p);\n"
		"    float3 f = frac(p);\n"
		"    \n"
		"    float minDist = 1.0;\n"
		"    float minDist2 = 1.0;\n"
		"    \n"
		"    for (int x = -1; x <= 1; x++)\n"
		"    {\n"
		"        for (int y = -1; y <= 1; y++)\n"
		"        {\n"
		"            for (int z = -1; z <= 1; z++)\n"
		"            {\n"
		"                float3 neighbor = float3(x, y, z);\n"
		"                float3 point = Hash3(i + neighbor) * 0.5 + 0.5;\n"
		"                float3 diff = neighbor + point - f;\n"
		"                float dist = length(diff);\n"
		"                \n"
		"                if (dist < minDist)\n"
		"                {\n"
		"                    minDist2 = minDist;\n"
		"                    minDist = dist;\n"
		"                }\n"
		"                else if (dist < minDist2)\n"
		"                {\n"
		"                    minDist2 = dist;\n"
		"                }\n"
		"            }\n"
		"        }\n"
		"    }\n"
		"    return minDist2 - minDist;\n"
		"}\n"
		"\n"
		// Voronoi edges
		"float VoronoiEdge(float3 p, float scale)\n"
		"{\n"
		"    p *= scale;\n"
		"    float3 i = floor(p);\n"
		"    float3 f = frac(p);\n"
		"    \n"
		"    float minDist = 1.0;\n"
		"    \n"
		"    for (int x = -1; x <= 1; x++)\n"
		"    {\n"
		"        for (int y = -1; y <= 1; y++)\n"
		"        {\n"
		"            for (int z = -1; z <= 1; z++)\n"
		"            {\n"
		"                float3 neighbor = float3(x, y, z);\n"
		"                float3 point = Hash3(i + neighbor) * 0.5 + 0.5;\n"
		"                float3 diff = neighbor + point - f;\n"
		"                float dist = length(diff);\n"
		"                minDist = min(minDist, dist);\n"
		"            }\n"
		"        }\n"
		"    }\n"
		"    return minDist;\n"
		"}\n"
		"\n"
		// Curl noise for plasma flow
		"float3 CurlNoise(float3 p)\n"
		"{\n"
		"    const float e = 0.1;\n"
		"    float3 dx = float3(e, 0, 0);\n"
		"    float3 dy = float3(0, e, 0);\n"
		"    float3 dz = float3(0, 0, e);\n"
		"    \n"
		"    float x = ValueNoise3D(p + dy) - ValueNoise3D(p - dy) - ValueNoise3D(p + dz) + ValueNoise3D(p - dz);\n"
		"    float y = ValueNoise3D(p + dz) - ValueNoise3D(p - dz) - ValueNoise3D(p + dx) + ValueNoise3D(p - dx);\n"
		"    float z = ValueNoise3D(p + dx) - ValueNoise3D(p - dx) - ValueNoise3D(p + dy) + ValueNoise3D(p - dy);\n"
		"    \n"
		"    return normalize(float3(x, y, z)) / (2.0 * e);\n"
		"}\n"
		"\n"
		// Turbulence for flame effects
		"float Turbulence(float3 p, int octaves, float lacunarity, float gain)\n"
		"{\n"
		"    float amplitude = 0.5;\n"
		"    float frequency = 1.0;\n"
		"    float sum = 0.0;\n"
		"    \n"
		"    for (int i = 0; i < 8; i++)\n"
		"    {\n"
		"        if (i >= octaves) break;\n"
		"        sum += amplitude * abs(ValueNoise3D(p * frequency));\n"
		"        frequency *= lacunarity;\n"
		"        amplitude *= gain;\n"
		"    }\n"
		"    return sum;\n"
		"}\n"
	);
}

// ============================================
// Blackbody Radiation
// ============================================

FString URealisticSunMaterialGenerator::GetBlackbodyHLSL()
{
	return FString(
		"// Planck's law approximation for blackbody radiation\n"
		"float3 PlanckToRGB(float temperature)\n"
		"{\n"
		"    float temp = temperature / 100.0;\n"
		"    float3 color;\n"
		"    \n"
		"    // Red channel\n"
		"    if (temp <= 66.0)\n"
		"    {\n"
		"        color.r = 1.0;\n"
		"    }\n"
		"    else\n"
		"    {\n"
		"        color.r = pow(temp - 60.0, -0.1332047592) * 329.698727446;\n"
		"        color.r = saturate(color.r / 255.0);\n"
		"    }\n"
		"    \n"
		"    // Green channel\n"
		"    if (temp <= 66.0)\n"
		"    {\n"
		"        color.g = log(temp) * 99.47095288 - 161.1195681661;\n"
		"        color.g = saturate(color.g / 255.0);\n"
		"    }\n"
		"    else\n"
		"    {\n"
		"        color.g = pow(temp - 60.0, -0.0755148492) * 288.1221695283;\n"
		"        color.g = saturate(color.g / 255.0);\n"
		"    }\n"
		"    \n"
		"    // Blue channel\n"
		"    if (temp >= 66.0)\n"
		"    {\n"
		"        color.b = 1.0;\n"
		"    }\n"
		"    else if (temp <= 19.0)\n"
		"    {\n"
		"        color.b = 0.0;\n"
		"    }\n"
		"    else\n"
		"    {\n"
		"        color.b = log(temp - 10.0) * 138.5177312231 - 305.0447927307;\n"
		"        color.b = saturate(color.b / 255.0);\n"
		"    }\n"
		"    \n"
		"    return color;\n"
		"}\n"
	);
}

// ============================================
// Granulation Shader
// ============================================

FString URealisticSunMaterialGenerator::GetGranulationHLSL()
{
	return GetNoiseFunctionsHLSL() + 
		"// Granulation pattern - convection cells\n"
		"float Granulation(float3 position, float time, float scale)\n"
		"{\n"
		"    // Base granulation using Worley noise\n"
		"    float cellDist = WorleyNoise3D(position, scale * 30.0);\n"
		"    \n"
		"    // Add temporal evolution - cells rise and fall\n"
		"    float evolution = sin(time * 0.1 + FBM(position * 5.0, 4, 2.0, 0.5) * TWO_PI) * 0.5 + 0.5;\n"
		"    \n"
		"    // Edge enhancement\n"
		"    float edges = 1.0 - VoronoiEdge(position, scale * 30.0);\n"
		"    edges = pow(edges, 0.5);\n"
		"    \n"
		"    // Combine\n"
		"    float granulation = cellDist * 0.6 + edges * 0.4;\n"
		"    granulation = granulation * 0.8 + evolution * 0.2;\n"
		"    \n"
		"    // Multi-scale granulation (mesogranulation, supergranulation)\n"
		"    float mesoGranulation = WorleyNoise3D(position, scale * 6.0) * 0.3;\n"
		"    float superGranulation = WorleyNoise3D(position, scale * 1.0) * 0.2;\n"
		"    \n"
		"    return granulation + mesoGranulation + superGranulation;\n"
		"}\n"
		"\n"
		"// Main granulation evaluation\n"
		"float EvaluateGranulation(float3 WorldPosition, float Time, float Scale, float Contrast)\n"
		"{\n"
		"    float3 normPos = normalize(WorldPosition);\n"
		"    float3 noiseCoord = normPos * 100.0;\n"
		"    \n"
		"    float granulation = Granulation(noiseCoord, Time, Scale);\n"
		"    granulation = lerp(1.0 - Contrast * 0.5, 1.0 + Contrast * 0.5, granulation);\n"
		"    \n"
		"    return granulation;\n"
		"}\n";
}

// ============================================
// Sunspot Shader
// ============================================

FString URealisticSunMaterialGenerator::GetSunspotHLSL()
{
	return GetNoiseFunctionsHLSL() +
		"// Sunspot umbral intensity\n"
		"float SunspotUmbra(float2 uv, float2 spotCenter, float spotRadius, float twistAngle, float time)\n"
		"{\n"
		"    float2 toCenter = uv - spotCenter;\n"
		"    float dist = length(toCenter);\n"
		"    \n"
		"    if (dist > spotRadius)\n"
		"        return 1.0;\n"
		"    \n"
		"    float normalizedDist = dist / spotRadius;\n"
		"    \n"
		"    // Twisted magnetic field effect\n"
		"    float angle = atan2(toCenter.y, toCenter.x);\n"
		"    float twist = twistAngle * (1.0 - normalizedDist) * 0.1;\n"
		"    float twistedDist = dist * (1.0 + 0.2 * sin(angle + twist + time * 0.05));\n"
		"    \n"
		"    float umbraRadius = spotRadius * 0.4;\n"
		"    float umbra = smoothstep(umbraRadius * 0.5, umbraRadius, twistedDist);\n"
		"    \n"
		"    return umbra;\n"
		"}\n"
		"\n"
		"// Sunspot penumbra with radial fibrils\n"
		"float SunspotPenumbra(float2 uv, float2 spotCenter, float spotRadius, float twistAngle, float time)\n"
		"{\n"
		"    float2 toCenter = uv - spotCenter;\n"
		"    float dist = length(toCenter);\n"
		"    \n"
		"    if (dist > spotRadius)\n"
		"        return 1.0;\n"
		"    \n"
		"    float normalizedDist = dist / spotRadius;\n"
		"    \n"
		"    if (normalizedDist < 0.4)\n"
		"        return 0.0;\n"
		"    \n"
		"    float penumbraRadius = spotRadius;\n"
		"    float innerRadius = spotRadius * 0.4;\n"
		"    \n"
		"    float angle = atan2(toCenter.y, toCenter.x);\n"
		"    float radialPattern = sin(angle * 20.0 + twistAngle + time * 0.02);\n"
		"    radialPattern = radialPattern * 0.5 + 0.5;\n"
		"    \n"
		"    float twistIntensity = 1.0 - (normalizedDist - 0.4) / 0.6;\n"
		"    radialPattern += twistAngle * twistIntensity * 0.01;\n"
		"    \n"
		"    float penumbra = smoothstep(innerRadius, penumbraRadius, dist);\n"
		"    penumbra = lerp(0.3, 0.8, penumbra);\n"
		"    penumbra *= 0.9 + 0.1 * radialPattern;\n"
		"    \n"
		"    return penumbra;\n"
		"}\n"
		"\n"
		"// Complete sunspot function\n"
		"float SunspotIntensity(float2 uv, float2 spotCenter, float spotRadius, float twistAngle, float umbraIntensity, float time)\n"
		"{\n"
		"    float umbra = SunspotUmbra(uv, spotCenter, spotRadius, twistAngle, time);\n"
		"    float penumbra = SunspotPenumbra(uv, spotCenter, spotRadius, twistAngle, time);\n"
		"    \n"
		"    float spot = lerp(umbraIntensity, 1.0, lerp(umbra * 0.3, penumbra, smoothstep(0.35, 0.45, length(uv - spotCenter) / spotRadius)));\n"
		"    \n"
		"    return spot;\n"
		"}\n"
		"\n"
		"// Evaluate all sunspots on surface\n"
		"float EvaluateSunspots(float3 WorldPosition, float Time, float SunspotCount,\n"
		"                       float4 Spot0, float4 Spot1, float4 Spot2, float4 Spot3,\n"
		"                       float4 Spot4, float4 Spot5, float4 Spot6, float4 Spot7)\n"
		"{\n"
		"    float3 normPos = normalize(WorldPosition);\n"
		"    float lat = asin(normPos.y) * 180.0 / PI;\n"
		"    float lon = atan2(normPos.z, normPos.x) * 180.0 / PI;\n"
		"    \n"
		"    float spotMultiplier = 1.0;\n"
		"    \n"
		"    float4 spots[8] = { Spot0, Spot1, Spot2, Spot3, Spot4, Spot5, Spot6, Spot7 };\n"
		"    \n"
		"    for (int i = 0; i < 8; i++)\n"
		"    {\n"
		"        if (i >= int(SunspotCount)) break;\n"
		"        \n"
		"        float spotLat = spots[i].x;\n"
		"        float spotLon = spots[i].y;\n"
		"        float spotSize = spots[i].z;\n"
		"        float spotTwist = spots[i].w;\n"
		"        \n"
		"        float latDiff = lat - spotLat;\n"
		"        float lonDiff = lon - spotLon;\n"
		"        \n"
		"        if (lonDiff > 180.0) lonDiff -= 360.0;\n"
		"        if (lonDiff < -180.0) lonDiff += 360.0;\n"
		"        \n"
		"        float angularDist = sqrt(latDiff * latDiff + lonDiff * lonDiff);\n"
		"        \n"
		"        if (angularDist < spotSize * 3.0)\n"
		"        {\n"
		"            float2 spotUV = float2(angularDist / (spotSize * 3.0), 0.5);\n"
		"            float2 spotCenter = float2(0.0, 0.5);\n"
		"            \n"
		"            float spot = SunspotIntensity(spotUV, spotCenter, 1.0, spotTwist, 0.2, Time);\n"
		"            spotMultiplier = min(spotMultiplier, spot);\n"
		"        }\n"
		"    }\n"
		"    \n"
		"    return spotMultiplier;\n"
		"}\n";
}

// ============================================
// Faculae Shader
// ============================================

FString URealisticSunMaterialGenerator::GetFaculaeHLSL()
{
	return GetNoiseFunctionsHLSL() +
		"// Faculae (bright regions around sunspots, more visible near limb)\n"
		"float EvaluateFaculae(float3 WorldPosition, float3 WorldNormal, float3 ViewDir, float Time, float ActivityLevel)\n"
		"{\n"
		"    float limbFactor = 1.0 - max(0.0, dot(WorldNormal, ViewDir));\n"
		"    limbFactor = pow(limbFactor, 2.0);\n"
		"    \n"
		"    float3 noiseCoord = normalize(WorldPosition) * 100.0;\n"
		"    \n"
		"    float brightPoints = WorleyNoise3D(noiseCoord * 50.0 + Time * 0.01, 1.0);\n"
		"    brightPoints = pow(brightPoints, 3.0);\n"
		"    \n"
		"    float network = FBM(noiseCoord * 10.0 + float3(Time * 0.005, 0, 0), 4, 2.0, 0.5);\n"
		"    network = smoothstep(0.3, 0.7, network);\n"
		"    \n"
		"    return brightPoints * limbFactor * ActivityLevel + network * 0.1 * ActivityLevel;\n"
		"}\n";
}

// ============================================
// Complete Surface Shader
// ============================================

FString URealisticSunMaterialGenerator::GetCoronaCompositeHLSL()
{
	return GetNoiseFunctionsHLSL() + GetBlackbodyHLSL() +
		"// K-corona: Thomson scattering\n"
		"float KCorona(float3 viewDir, float3 sunDir, float distance, float time)\n"
		"{\n"
		"    float intensity = 1.0 / (distance * distance + 1.0);\n"
		"    float scattering = 1.0 + pow(max(0.0, dot(viewDir, sunDir)), 4.0);\n"
		"    float density = FBM(viewDir * 5.0 + time * 0.01, 4, 2.0, 0.5);\n"
		"    density = lerp(0.8, 1.2, density);\n"
		"    return intensity * scattering * density;\n"
		"}\n"
		"\n"
		"// F-corona: Dust scattering\n"
		"float FCorona(float3 viewDir, float3 sunDir, float3 upDir, float distance)\n"
		"{\n"
		"    float elongation = 1.0 / (abs(viewDir.y) + 0.1);\n"
		"    elongation = pow(elongation, 0.3);\n"
		"    float intensity = 1.0 / pow(distance + 1.0, 1.5);\n"
		"    float dustBands = sin(viewDir.y * 20.0) * 0.5 + 0.5;\n"
		"    dustBands = lerp(0.9, 1.0, dustBands);\n"
		"    return intensity * elongation * dustBands * 0.3;\n"
		"}\n"
		"\n"
		"// E-corona: Hot ion emission\n"
		"float3 ECorona(float3 viewDir, float3 sunDir, float distance, float time, float temperature)\n"
		"{\n"
		"    float intensity = 1.0 / (distance * distance + 0.5);\n"
		"    float plasma = FBM(viewDir * 10.0 + CurlNoise(viewDir * 3.0 + time * 0.02) * 0.5, 6, 2.0, 0.5);\n"
		"    \n"
		"    float3 color;\n"
		"    if (temperature > 1500000.0)\n"
		"    {\n"
		"        color = float3(0.3, 1.0, 0.4); // Green Fe XIV\n"
		"    }\n"
		"    else\n"
		"    {\n"
		"        color = float3(1.0, 0.4, 0.3); // Red Fe X\n"
		"    }\n"
		"    \n"
		"    return color * intensity * plasma * 0.5;\n"
		"}\n"
		"\n"
		"// Coronal streamers\n"
		"float CoronalStreamers(float3 position, float3 sunCenter, float time, float activityLevel)\n"
		"{\n"
		"    float3 radial = normalize(position - sunCenter);\n"
		"    float3 localPos = position - sunCenter;\n"
		"    float distance = length(localPos);\n"
		"    \n"
		"    float theta = acos(radial.y);\n"
		"    float phi = atan2(radial.z, radial.x);\n"
		"    \n"
		"    float streamerBelt = cos(theta - PI * 0.5);\n"
		"    streamerBelt = pow(abs(streamerBelt), 0.5 + (1.0 - activityLevel) * 0.5);\n"
		"    \n"
		"    float streamers = 0.0;\n"
		"    int numStreamers = int(8.0 + activityLevel * 8.0);\n"
		"    \n"
		"    for (int i = 0; i < 16; i++)\n"
		"    {\n"
		"        if (i >= numStreamers) break;\n"
		"        \n"
		"        float streamerAngle = TWO_PI * float(i) / float(numStreamers);\n"
		"        float angleDiff = abs(phi - streamerAngle);\n"
		"        angleDiff = min(angleDiff, TWO_PI - angleDiff);\n"
		"        \n"
		"        float width = 0.1 + activityLevel * 0.2;\n"
		"        float streamer = exp(-angleDiff * angleDiff / (width * width));\n"
		"        float radialFade = exp(-distance * 0.5);\n"
		"        streamers += streamer * radialFade;\n"
		"    }\n"
		"    \n"
		"    float noise = FBM(radial * 20.0 + time * 0.01, 4, 2.0, 0.5);\n"
		"    streamers *= lerp(0.7, 1.3, noise);\n"
		"    \n"
		"    return streamers * streamerBelt;\n"
		"}\n"
		"\n"
		"// Coronal holes\n"
		"float CoronalHoles(float3 position, float3 sunCenter, float time, float activityLevel)\n"
		"{\n"
		"    float3 radial = normalize(position - sunCenter);\n"
		"    \n"
		"    float polarHole = abs(radial.y);\n"
		"    float holeSize = 0.7 - activityLevel * 0.4;\n"
		"    polarHole = smoothstep(holeSize - 0.1, holeSize + 0.1, polarHole);\n"
		"    \n"
		"    float equatorialHole = 1.0 - abs(radial.y);\n"
		"    equatorialHole = smoothstep(0.8, 1.0, equatorialHole) * activityLevel;\n"
		"    \n"
		"    float boundary = FBM(radial * 15.0 + time * 0.005, 3, 2.0, 0.6);\n"
		"    boundary = lerp(0.85, 1.15, boundary);\n"
		"    \n"
		"    return max(polarHole, equatorialHole) * boundary;\n"
		"}\n"
		"\n"
		"// Main corona evaluation\n"
		"float3 EvaluateCorona(float3 WorldPosition, float3 SunCenter, float SunRadius,\n"
		"                       float Time, float Intensity, float Extent, float Temperature, float Activity)\n"
		"{\n"
		"    float3 localPos = WorldPosition - SunCenter;\n"
		"    float distance = length(localPos) / SunRadius;\n"
		"    \n"
		"    if (distance < 1.0 || distance > Extent)\n"
		"        return float3(0, 0, 0);\n"
		"    \n"
		"    float3 radial = normalize(localPos);\n"
		"    float3 viewDir = radial;\n"
		"    float3 sunDir = -radial;\n"
		"    float3 upDir = float3(0, 1, 0);\n"
		"    \n"
		"    float kCorona = KCorona(viewDir, sunDir, distance - 1.0, Time);\n"
		"    float fCorona = FCorona(viewDir, sunDir, upDir, distance - 1.0);\n"
		"    float3 eCorona = ECorona(radial, sunDir, distance - 1.0, Time, Temperature);\n"
		"    \n"
		"    float streamers = CoronalStreamers(WorldPosition, SunCenter, Time, Activity);\n"
		"    float holes = CoronalHoles(WorldPosition, SunCenter, Time, Activity);\n"
		"    \n"
		"    float3 corona = float3(0, 0, 0);\n"
		"    corona += float3(1.0, 0.98, 0.95) * kCorona * 1.5;\n"
		"    corona += float3(1.0, 0.9, 0.8) * fCorona;\n"
		"    corona += eCorona;\n"
		"    corona *= 1.0 + streamers * 0.5;\n"
		"    corona *= 1.0 - holes * 0.7;\n"
		"    \n"
		"    float distanceFade = 1.0 / pow(distance, 2.0);\n"
		"    corona *= distanceFade;\n"
		"    \n"
		"    float extentFade = smoothstep(Extent, Extent * 0.5, distance);\n"
		"    corona *= extentFade;\n"
		"    corona *= Intensity;\n"
		"    \n"
		"    return corona;\n"
		"}\n";
}

// ============================================
// Chromosphere Shader
// ============================================

FString URealisticSunMaterialGenerator::GetChromosphereHLSL()
{
	return GetNoiseFunctionsHLSL() +
		"// Spicules - jet-like features\n"
		"float Spicules(float3 position, float3 sunCenter, float time, float activityLevel)\n"
		"{\n"
		"    float3 radial = normalize(position - sunCenter);\n"
		"    float theta = acos(radial.y);\n"
		"    float phi = atan2(radial.z, radial.x);\n"
		"    \n"
		"    float density = 0.0;\n"
		"    \n"
		"    for (int i = 0; i < 20; i++)\n"
		"    {\n"
		"        float basePhi = TWO_PI * float(i) / 20.0;\n"
		"        \n"
		"        float animPhi = basePhi + sin(time * 0.05 + float(i)) * 0.1;\n"
		"        float animTheta = PI * 0.5 + sin(time * 0.03 + float(i) * 1.3) * 0.3;\n"
		"        \n"
		"        float phiDiff = abs(phi - animPhi);\n"
		"        phiDiff = min(phiDiff, TWO_PI - phiDiff);\n"
		"        \n"
		"        float thetaDiff = abs(theta - animTheta);\n"
		"        float dist = sqrt(phiDiff * phiDiff + thetaDiff * thetaDiff);\n"
		"        \n"
		"        float spicule = exp(-dist * dist * 100.0);\n"
		"        float heightPulse = sin(time * 0.2 + float(i) * 0.7) * 0.5 + 0.5;\n"
		"        spicule *= heightPulse;\n"
		"        \n"
		"        density += spicule;\n"
		"    }\n"
		"    \n"
		"    return density * activityLevel;\n"
		"}\n"
		"\n"
		"// Chromospheric network\n"
		"float ChromosphericNetwork(float3 position, float3 sunCenter, float time)\n"
		"{\n"
		"    float3 radial = normalize(position - sunCenter);\n"
		"    \n"
		"    float network = WorleyNoise3D(radial * 8.0, 1.0);\n"
		"    network = pow(network, 0.7);\n"
		"    \n"
		"    float variation = FBM(radial * 20.0 + time * 0.01, 3, 2.0, 0.5);\n"
		"    network *= lerp(0.8, 1.2, variation);\n"
		"    \n"
		"    return network;\n"
		"}\n"
		"\n"
		"// H-alpha emission color\n"
		"float3 HAlphaColor(float intensity, float temperature)\n"
		"{\n"
		"    float3 baseColor = float3(1.0, 0.15, 0.1);\n"
		"    \n"
		"    float tempFactor = saturate((temperature - 6000.0) / 20000.0);\n"
		"    baseColor = lerp(baseColor, float3(1.0, 0.3, 0.2), tempFactor);\n"
		"    \n"
		"    return baseColor * intensity;\n"
		"}\n"
		"\n"
		"// Main chromosphere evaluation\n"
		"float3 EvaluateChromosphere(float3 WorldPosition, float3 WorldNormal, float3 ViewDir,\n"
		"                             float3 SunCenter, float SunRadius, float Time, float Intensity, float Activity)\n"
		"{\n"
		"    float3 localPos = WorldPosition - SunCenter;\n"
		"    float distance = length(localPos) / SunRadius;\n"
		"    \n"
		"    if (distance < 1.0 || distance > 1.05)\n"
		"        return float3(0, 0, 0);\n"
		"    \n"
		"    float3 radial = normalize(localPos);\n"
		"    \n"
		"    float spicules = Spicules(WorldPosition, SunCenter, Time, Activity);\n"
		"    float network = ChromosphericNetwork(WorldPosition, SunCenter, Time);\n"
		"    \n"
		"    float chromosphere = spicules * 2.0 + network * 0.3;\n"
		"    \n"
		"    float limbFactor = 1.0 - max(0.0, dot(radial, ViewDir));\n"
		"    limbFactor = pow(limbFactor, 0.3);\n"
		"    chromosphere *= limbFactor;\n"
		"    \n"
		"    float3 color = HAlphaColor(chromosphere, 10000.0);\n"
		"    \n"
		"    return color * Intensity;\n"
		"}\n";
}

// ============================================
// Prominence Shader
// ============================================

FString URealisticSunMaterialGenerator::GetProminenceHLSL()
{
	return GetNoiseFunctionsHLSL() +
		"// Magnetic field line shape\n"
		"float3 MagneticFieldLine(float t, float baseLat, float baseLon, float height, float arcSpan, float twist)\n"
		"{\n"
		"    float phi = t * PI;\n"
		"    \n"
		"    float theta = baseLon * PI / 180.0;\n"
		"    float lat = baseLat * PI / 180.0;\n"
		"    \n"
		"    float archHeight = sin(phi) * height;\n"
		"    float archSpan = cos(phi) * arcSpan * 0.5;\n"
		"    \n"
		"    float twistAngle = twist * t * PI;\n"
		"    \n"
		"    float x = cos(theta + archSpan * PI / 180.0 + twistAngle) * (1.0 + archHeight);\n"
		"    float y = sin(lat + twistAngle * 0.1) * sin(phi) * 0.2 + archHeight * 0.3;\n"
		"    float z = sin(theta + archSpan * PI / 180.0 + twistAngle) * (1.0 + archHeight);\n"
		"    \n"
		"    return float3(x, y, z);\n"
		"}\n"
		"\n"
		"// Plasma density along prominence\n"
		"float ProminenceDensity(float3 position, float3 fieldPoint, float plasmaTemp, float time)\n"
		"{\n"
		"    float dist = length(position - fieldPoint);\n"
		"    float density = exp(-dist * dist * 10.0);\n"
		"    \n"
		"    float turb = Turbulence(position * 5.0 + time * 0.1, 4, 2.0, 0.5);\n"
		"    density *= lerp(0.7, 1.3, turb);\n"
		"    \n"
		"    float tempFactor = saturate(plasmaTemp / 20000.0);\n"
		"    density *= lerp(0.5, 1.5, tempFactor);\n"
		"    \n"
		"    return density;\n"
		"}\n"
		"\n"
		"// Quiescent prominence\n"
		"float QuiescentProminence(float3 position, float3 sunCenter, float baseLat, float baseLon,\n"
		"                          float height, float arcSpan, float time, float sunRadius)\n"
		"{\n"
		"    float3 radial = normalize(position - sunCenter);\n"
		"    \n"
		"    float prominence = 0.0;\n"
		"    \n"
		"    for (float t = 0.0; t <= 1.0; t += 0.05)\n"
		"    {\n"
		"        float3 fieldPoint = MagneticFieldLine(t, baseLat, baseLon, height, arcSpan, 0.0);\n"
		"        fieldPoint = fieldPoint * sunRadius + sunCenter;\n"
		"        \n"
		"        float density = ProminenceDensity(position, fieldPoint, 10000.0, time);\n"
		"        prominence = max(prominence, density);\n"
		"    }\n"
		"    \n"
		"    float sheet = 1.0 - abs(radial.y - sin(baseLat * PI / 180.0));\n"
		"    sheet = pow(sheet, 4.0);\n"
		"    \n"
		"    return prominence * sheet;\n"
		"}\n"
		"\n"
		"// Main prominence evaluation\n"
		"float3 EvaluateProminences(float3 WorldPosition, float3 SunCenter, float SunRadius, float Time,\n"
		"                            float ProminenceCount, float4 Prom0, float4 Prom1, float4 Prom2, float4 Prom3)\n"
		"{\n"
		"    float3 localPos = WorldPosition - SunCenter;\n"
		"    float distance = length(localPos) / SunRadius;\n"
		"    \n"
		"    if (distance < 1.0 || distance > 1.5)\n"
		"        return float3(0, 0, 0);\n"
		"    \n"
		"    float3 result = float3(0, 0, 0);\n"
		"    \n"
		"    float4 proms[4] = { Prom0, Prom1, Prom2, Prom3 };\n"
		"    \n"
		"    for (int i = 0; i < 4; i++)\n"
		"    {\n"
		"        if (i >= int(ProminenceCount)) break;\n"
		"        \n"
		"        float baseLat = proms[i].x;\n"
		"        float baseLon = proms[i].y;\n"
		"        float height = proms[i].z;\n"
		"        float intensity = proms[i].w;\n"
		"        \n"
		"        float prom = QuiescentProminence(WorldPosition, SunCenter, baseLat, baseLon, height, 30.0, Time, SunRadius);\n"
		"        \n"
		"        float3 baseColor = float3(1.0, 0.15, 0.1);\n"
		"        float tempFactor = saturate(height * 2.0);\n"
		"        baseColor = lerp(baseColor, float3(1.0, 0.3, 0.2), tempFactor);\n"
		"        \n"
		"        result += baseColor * prom * intensity;\n"
		"    }\n"
		"    \n"
		"    return result;\n"
		"}\n";
}

// ============================================
// Optical Effects Shader
// ============================================

FString URealisticSunMaterialGenerator::GetOpticalEffectsHLSL()
{
	return 
		"// God rays (volumetric light)\n"
		"float3 GodRays(float2 UV, float2 SunScreenPos, float Intensity, float Decay, float Exposure, float Time)\n"
		"{\n"
		"    float3 Color = float3(0, 0, 0);\n"
		"    \n"
		"    float2 DeltaUV = (UV - SunScreenPos) / 32.0;\n"
		"    float2 SampleUV = SunScreenPos;\n"
		"    \n"
		"    float illuminationDecay = 1.0;\n"
		"    \n"
		"    for (int i = 0; i < 32; i++)\n"
		"    {\n"
		"        SampleUV += DeltaUV;\n"
		"        \n"
		"        if (SampleUV.x < 0.0 || SampleUV.x > 1.0 || SampleUV.y < 0.0 || SampleUV.y > 1.0)\n"
		"            continue;\n"
		"        \n"
		"        float noise = frac(sin(dot(SampleUV * 100.0, float2(12.9898, 78.233))) * 43758.5453);\n"
		"        float dust = smoothstep(0.3, 0.7, noise) * 0.5;\n"
		"        \n"
		"        float contribution = illuminationDecay * (1.0 + dust);\n"
		"        Color += float3(1.0, 0.95, 0.9) * contribution * 0.03;\n"
		"        \n"
		"        illuminationDecay *= Decay;\n"
		"    }\n"
		"    \n"
		"    return Color * Exposure * Intensity;\n"
		"}\n"
		"\n"
		"// Ghost flare element\n"
		"float3 GhostFlare(float2 UV, float2 SunScreenPos, float Intensity, float2 Offset, float Size, float3 Color)\n"
		"{\n"
		"    float2 GhostPos = SunScreenPos + Offset;\n"
		"    float Dist = length(UV - GhostPos);\n"
		"    \n"
		"    float Flare = smoothstep(Size, Size * 0.1, Dist);\n"
		"    \n"
		"    float3 AberratedColor = Color;\n"
		"    AberratedColor.r *= 1.0 + Dist * 2.0;\n"
		"    AberratedColor.b *= 1.0 - Dist * 1.0;\n"
		"    AberratedColor = saturate(AberratedColor);\n"
		"    \n"
		"    return AberratedColor * Flare * Intensity;\n"
		"}\n"
		"\n"
		"// Anamorphic lens flare\n"
		"float3 AnamorphicFlare(float2 UV, float2 SunScreenPos, float Intensity, float Width, float Height, float3 Color)\n"
		"{\n"
		"    float dx = abs(UV.x - SunScreenPos.x);\n"
		"    float dy = abs(UV.y - SunScreenPos.y);\n"
		"    \n"
		"    float Flare = exp(-dx * dx * Width - dy * dy * Height);\n"
		"    \n"
		"    float3 Chromatic = float3(\n"
		"        exp(-dx * dx * Width * 0.9),\n"
		"        exp(-dx * dx * Width * 1.0),\n"
		"        exp(-dx * dx * Width * 1.1)\n"
		"    );\n"
		"    \n"
		"    return Chromatic * Flare * Intensity * Color;\n"
		"}\n"
		"\n"
		"// Diffraction spikes\n"
		"float3 DiffractionSpikes(float2 UV, float2 SunScreenPos, float Intensity, int NumSpikes, float Length, float Width, float3 Color)\n"
		"{\n"
		"    float2 Delta = UV - SunScreenPos;\n"
		"    float Dist = length(Delta);\n"
		"    float Angle = atan2(Delta.y, Delta.x);\n"
		"    \n"
		"    float Spikes = 0.0;\n"
		"    \n"
		"    for (int i = 0; i < 8; i++)\n"
		"    {\n"
		"        if (i >= NumSpikes) break;\n"
		"        \n"
		"        float SpikeAngle = PI * float(i) / float(NumSpikes);\n"
		"        \n"
		"        float AngleDiff = abs(Angle - SpikeAngle);\n"
		"        AngleDiff = min(AngleDiff, PI - AngleDiff);\n"
		"        AngleDiff = min(AngleDiff, abs(AngleDiff - PI));\n"
		"        \n"
		"        float Spike = exp(-AngleDiff * AngleDiff * Width * 100.0);\n"
		"        Spike *= exp(-Dist * Length * 10.0);\n"
		"        \n"
		"        Spikes += Spike;\n"
		"    }\n"
		"    \n"
		"    return Color * Spikes * Intensity;\n"
		"}\n"
		"\n"
		"// Complete lens flare\n"
		"float3 FullLensFlare(float2 UV, float2 SunScreenPos, float Intensity)\n"
		"{\n"
		"    float3 Flare = float3(0, 0, 0);\n"
		"    \n"
		"    Flare += GhostFlare(UV, SunScreenPos, Intensity * 0.3, float2(0.5, 0.0), 0.1, float3(1, 0.9, 0.8));\n"
		"    Flare += GhostFlare(UV, SunScreenPos, Intensity * 0.2, float2(-0.3, 0.1), 0.08, float3(0.8, 0.9, 1.0));\n"
		"    Flare += GhostFlare(UV, SunScreenPos, Intensity * 0.15, float2(0.7, -0.05), 0.05, float3(1, 0.95, 0.85));\n"
		"    Flare += GhostFlare(UV, SunScreenPos, Intensity * 0.1, float2(-0.5, -0.2), 0.03, float3(0.9, 1.0, 0.9));\n"
		"    Flare += GhostFlare(UV, SunScreenPos, Intensity * 0.25, float2(0.3, 0.15), 0.12, float3(1, 0.85, 0.7));\n"
		"    \n"
		"    Flare += AnamorphicFlare(UV, SunScreenPos, Intensity * 0.4, 1.0, 50.0, float3(0.8, 0.9, 1.0));\n"
		"    Flare += DiffractionSpikes(UV, SunScreenPos, Intensity * 0.3, 4, 0.5, 1.0, float3(1, 0.95, 0.9));\n"
		"    \n"
		"    return Flare;\n"
		"}\n"
		"\n"
		"// Main optical effects evaluation\n"
		"float3 EvaluateOpticalEffects(float2 UV, float2 SunScreenPos, float Time,\n"
		"                               float GodRayIntensity, float GodRayDecay, float GodRayExposure,\n"
		"                               float LensFlareIntensity)\n"
		"{\n"
		"    float3 Result = float3(0, 0, 0);\n"
		"    \n"
		"    Result += GodRays(UV, SunScreenPos, GodRayIntensity, GodRayDecay, GodRayExposure, Time);\n"
		"    Result += FullLensFlare(UV, SunScreenPos, LensFlareIntensity);\n"
		"    \n"
		"    return Result;\n"
		"}\n";
}

// ============================================
// Load Shader Code
// ============================================

FSunShaderCode URealisticSunMaterialGenerator::LoadShaderCode()
{
	FSunShaderCode Code;
	Code.NoiseFunctions = GetNoiseFunctionsHLSL();
	Code.GranulationCode = GetGranulationHLSL();
	Code.SunspotCode = GetSunspotHLSL();
	Code.FaculaeCode = GetFaculaeHLSL();
	Code.CoronaCode = GetCoronaCompositeHLSL();
	Code.ChromosphereCode = GetChromosphereHLSL();
	Code.ProminenceCode = GetProminenceHLSL();
	Code.OpticalEffectsCode = GetOpticalEffectsHLSL();
	Code.BlackbodyCode = GetBlackbodyHLSL();
	return Code;
}

// ============================================
// Material Asset Helpers
// ============================================

UMaterial* URealisticSunMaterialGenerator::CreateMaterialAsset(const FString& PackagePath, const FString& MaterialName)
{
	FString FullPackagePath = PackagePath + MaterialName;

#if !WITH_EDITOR
	// В готовой сборке материалы НЕ генерируются: без редактора нет ни обвязки
	// выражений (WITH_EDITOR), ни компилятора шейдеров. Только загрузка ассета,
	// который был сгенерирован в редакторе и сварен при паковке.
	FString FullObjectPath = FullPackagePath + TEXT(".") + MaterialName;
	if (UMaterialInterface* Loaded = LoadObject<UMaterialInterface>(nullptr, *FullObjectPath))
	{
		if (UMaterial* LoadedMaterial = Cast<UMaterial>(Loaded))
		{
			return LoadedMaterial;
		}
		UE_LOG(LogTemp, Error, TEXT("Sun asset %s is not a UMaterial"), *FullObjectPath);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Sun material %s not found in build. Open the editor, press Play once to generate it, then rebuild."), *FullObjectPath);
	}
	return nullptr;
#else
	// Редактор: если ассет уже существует — убираем его из пакета, чтобы
	// пересоздать граф с актуальным HLSL из кода (правки подхватятся при Play).
	FString FullObjectPath = FullPackagePath + TEXT(".") + MaterialName;
	if (UMaterial* Old = LoadObject<UMaterial>(nullptr, *FullObjectPath))
	{
		Old->Rename(nullptr, GetTransientPackage(), REN_DontCreateRedirectors);
	}

	UPackage* Package = CreatePackage(*FullPackagePath);
	if (!Package)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create package: %s"), *FullPackagePath);
		return nullptr;
	}

	UMaterial* Material = NewObject<UMaterial>(Package, *MaterialName, RF_Public | RF_Standalone | RF_Transactional);
	if (!Material)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create material: %s"), *MaterialName);
		return nullptr;
	}

	Material->SetFlags(RF_Public | RF_Standalone);

	// Без этого уведомления Content Browser не покажет новый ассет.
	FAssetRegistryModule::AssetCreated(Material);

	return Material;
#endif
}

bool URealisticSunMaterialGenerator::SaveMaterialAsset(UMaterial* Material)
{
	if (!Material)
		return false;

#if WITH_EDITOR
	Material->PreEditChange(nullptr);
	Material->PostEditChange();

	// Раньше здесь был только MarkPackageDirty — ассет оставался в памяти,
	// на диск ничего не писалось, поэтому Content/Materials/Sun/ не появлялся,
	// и в Shipping-сборке нечего было варить (чёрное солнце). Сохраняем явно.
	UPackage* Package = Material->GetOutermost();
	FString PackageFileName = FPackageName::LongPackageNameToFilename(
		Package->GetName(), FPackageName::GetAssetPackageExtension());

	// SavePackage не создаёт родительские папки сам — при первой генерации
	// Content/Materials/Sun/ ещё может не существовать.
	IFileManager::Get().MakeDirectory(*FPaths::GetPath(PackageFileName), true);

	FSavePackageArgs SaveArgs;
	SaveArgs.TopLevelFlags = RF_Public | RF_Standalone;
	SaveArgs.SaveFlags = SAVE_NoError;

	if (UPackage::SavePackage(Package, Material, *PackageFileName, SaveArgs))
	{
		UE_LOG(LogTemp, Log, TEXT("Saved sun material: %s"), *PackageFileName);
		return true;
	}

	UE_LOG(LogTemp, Warning, TEXT("Failed to save sun material: %s"), *PackageFileName);
	Material->MarkPackageDirty();
	return false;
#else
	// В готовой сборке сохранять некуда: ассет должен прийти из cook.
	Material->MarkPackageDirty();
	return true;
#endif
}

// ============================================
// Expression Helpers
// ============================================

UMaterialExpressionScalarParameter* URealisticSunMaterialGenerator::AddScalarParameter(
	UMaterial* Material,
	const FString& ParamName,
	float DefaultValue,
	FVector2D NodePosition,
	const FString& Group)
{
	if (!Material) return nullptr;

	UMaterialExpressionScalarParameter* Param = NewObject<UMaterialExpressionScalarParameter>(Material);
	Param->ParameterName = FName(*ParamName);
	Param->DefaultValue = DefaultValue;
	Param->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Param->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);
	if (!Group.IsEmpty())
	{
		Param->Group = FName(*Group);
	}

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Param);
#endif

	return Param;
}

UMaterialExpressionVectorParameter* URealisticSunMaterialGenerator::AddVectorParameter(
	UMaterial* Material,
	const FString& ParamName,
	FLinearColor DefaultValue,
	FVector2D NodePosition,
	const FString& Group)
{
	if (!Material) return nullptr;

	UMaterialExpressionVectorParameter* Param = NewObject<UMaterialExpressionVectorParameter>(Material);
	Param->ParameterName = FName(*ParamName);
	Param->DefaultValue = DefaultValue;
	Param->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Param->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);
	if (!Group.IsEmpty())
	{
		Param->Group = FName(*Group);
	}

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Param);
#endif

	return Param;
}

UMaterialExpressionTextureObjectParameter* URealisticSunMaterialGenerator::AddTextureParameter(
	UMaterial* Material,
	const FString& ParamName,
	UTexture* DefaultTexture,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionTextureObjectParameter* Param = NewObject<UMaterialExpressionTextureObjectParameter>(Material);
	Param->ParameterName = FName(*ParamName);
	// DefaultValue removed in UE5.6 - texture set via parameter
	Param->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Param->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Param);
#endif

	return Param;
}

UMaterialExpressionCustom* URealisticSunMaterialGenerator::AddCustomNode(
	UMaterial* Material,
	const FString& NodeName,
	const FString& HLSLCode,
	const TArray<FString>& InputNames,
	FVector2D NodePosition,
	int32 OutputType)
{
	if (!Material) return nullptr;

	UMaterialExpressionCustom* CustomNode = NewObject<UMaterialExpressionCustom>(Material);
	CustomNode->Description = NodeName;
	CustomNode->Code = HLSLCode;
	CustomNode->OutputType = static_cast<ECustomMaterialOutputType>(OutputType);

	for (int32 i = 0; i < InputNames.Num(); i++)
	{
		FCustomInput NewInput;
		NewInput.InputName = FName(*InputNames[i]);
		CustomNode->Inputs.Add(NewInput);
	}

	CustomNode->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	CustomNode->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(CustomNode);
	CustomNode->RebuildOutputs();
#endif

	return CustomNode;
}

UMaterialExpressionWorldPosition* URealisticSunMaterialGenerator::AddWorldPosition(
	UMaterial* Material,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionWorldPosition* Node = NewObject<UMaterialExpressionWorldPosition>(Material);
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionVertexNormalWS* URealisticSunMaterialGenerator::AddVertexNormal(
	UMaterial* Material,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionVertexNormalWS* Node = NewObject<UMaterialExpressionVertexNormalWS>(Material);
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionPixelNormalWS* URealisticSunMaterialGenerator::AddPixelNormal(
	UMaterial* Material,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionPixelNormalWS* Node = NewObject<UMaterialExpressionPixelNormalWS>(Material);
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionTime* URealisticSunMaterialGenerator::AddTime(
	UMaterial* Material,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionTime* Node = NewObject<UMaterialExpressionTime>(Material);
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionConstant* URealisticSunMaterialGenerator::AddConstant(
	UMaterial* Material,
	float Value,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionConstant* Node = NewObject<UMaterialExpressionConstant>(Material);
	Node->R = Value;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionConstant2Vector* URealisticSunMaterialGenerator::AddConstant2(
	UMaterial* Material,
	float R, float G,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionConstant2Vector* Node = NewObject<UMaterialExpressionConstant2Vector>(Material);
	Node->R = R;
	Node->G = G;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionConstant3Vector* URealisticSunMaterialGenerator::AddConstant3(
	UMaterial* Material,
	float R, float G, float B,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionConstant3Vector* Node = NewObject<UMaterialExpressionConstant3Vector>(Material);
	Node->Constant = FLinearColor(R, G, B, 1.0f);
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionMultiply* URealisticSunMaterialGenerator::AddMultiply(
	UMaterial* Material,
	UMaterialExpression* A,
	UMaterialExpression* B,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionMultiply* Node = NewObject<UMaterialExpressionMultiply>(Material);
	Node->A.Expression = A;
	Node->B.Expression = B;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionAdd* URealisticSunMaterialGenerator::AddAdd(
	UMaterial* Material,
	UMaterialExpression* A,
	UMaterialExpression* B,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionAdd* Node = NewObject<UMaterialExpressionAdd>(Material);
	Node->A.Expression = A;
	Node->B.Expression = B;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionLinearInterpolate* URealisticSunMaterialGenerator::AddLerp(
	UMaterial* Material,
	UMaterialExpression* A,
	UMaterialExpression* B,
	UMaterialExpression* Alpha,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionLinearInterpolate* Node = NewObject<UMaterialExpressionLinearInterpolate>(Material);
	Node->A.Expression = A;
	Node->B.Expression = B;
	Node->Alpha.Expression = Alpha;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionClamp* URealisticSunMaterialGenerator::AddClamp(
	UMaterial* Material,
	UMaterialExpression* Input,
	float Min,
	float Max,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionClamp* Node = NewObject<UMaterialExpressionClamp>(Material);
	Node->Input.Expression = Input;
	Node->MinDefault = Min;
	Node->MaxDefault = Max;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionComponentMask* URealisticSunMaterialGenerator::AddComponentMask(
	UMaterial* Material,
	UMaterialExpression* Input,
	bool R, bool G, bool B, bool A,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionComponentMask* Node = NewObject<UMaterialExpressionComponentMask>(Material);
	Node->Input.Expression = Input;
	Node->R = R;
	Node->G = G;
	Node->B = B;
	Node->A = A;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionPower* URealisticSunMaterialGenerator::AddPower(
	UMaterial* Material,
	UMaterialExpression* Base,
	UMaterialExpression* Exponent,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionPower* Node = NewObject<UMaterialExpressionPower>(Material);
	Node->Base.Expression = Base;
	Node->Exponent.Expression = Exponent;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

// ============================================
// Material Graph Builders
// ============================================

void URealisticSunMaterialGenerator::BuildSurfaceMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
    if (!Material) return;

    Material->BlendMode = BLEND_Opaque;
    Material->SetShadingModel(MSM_Unlit);
    Material->TwoSided = false;

    int32 NodeY = 0;
    int32 NodeSpacing = 150;

    UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-1200, NodeY));
    UMaterialExpressionScalarParameter* TempParam = AddScalarParameter(Material, TEXT("SurfaceTemperature"), 5778.0f, FVector2D(-1200, NodeY + NodeSpacing), TEXT("Sun Physics"));
    UMaterialExpressionScalarParameter* GranScaleParam = AddScalarParameter(Material, TEXT("GranulationScale"), 1.0f, FVector2D(-1200, NodeY + NodeSpacing * 2), TEXT("Surface Features"));
    UMaterialExpressionScalarParameter* GranContrastParam = AddScalarParameter(Material, TEXT("GranulationContrast"), 0.3f, FVector2D(-1200, NodeY + NodeSpacing * 3), TEXT("Surface Features"));

    UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-1000, NodeY));
    UMaterialExpressionVertexNormalWS* VertexNormal = AddVertexNormal(Material, FVector2D(-1000, NodeY + NodeSpacing));

    // Inline HLSL - без функций, return float4
    FString SurfaceHLSL = TEXT(R"(
// Main calculation inline - без функций!
float3 normPos = normalize(WorldPosition);
float3 noiseCoord = normPos * 100.0;

// Simple procedural noise inline
float3 p = noiseCoord * GranScale * 30.0 + float3(Time * 0.1, 0, 0);
float3 i = floor(p);
float3 f = frac(p);
f = f * f * f * (f * (f * 6.0 - 15.0) + 10.0);
float3 h1 = -1.0 + 2.0 * frac(sin(float3(dot(i + float3(0,0,0), float3(127.1, 311.7, 74.7)), dot(i + float3(0,0,0), float3(269.5, 183.3, 246.1)), dot(i + float3(0,0,0), float3(113.5, 271.9, 124.6)))) * 43758.5453123);
float3 h2 = -1.0 + 2.0 * frac(sin(float3(dot(i + float3(1,0,0), float3(127.1, 311.7, 74.7)), dot(i + float3(1,0,0), float3(269.5, 183.3, 246.1)), dot(i + float3(1,0,0), float3(113.5, 271.9, 124.6)))) * 43758.5453123);
float gran = lerp(dot(h1, f - float3(0,0,0)), dot(h2, f - float3(1,0,0)), f.x);
gran = gran * 0.5 + 0.5;
gran = lerp(1.0 - GranContrast * 0.5, 1.0 + GranContrast * 0.5, gran);

// Base color from temperature (Planck approximation)
float temp = Temperature / 100.0;
float3 baseColor;
if (temp <= 66.0) { baseColor.r = 1.0; }
else { baseColor.r = saturate(pow(temp - 60.0, -0.1332047592) * 329.698727446 / 255.0); }
if (temp <= 66.0) { baseColor.g = saturate((log(temp) * 99.47095288 - 161.1195681661) / 255.0); }
else { baseColor.g = saturate(pow(temp - 60.0, -0.0755148492) * 288.1221695283 / 255.0); }
if (temp >= 66.0) { baseColor.b = 1.0; }
else if (temp <= 19.0) { baseColor.b = 0.0; }
else { baseColor.b = saturate((log(temp - 10.0) * 138.5177312231 - 305.0447927307) / 255.0); }

baseColor *= gran;

// Limb darkening
float3 viewDir = normalize(-WorldPosition);
float limbDarkening = pow(max(0.0, dot(WorldNormal, viewDir)), 0.4);
baseColor *= limbDarkening;

return float4(baseColor, 1.0);
)");

    UMaterialExpressionCustom* SurfaceNode = AddCustomNode(
        Material, TEXT("SunSurface"), SurfaceHLSL,
        { TEXT("WorldPosition"), TEXT("WorldNormal"), TEXT("Time"), TEXT("Temperature"), TEXT("GranScale"), TEXT("GranContrast") },
        FVector2D(-400, NodeY + NodeSpacing * 2),
        3 // CMOT_Float3 работает, но return должен быть float4
    );

    if (SurfaceNode)
    {
        SurfaceNode->Inputs[0].Input.Expression = WorldPos;
        SurfaceNode->Inputs[1].Input.Expression = VertexNormal;
        SurfaceNode->Inputs[2].Input.Expression = TimeParam;
        SurfaceNode->Inputs[3].Input.Expression = TempParam;
        SurfaceNode->Inputs[4].Input.Expression = GranScaleParam;
        SurfaceNode->Inputs[5].Input.Expression = GranContrastParam;
    }

#if WITH_EDITOR
    Material->GetEditorOnlyData()->EmissiveColor.Expression = SurfaceNode;
    Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildCoronaMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
    if (!Material) return;

    Material->BlendMode = BLEND_Translucent;
    Material->SetShadingModel(MSM_Unlit);
    Material->TwoSided = true;

    int32 NodeY = 0;
    int32 NodeSpacing = 150;

    UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-1200, NodeY));
    UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("CoronaIntensity"), 1.0f, FVector2D(-1200, NodeY + NodeSpacing), TEXT("Corona"));
    UMaterialExpressionScalarParameter* ExtentParam = AddScalarParameter(Material, TEXT("CoronaExtent"), 2.5f, FVector2D(-1200, NodeY + NodeSpacing * 2), TEXT("Corona"));
    UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-1200, NodeY + NodeSpacing * 3), TEXT("Sun Physics"));
    UMaterialExpressionVectorParameter* SunCenterParam = AddVectorParameter(Material, TEXT("SunCenter"), FLinearColor::Black, FVector2D(-1200, NodeY + NodeSpacing * 4), TEXT("Sun Physics"));
    UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-1000, NodeY));

    FString CoronaHLSL = TEXT(R"(
float3 localPos = WorldPosition - SunCenter;
float distance = length(localPos) / SunRadius;

if (distance < 1.0 || distance > Extent)
    return float4(0, 0, 0, 0);

// Simple corona falloff
float falloff = 1.0 / pow(distance, 2.0);
falloff *= smoothstep(Extent, Extent * 0.5, distance);

// Base corona color
float3 corona = float3(1.0, 0.98, 0.95) * falloff * Intensity;

return float4(corona, 1.0);
)");

    UMaterialExpressionCustom* CoronaNode = AddCustomNode(
        Material, TEXT("SunCorona"), CoronaHLSL,
        { TEXT("WorldPosition"), TEXT("SunCenter"), TEXT("SunRadius"), TEXT("Time"), TEXT("Intensity"), TEXT("Extent") },
        FVector2D(-400, NodeY + NodeSpacing),
        3
    );

    if (CoronaNode)
    {
        CoronaNode->Inputs[0].Input.Expression = WorldPos;
        CoronaNode->Inputs[1].Input.Expression = SunCenterParam;
        CoronaNode->Inputs[2].Input.Expression = SunRadiusParam;
        CoronaNode->Inputs[3].Input.Expression = TimeParam;
        CoronaNode->Inputs[4].Input.Expression = IntensityParam;
        CoronaNode->Inputs[5].Input.Expression = ExtentParam;
    }

#if WITH_EDITOR
    Material->GetEditorOnlyData()->EmissiveColor.Expression = CoronaNode;
    Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildChromosphereMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
    if (!Material) return;

    Material->BlendMode = BLEND_Translucent;
    Material->SetShadingModel(MSM_Unlit);
    Material->TwoSided = true;

    int32 NodeY = 0;
    int32 NodeSpacing = 150;

    UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-1200, NodeY));
    UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("ChromosphereIntensity"), 0.5f, FVector2D(-1200, NodeY + NodeSpacing), TEXT("Chromosphere"));
    UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-1200, NodeY + NodeSpacing * 2), TEXT("Sun Physics"));
    UMaterialExpressionVectorParameter* SunCenterParam = AddVectorParameter(Material, TEXT("SunCenter"), FLinearColor::Black, FVector2D(-1200, NodeY + NodeSpacing * 3), TEXT("Sun Physics"));
    UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-1000, NodeY));
    UMaterialExpressionVertexNormalWS* VertexNormal = AddVertexNormal(Material, FVector2D(-1000, NodeY + NodeSpacing));

    FString ChromosphereHLSL = TEXT(R"(
float3 localPos = WorldPosition - SunCenter;
float distance = length(localPos) / SunRadius;

// Chromosphere is a thin layer just above surface
if (distance < 1.0 || distance > 1.05)
    return float4(0, 0, 0, 0);

float3 radial = normalize(localPos);

// H-alpha red color
float3 chromosphereColor = float3(1.0, 0.15, 0.1);

// Limb brightening for chromosphere
float limbFactor = 1.0 - max(0.0, dot(radial, normalize(-WorldPosition)));
limbFactor = pow(limbFactor, 0.3);

return float4(chromosphereColor * Intensity * limbFactor * 2.0, 1.0);
)");

    UMaterialExpressionCustom* ChromosphereNode = AddCustomNode(
        Material, TEXT("SunChromosphere"), ChromosphereHLSL,
        { TEXT("WorldPosition"), TEXT("SunCenter"), TEXT("SunRadius"), TEXT("Time"), TEXT("Intensity") },
        FVector2D(-400, NodeY + NodeSpacing * 2),
        3
    );

    if (ChromosphereNode)
    {
        ChromosphereNode->Inputs[0].Input.Expression = WorldPos;
        ChromosphereNode->Inputs[1].Input.Expression = SunCenterParam;
        ChromosphereNode->Inputs[2].Input.Expression = SunRadiusParam;
        ChromosphereNode->Inputs[3].Input.Expression = TimeParam;
        ChromosphereNode->Inputs[4].Input.Expression = IntensityParam;
    }

#if WITH_EDITOR
    Material->GetEditorOnlyData()->EmissiveColor.Expression = ChromosphereNode;
    Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildProminenceMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
    if (!Material) return;

    Material->BlendMode = BLEND_Translucent;
    Material->SetShadingModel(MSM_Unlit);
    Material->TwoSided = true;

    int32 NodeY = 0;
    int32 NodeSpacing = 150;

    UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-1200, NodeY));
    UMaterialExpressionScalarParameter* SunRadiusParam = AddScalarParameter(Material, TEXT("SunRadius"), 1000.0f, FVector2D(-1200, NodeY + NodeSpacing), TEXT("Sun Physics"));
    UMaterialExpressionVectorParameter* SunCenterParam = AddVectorParameter(Material, TEXT("SunCenter"), FLinearColor::Black, FVector2D(-1200, NodeY + NodeSpacing * 2), TEXT("Sun Physics"));
    UMaterialExpressionWorldPosition* WorldPos = AddWorldPosition(Material, FVector2D(-1000, NodeY));

    FString ProminenceHLSL = TEXT(R"(
float3 localPos = WorldPosition - SunCenter;
float distance = length(localPos) / SunRadius;

// Prominences extend above surface
if (distance < 1.0 || distance > 1.5)
    return float4(0, 0, 0, 0);

// Simple prominence glow (red H-alpha)
float falloff = 1.0 - (distance - 1.0) / 0.5;
falloff = max(0.0, falloff);

float3 prominenceColor = float3(1.0, 0.15, 0.1) * falloff * 0.5;

return float4(prominenceColor, 1.0);
)");

    UMaterialExpressionCustom* ProminenceNode = AddCustomNode(
        Material, TEXT("SunProminence"), ProminenceHLSL,
        { TEXT("WorldPosition"), TEXT("SunCenter"), TEXT("SunRadius"), TEXT("Time") },
        FVector2D(-400, NodeY + NodeSpacing),
        3
    );

    if (ProminenceNode)
    {
        ProminenceNode->Inputs[0].Input.Expression = WorldPos;
        ProminenceNode->Inputs[1].Input.Expression = SunCenterParam;
        ProminenceNode->Inputs[2].Input.Expression = SunRadiusParam;
        ProminenceNode->Inputs[3].Input.Expression = TimeParam;
    }

#if WITH_EDITOR
    Material->GetEditorOnlyData()->EmissiveColor.Expression = ProminenceNode;
    Material->PostEditChange();
#endif
}

void URealisticSunMaterialGenerator::BuildOpticalEffectsMaterialGraph(UMaterial* Material, bool bVulkanTarget)
{
    if (!Material) return;

    Material->BlendMode = BLEND_Translucent;
    Material->SetShadingModel(MSM_Unlit);
    Material->TwoSided = true;

    int32 NodeY = 0;
    int32 NodeSpacing = 150;

    UMaterialExpressionTime* TimeParam = AddTime(Material, FVector2D(-1200, NodeY));
    UMaterialExpressionScalarParameter* IntensityParam = AddScalarParameter(Material, TEXT("GodRayIntensity"), 1.0f, FVector2D(-1200, NodeY + NodeSpacing), TEXT("God Rays"));

    FString OpticalHLSL = TEXT(R"(
// Simple placeholder
return float4(0, 0, 0, 0);
)");

    UMaterialExpressionCustom* OpticalNode = AddCustomNode(
        Material, TEXT("SolarOpticalEffects"), OpticalHLSL,
        { TEXT("Time"), TEXT("Intensity") },
        FVector2D(-400, NodeY + NodeSpacing),
        3
    );

    if (OpticalNode)
    {
        OpticalNode->Inputs[0].Input.Expression = TimeParam;
        OpticalNode->Inputs[1].Input.Expression = IntensityParam;
    }

#if WITH_EDITOR
    Material->GetEditorOnlyData()->EmissiveColor.Expression = OpticalNode;
    Material->PostEditChange();
#endif
}

// ============================================
// Public Interface - Generate Materials
// ============================================

void URealisticSunMaterialGenerator::GenerateAllMaterials(const FSunMaterialConfig& Config)
{
	FString OutputPath = Config.OutputPath;

	UMaterialInterface* SurfaceMat = GenerateSurfaceMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* CoronaMat = GenerateCoronaMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* ChromosphereMat = GenerateChromosphereMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* ProminenceMat = GenerateProminenceMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* OpticalEffectsMat = GenerateOpticalEffectsMaterial(OutputPath, Config.bVulkanOptimizations);

	UE_LOG(LogTemp, Log, TEXT("Generated all sun materials at: %s"), *OutputPath);
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateSurfaceMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunSurface");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	// Редактор: собираем граф из актуального HLSL и сохраняем ассет на диск.
	// В готовой сборке материал уже сварен при паковке — строить заново нельзя.
	if (Material)
	{
		BuildSurfaceMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated surface material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateCoronaMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunCorona");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildCoronaMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated corona material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateChromosphereMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunChromosphere");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildChromosphereMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated chromosphere material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateProminenceMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunProminence");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildProminenceMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated prominence material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateOpticalEffectsMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("PP_SolarOpticalEffects");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildOpticalEffectsMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated optical effects material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

// ============================================
// Material Instance Factory Implementation
// ============================================

UMaterialInstanceDynamic* USunMaterialInstanceFactory::CreateSurfaceMaterialInstance(
	UObject* WorldContext,
	UMaterialInterface* ParentMaterial,
	float SurfaceTemperature,
	float GranulationScale,
	float GranulationContrast,
	float ActivityLevel,
	float FlareIntensity)
{
	if (!ParentMaterial) return nullptr;

	UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(ParentMaterial, WorldContext);
	if (!MID) return nullptr;

	MID->SetScalarParameterValue(FName("SurfaceTemperature"), SurfaceTemperature);
	MID->SetScalarParameterValue(FName("GranulationScale"), GranulationScale);
	MID->SetScalarParameterValue(FName("GranulationContrast"), GranulationContrast);
	MID->SetScalarParameterValue(FName("ActivityLevel"), ActivityLevel);
	MID->SetScalarParameterValue(FName("FlareIntensity"), FlareIntensity);

	return MID;
}

UMaterialInstanceDynamic* USunMaterialInstanceFactory::CreateCoronaMaterialInstance(
	UObject* WorldContext,
	UMaterialInterface* ParentMaterial,
	float CoronaIntensity,
	float CoronaExtent,
	float CoronaTemperature,
	float ActivityLevel)
{
	if (!ParentMaterial) return nullptr;

	UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(ParentMaterial, WorldContext);
	if (!MID) return nullptr;

	MID->SetScalarParameterValue(FName("CoronaIntensity"), CoronaIntensity);
	MID->SetScalarParameterValue(FName("CoronaExtent"), CoronaExtent);
	MID->SetScalarParameterValue(FName("CoronaTemperature"), CoronaTemperature);
	MID->SetScalarParameterValue(FName("ActivityLevel"), ActivityLevel);

	return MID;
}

UMaterialInstanceDynamic* USunMaterialInstanceFactory::CreateChromosphereMaterialInstance(
	UObject* WorldContext,
	UMaterialInterface* ParentMaterial,
	float Intensity,
	float Temperature)
{
	if (!ParentMaterial) return nullptr;

	UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(ParentMaterial, WorldContext);
	if (!MID) return nullptr;

	MID->SetScalarParameterValue(FName("ChromosphereIntensity"), Intensity);

	return MID;
}

UMaterialInstanceDynamic* USunMaterialInstanceFactory::CreateProminenceMaterialInstance(
	UObject* WorldContext,
	UMaterialInterface* ParentMaterial,
	float Temperature,
	float Intensity)
{
	if (!ParentMaterial) return nullptr;

	UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(ParentMaterial, WorldContext);
	if (!MID) return nullptr;

	MID->SetScalarParameterValue(FName("ProminenceIntensity"), Intensity);

	return MID;
}

void USunMaterialInstanceFactory::UpdateSunspotParameters(
	UMaterialInstanceDynamic* Material,
	const TArray<float>& Latitudes,
	const TArray<float>& Longitudes,
	const TArray<float>& Sizes,
	const TArray<float>& Twists)
{
	if (!Material) return;

	int32 Count = FMath::Min3(Latitudes.Num(), Longitudes.Num(), Sizes.Num());
	Material->SetScalarParameterValue(FName("SunspotCount"), Count);

	for (int32 i = 0; i < FMath::Min(Count, 8); i++)
	{
		FString ParamName = FString::Printf(TEXT("Sunspot%d"), i);
		FLinearColor SpotData(Latitudes[i], Longitudes[i], Sizes[i], Twists.IsValidIndex(i) ? Twists[i] : 0.0f);
		Material->SetVectorParameterValue(FName(*ParamName), SpotData);
	}
}

void USunMaterialInstanceFactory::UpdateProminenceParameters(
	UMaterialInstanceDynamic* Material,
	const TArray<float>& Latitudes,
	const TArray<float>& Longitudes,
	const TArray<float>& Heights,
	const TArray<float>& Intensities)
{
	if (!Material) return;

	int32 Count = FMath::Min3(Latitudes.Num(), Longitudes.Num(), Heights.Num());
	Material->SetScalarParameterValue(FName("ProminenceCount"), Count);

	for (int32 i = 0; i < FMath::Min(Count, 4); i++)
	{
		FString ParamName = FString::Printf(TEXT("Prominence%d"), i);
		FLinearColor PromData(Latitudes[i], Longitudes[i], Heights[i], Intensities.IsValidIndex(i) ? Intensities[i] : 1.0f);
		Material->SetVectorParameterValue(FName(*ParamName), PromData);
	}
}

#undef LOCTEXT_NAMESPACE
