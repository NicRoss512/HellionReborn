// Copyright Epic Games, Inc. All Rights Reserved.

#include "SunShaderConstants.h"

FString SunShaderUtils::GetVulkanPreamble()
{
	return FString(
		"// Vulkan-compatible shader preamble for UE5.6\n"
		"#define PI 3.14159265359\n"
		"#define TWO_PI 6.28318530718\n"
		"#define HALF_PI 1.57079632679\n"
		"#define GOLDEN_RATIO 1.61803398875\n"
		"#define EPSILON 0.00001\n"
		"#define DEG_TO_RAD 0.01745329251\n"
		"#define RAD_TO_DEG 57.2957795131\n"
		"\n"
	);
}

FString SunShaderUtils::GetNoiseFunctionsCode()
{
	return FString(
		"// Hash function for procedural noise\n"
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
		"float ValueNoise3D(float3 p)\n"
		"{\n"
		"    float3 i = floor(p);\n"
		"    float3 f = frac(p);\n"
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
	);
}

FString SunShaderUtils::GetBlackbodyCode()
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

bool SunShaderUtils::ValidateHLSLForVulkan(const FString& HLSLCode, FString& OutError)
{
	// Check for DirectX-specific intrinsics that might not work on Vulkan
	TArray<FString> UnsupportedFunctions = {
		TEXT("ddx_coarse"),
		TEXT("ddy_coarse"),
		TEXT("ddx_fine"),
		TEXT("ddy_fine"),
		TEXT("GetRenderTargetSamplePosition"),
		TEXT("GetRenderTargetSampleCount")
	};

	for (const FString& Func : UnsupportedFunctions)
	{
		if (HLSLCode.Contains(Func))
		{
			OutError = FString::Printf(TEXT("Unsupported function found: %s"), *Func);
			return false;
		}
	}

	// Check for proper include guards
	if (!HLSLCode.Contains(TEXT("PI")) && HLSLCode.Contains(TEXT("3.14159")))
	{
		OutError = TEXT("Consider defining PI constant instead of using literal");
		// This is just a warning, not an error
	}

	return true;
}

FLinearColor SunShaderUtils::TemperatureToRGB(float TemperatureKelvin)
{
	float temp = TemperatureKelvin / 100.0f;
	FLinearColor Color;

	// Red channel
	if (temp <= 66.0f)
	{
		Color.R = 1.0f;
	}
	else
	{
		Color.R = FMath::Pow(temp - 60.0f, -0.1332047592f) * 329.698727446f;
		Color.R = FMath::Clamp(Color.R / 255.0f, 0.0f, 1.0f);
	}

	// Green channel
	if (temp <= 66.0f)
	{
		Color.G = FMath::Loge(temp) * 99.47095288f - 161.1195681661f;
		Color.G = FMath::Clamp(Color.G / 255.0f, 0.0f, 1.0f);
	}
	else
	{
		Color.G = FMath::Pow(temp - 60.0f, -0.0755148492f) * 288.1221695283f;
		Color.G = FMath::Clamp(Color.G / 255.0f, 0.0f, 1.0f);
	}

	// Blue channel
	if (temp >= 66.0f)
	{
		Color.B = 1.0f;
	}
	else if (temp <= 19.0f)
	{
		Color.B = 0.0f;
	}
	else
	{
		Color.B = FMath::Loge(temp - 10.0f) * 138.5177312231f - 305.0447927307f;
		Color.B = FMath::Clamp(Color.B / 255.0f, 0.0f, 1.0f);
	}

	Color.A = 1.0f;
	return Color;
}

float SunShaderUtils::CalculatePeakWavelength(float TemperatureKelvin)
{
	// Wien's displacement law
	return SunPhysicsConstants::WIEN_CONSTANT / TemperatureKelvin;
}

float SunShaderUtils::CalculateDifferentialRotationRate(float Latitude)
{
	// Sun's differential rotation formula
	// ω = 14.713 - 2.396·sin²(θ) - 1.787·sin⁴(θ) degrees/day
	float SinLat = FMath::Sin(FMath::DegreesToRadians(Latitude));
	float SinLat2 = SinLat * SinLat;
	float SinLat4 = SinLat2 * SinLat2;

	return 14.713f - 2.396f * SinLat2 - 1.787f * SinLat4;
}
