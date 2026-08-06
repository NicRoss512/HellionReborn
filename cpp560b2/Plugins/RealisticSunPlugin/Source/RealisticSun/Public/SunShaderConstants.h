// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

/**
 * Physical constants for solar physics calculations
 * These values are used in both C++ and HLSL shader code
 */
namespace SunPhysicsConstants
{
	// Stefan-Boltzmann constant: W/(m^2·K^4)
	constexpr float STEFAN_BOLTZMANN = 5.670374419e-8f;
	
	// Planck constant: J·s
	constexpr float PLANCK_CONSTANT = 6.62607015e-34f;
	
	// Speed of light: m/s
	constexpr float SPEED_OF_LIGHT = 2.99792458e8f;
	
	// Wien's displacement constant: nm·K
	constexpr float WIEN_CONSTANT = 2897771.955f;
	
	// Boltzmann constant: J/K
	constexpr float BOLTZMANN_K = 1.380649e-23f;
	
	// Solar physics constants
	constexpr float SOLAR_MASS = 1.989e30f;           // kg
	constexpr float SOLAR_RADIUS = 6.9634e8f;         // m
	constexpr float SOLAR_LUMINOSITY = 3.828e26f;     // W
	constexpr float SOLAR_SURFACE_TEMP = 5778.0f;     // K
	constexpr float SOLAR_CORONA_TEMP = 2000000.0f;   // K (typical)
	
	// Solar rotation
	constexpr float SOLAR_EQUATOR_ROTATION = 609.12f; // hours
	constexpr float SOLAR_POLAR_ROTATION = 840.0f;    // hours
}

/**
 * Shader configuration constants
 */
namespace SunShaderConfig
{
	// Maximum number of sunspots supported in shader
	constexpr int32 MAX_SUNSPOTS = 8;
	
	// Maximum number of prominences supported
	constexpr int32 MAX_PROMINENCES = 4;
	
	// Granulation cell count approximation
	constexpr int32 GRANULATION_CELLS = 4000000;
	
	// Default corona extent in solar radii
	constexpr float DEFAULT_CORONA_EXTENT = 2.5f;
	
	// Default prominence height in solar radii
	constexpr float DEFAULT_PROMINENCE_HEIGHT = 0.5f;
	
	// Activity level thresholds
	constexpr float ACTIVITY_MINIMUM = 0.1f;
	constexpr float ACTIVITY_LOW = 0.3f;
	constexpr float ACTIVITY_MODERATE = 0.5f;
	constexpr float ACTIVITY_HIGH = 0.75f;
	constexpr float ACTIVITY_MAXIMUM = 1.0f;
}

/**
 * Material parameter names for dynamic instances
 */
namespace SunMaterialParams
{
	// Surface material parameters
	namespace Surface
	{
		constexpr const TCHAR* TIME = TEXT("Time");
		constexpr const TCHAR* SURFACE_TEMPERATURE = TEXT("SurfaceTemperature");
		constexpr const TCHAR* GRANULATION_SCALE = TEXT("GranulationScale");
		constexpr const TCHAR* GRANULATION_CONTRAST = TEXT("GranulationContrast");
		constexpr const TCHAR* ACTIVITY_LEVEL = TEXT("ActivityLevel");
		constexpr const TCHAR* SUNSPOT_COUNT = TEXT("SunspotCount");
		constexpr const TCHAR* FLARE_INTENSITY = TEXT("FlareIntensity");
		constexpr const TCHAR* FLARE_LATITUDE = TEXT("FlareLatitude");
		constexpr const TCHAR* FLARE_LONGITUDE = TEXT("FlareLongitude");
		
		// Sunspot array
		constexpr const TCHAR* SUNSPOT_0 = TEXT("Sunspot0");
		constexpr const TCHAR* SUNSPOT_1 = TEXT("Sunspot1");
		constexpr const TCHAR* SUNSPOT_2 = TEXT("Sunspot2");
		constexpr const TCHAR* SUNSPOT_3 = TEXT("Sunspot3");
		constexpr const TCHAR* SUNSPOT_4 = TEXT("Sunspot4");
		constexpr const TCHAR* SUNSPOT_5 = TEXT("Sunspot5");
		constexpr const TCHAR* SUNSPOT_6 = TEXT("Sunspot6");
		constexpr const TCHAR* SUNSPOT_7 = TEXT("Sunspot7");
	}
	
	// Corona material parameters
	namespace Corona
	{
		constexpr const TCHAR* CORONA_INTENSITY = TEXT("CoronaIntensity");
		constexpr const TCHAR* CORONA_EXTENT = TEXT("CoronaExtent");
		constexpr const TCHAR* CORONA_TEMPERATURE = TEXT("CoronaTemperature");
		constexpr const TCHAR* SUN_CENTER = TEXT("SunCenter");
		constexpr const TCHAR* SUN_RADIUS = TEXT("SunRadius");
	}
	
	// Chromosphere material parameters
	namespace Chromosphere
	{
		constexpr const TCHAR* CHROMOSPHERE_INTENSITY = TEXT("ChromosphereIntensity");
	}
	
	// Prominence material parameters
	namespace Prominence
	{
		constexpr const TCHAR* PROMINENCE_INTENSITY = TEXT("ProminenceIntensity");
		constexpr const TCHAR* PROMINENCE_COUNT = TEXT("ProminenceCount");
		constexpr const TCHAR* PROMINENCE_0 = TEXT("Prominence0");
		constexpr const TCHAR* PROMINENCE_1 = TEXT("Prominence1");
		constexpr const TCHAR* PROMINENCE_2 = TEXT("Prominence2");
		constexpr const TCHAR* PROMINENCE_3 = TEXT("Prominence3");
	}
	
	// Optical effects parameters
	namespace OpticalEffects
	{
		constexpr const TCHAR* SUN_SCREEN_POSITION = TEXT("SunScreenPosition");
		constexpr const TCHAR* GOD_RAY_INTENSITY = TEXT("GodRayIntensity");
		constexpr const TCHAR* GOD_RAY_DECAY = TEXT("GodRayDecay");
		constexpr const TCHAR* GOD_RAY_EXPOSURE = TEXT("GodRayExposure");
		constexpr const TCHAR* LENS_FLARE_INTENSITY = TEXT("LensFlareIntensity");
	}
}

/**
 * HLSL shader code generation utilities
 */
namespace SunShaderUtils
{
	/** Get the Vulkan preamble code for shaders */
	FString GetVulkanPreamble();
	
	/** Get noise functions HLSL code */
	FString GetNoiseFunctionsCode();
	
	/** Get blackbody color conversion code */
	FString GetBlackbodyCode();
	
	/** Validate HLSL code for Vulkan compatibility */
	bool ValidateHLSLForVulkan(const FString& HLSLCode, FString& OutError);
	
	/** Convert temperature to RGB using blackbody radiation */
	FLinearColor TemperatureToRGB(float TemperatureKelvin);
	
	/** Calculate Wien's displacement peak wavelength */
	float CalculatePeakWavelength(float TemperatureKelvin);
	
	/** Calculate differential rotation rate at given latitude */
	float CalculateDifferentialRotationRate(float Latitude);
}
