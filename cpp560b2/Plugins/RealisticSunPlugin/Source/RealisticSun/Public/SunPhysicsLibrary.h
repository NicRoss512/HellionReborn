// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RealisticSunActor.h"
#include "SunPhysicsLibrary.generated.h"

/**
 * Solar physics calculations and utilities
 */
UCLASS(BlueprintType)
class REALISTICSUN_API USunPhysicsLibrary : public UBlueprintFunctionLibrary
{
        GENERATED_BODY()

public:
        // ============== Temperature Calculations ==============

        /** Convert temperature in Kelvin to RGB color using blackbody radiation */
        UFUNCTION(BlueprintPure, Category = "Sun Physics")
        static FLinearColor TemperatureToColorRGB(float TemperatureKelvin);

        /** Calculate Wien's displacement law - peak wavelength for given temperature */
        UFUNCTION(BlueprintPure, Category = "Sun Physics")
        static float WiensDisplacementLaw(float TemperatureKelvin);

        /** Calculate Stefan-Boltzmann radiance for given temperature */
        UFUNCTION(BlueprintPure, Category = "Sun Physics")
        static float StefanBoltzmannRadiance(float TemperatureKelvin);

        /** Calculate Planck's law spectral radiance */
        UFUNCTION(BlueprintPure, Category = "Sun Physics")
        static float PlanckSpectralRadiance(float TemperatureKelvin, float WavelengthNm);

        // ============== Solar Geometry ==============

        /** Convert spherical coordinates to Cartesian (sun-centered) */
        UFUNCTION(BlueprintPure, Category = "Sun Geometry")
        static FVector SphericalToCartesian(float Latitude, float Longitude, float Radius);

        /** Convert Cartesian position to spherical coordinates */
        UFUNCTION(BlueprintPure, Category = "Sun Geometry")
        static void CartesianToSpherical(FVector Position, float& OutLatitude, float& OutLongitude);

        /** Calculate angular distance between two points on sphere */
        UFUNCTION(BlueprintPure, Category = "Sun Geometry")
        static float AngularDistance(float Lat1, float Lon1, float Lat2, float Lon2);

        /** Calculate differential rotation rate at given latitude */
        UFUNCTION(BlueprintPure, Category = "Sun Geometry")
        static float DifferentialRotationRate(float Latitude, float RotationPeriodEquator = 609.12f);

        // ============== Solar Activity ==============

        /** Calculate expected sunspot count for given activity level */
        UFUNCTION(BlueprintPure, Category = "Sun Activity")
        static int32 ExpectedSunspotCount(ERealisticSunActivityLevel ActivityLevel);

        /** Calculate flare probability multiplier for activity level */
        UFUNCTION(BlueprintPure, Category = "Sun Activity")
        static float FlareProbabilityMultiplier(ERealisticSunActivityLevel ActivityLevel);

        /** Calculate prominence occurrence rate */
        UFUNCTION(BlueprintPure, Category = "Sun Activity")
        static float ProminenceOccurrenceRate(ERealisticSunActivityLevel ActivityLevel);

        // ============== Sunspot Physics ==============

        /** Calculate sunspot magnetic field strength */
        UFUNCTION(BlueprintPure, Category = "Sunspot Physics")
        static float SunspotMagneticField(float RelativeSize);

        /** Calculate sunspot lifetime based on size */
        UFUNCTION(BlueprintPure, Category = "Sunspot Physics")
        static float SunspotLifetime(float RelativeSize);

        /** Calculate sunspot area from relative size */
        UFUNCTION(BlueprintPure, Category = "Sunspot Physics")
        static float SunspotArea(float RelativeSize);

        // ============== Prominence Physics ==============

        /** Calculate prominence plasma temperature from height */
        UFUNCTION(BlueprintPure, Category = "Prominence Physics")
        static float ProminenceTemperature(float HeightExtent);

        /** Calculate prominence stability */
        UFUNCTION(BlueprintPure, Category = "Prominence Physics")
        static float ProminenceStability(float HeightExtent, float MagneticFieldStrength);

        // ============== Flare Physics ==============

        /** Calculate flare energy release */
        UFUNCTION(BlueprintPure, Category = "Flare Physics")
        static float FlareEnergyRelease(float IntensityClass);

        /** Calculate flare duration from intensity */
        UFUNCTION(BlueprintPure, Category = "Flare Physics")
        static float FlareDuration(float IntensityClass);

        // ============== Utility Functions ==============

        /** Generate random sunspot position within activity belt */
        UFUNCTION(BlueprintPure, Category = "Sun Generation")
        static void RandomSunspotPosition(int32 Seed, float& OutLatitude, float& OutLongitude);

        /** Interpolate between solar activity levels */
        UFUNCTION(BlueprintPure, Category = "Sun Activity")
        static float InterpolateActivityLevel(ERealisticSunActivityLevel Level);

        /** Calculate limb darkening coefficient */
        UFUNCTION(BlueprintPure, Category = "Sun Physics")
        static float LimbDarkeningCoefficient(float WavelengthNm);

private:
        static constexpr float STEFAN_BOLTZMANN = 5.670374419e-8f;
        static constexpr float PLANCK_CONSTANT = 6.62607015e-34f;
        static constexpr float SPEED_OF_LIGHT = 2.99792458e8f;
        static constexpr float WIEN_CONSTANT = 2897771.955f;
        static constexpr float BOLTZMANN_K = 1.380649e-23f;
        static constexpr float SOLAR_RADIUS = 6.9634e8f;
};

/**
 * Runtime-generated material instances for sun rendering
 */
UCLASS(BlueprintType)
class REALISTICSUN_API USunMaterialFactory : public UObject
{
        GENERATED_BODY()

public:
        UFUNCTION(BlueprintCallable, Category = "Sun Materials")
        static UMaterialInstanceDynamic* CreateSurfaceMaterial(
                UObject* WorldContext,
                float SurfaceTemperature,
                float GranulationScale,
                float GranulationContrast,
                float ActivityLevel,
                UTexture2D* NoiseTexture = nullptr
        );

        UFUNCTION(BlueprintCallable, Category = "Sun Materials")
        static UMaterialInstanceDynamic* CreateCoronaMaterial(
                UObject* WorldContext,
                float CoronaIntensity,
                float CoronaExtent,
                float CoronaTemperature,
                float ActivityLevel
        );

        UFUNCTION(BlueprintCallable, Category = "Sun Materials")
        static UMaterialInstanceDynamic* CreateChromosphereMaterial(
                UObject* WorldContext,
                float Intensity,
                float Temperature
        );

        UFUNCTION(BlueprintCallable, Category = "Sun Materials")
        static UMaterialInstanceDynamic* CreateProminenceMaterial(
                UObject* WorldContext,
                float Temperature,
                float Intensity
        );

        UFUNCTION(BlueprintCallable, Category = "Sun Materials")
        static void UpdateSunspotData(
                UMaterialInstanceDynamic* Material,
                const TArray<FRealisticSunspotData>& Sunspots
        );

        UFUNCTION(BlueprintCallable, Category = "Sun Materials")
        static void UpdateProminenceData(
                UMaterialInstanceDynamic* Material,
                const TArray<FRealisticProminenceData>& Prominences
        );
};
