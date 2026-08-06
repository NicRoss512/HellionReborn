// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraComponent.h"
#include "SunParticleEffects.generated.h"

// Forward declarations
struct FRealisticSolarFlareData;
struct FRealisticProminenceData;

/**
 * Niagara-based solar particle effects
 * Handles solar wind, flare particles, and prominence plasma
 */
UCLASS(BlueprintType, ClassGroup = "Sun")
class REALISTICSUN_API USunParticleEffects : public UNiagaraComponent
{
        GENERATED_BODY()

public:
        USunParticleEffects();

        // Initialize all solar particle systems
        UFUNCTION(BlueprintCallable, Category = "Sun Particles")
        void InitializeSolarEffects(float SunRadius, float ActivityLevel);

        // Update particle effects based on current state
        UFUNCTION(BlueprintCallable, Category = "Sun Particles")
        void UpdateParticleEffects(float DeltaTime, const FRealisticSolarFlareData& FlareData);

        // Trigger flare particle burst
        UFUNCTION(BlueprintCallable, Category = "Sun Particles")
        void TriggerFlareEffect(const FRealisticSolarFlareData& FlareData);

        // Update solar wind intensity
        UFUNCTION(BlueprintCallable, Category = "Sun Particles")
        void SetSolarWindIntensity(float Intensity);

        // Set prominence positions
        UFUNCTION(BlueprintCallable, Category = "Sun Particles")
        void UpdateProminencePositions(const TArray<FRealisticProminenceData>& Prominences, float SunRadius);

        // Niagara system assets
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Assets")
        class UNiagaraSystem* SolarWindSystem;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Assets")
        class UNiagaraSystem* FlareSystem;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Assets")
        class UNiagaraSystem* ProminenceSystem;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Assets")
        class UNiagaraSystem* CoronaParticleSystem;

private:
        float CurrentSunRadius;
        float CurrentActivityLevel;
};

/**
 * Data interface for solar particle simulations
 */
UCLASS(BlueprintType)
class REALISTICSUN_API USolarParticleDataInterface : public UObject
{
        GENERATED_BODY()

public:
        // Generate random solar wind velocity
        UFUNCTION(BlueprintPure, Category = "Solar Wind")
        static FVector GenerateSolarWindVelocity(float BaseSpeed, float Spread, int32 Seed);

        // Calculate particle lifetime based on distance from sun
        UFUNCTION(BlueprintPure, Category = "Solar Wind")
        static float CalculateParticleLifetime(float Distance, float Speed);

        // Generate flare particle initial velocity
        UFUNCTION(BlueprintPure, Category = "Flares")
        static FVector GenerateFlareVelocity(float IntensityClass, float Latitude, float Longitude, int32 Seed);

        // Calculate particle color based on temperature
        UFUNCTION(BlueprintPure, Category = "Particles")
        static FLinearColor TemperatureToParticleColor(float Temperature);

        // Generate prominence plasma flow direction
        UFUNCTION(BlueprintPure, Category = "Prominences")
        static FVector GenerateProminenceFlow(float BaseLatitude, float BaseLongitude, float Time, int32 Seed);
};
