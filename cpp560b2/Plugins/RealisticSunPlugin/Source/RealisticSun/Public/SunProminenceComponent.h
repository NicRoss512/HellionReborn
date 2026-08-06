// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ProceduralMeshComponent.h"
#include "SunProminenceComponent.generated.h"

// Forward declarations
struct FRealisticProminenceData;

/**
 * Procedural geometry component for solar prominences
 * Generates arch-like plasma structures following magnetic field lines
 */
UCLASS(BlueprintType, ClassGroup = "Sun", meta = (BlueprintSpawnableComponent))
class REALISTICSUN_API USunProminenceComponent : public UProceduralMeshComponent
{
        GENERATED_BODY()

public:
        USunProminenceComponent(const FObjectInitializer& ObjectInitializer);

        /**
         * Generate prominence geometry from data
         * @param Data Prominence parameters
         * @param SunRadius Radius of the sun in world units
         */
        UFUNCTION(BlueprintCallable, Category = "Prominence")
        void GenerateGeometry(const FRealisticProminenceData& Data, float SunRadius);

        /**
         * Update prominence animation
         * @param DeltaTime Frame delta time
         * @param Time Current game time
         */
        UFUNCTION(BlueprintCallable, Category = "Prominence")
        void UpdateAnimation(float DeltaTime, float Time);

        /** Clear all geometry */
        UFUNCTION(BlueprintCallable, Category = "Prominence")
        void ClearGeometry();

        // ============== Configuration ==============

        /** Resolution of arch segments */
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Configuration")
        int32 ArchSegments = 32;

        /** Resolution around cross-section */
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Configuration")
        int32 CrossSectionSegments = 16;

        /** Base plasma tube radius (fraction of sun radius) */
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Configuration")
        float PlasmaRadius = 0.02f;

        /** Plasma radius variation factor */
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Configuration")
        float RadiusVariation = 0.5f;

private:
        // Cached parameters for animation
        float CachedSunRadius = 1000.0f;
        float CachedHeightExtent = 0.3f;
        float CachedBaseLatitude = 0.0f;
        float CachedBaseLongitude = 0.0f;
        float CachedArcSpan = 45.0f;
        float CachedTemperature = 10000.0f;
        float CachedIntensity = 1.0f;

        // Geometry buffers
        TArray<FVector> Vertices;
        TArray<int32> Triangles;
        TArray<FVector> Normals;
        TArray<FVector2D> UVs;
        TArray<FColor> Colors;
        TArray<FProcMeshTangent> Tangents;

        // Internal helpers
        FVector CalculateArchPosition(float t, float SunRadius, float Phase);
        float CalculateRadius(float t, float BaseRadius, float Variation, float Phase);
        void GenerateCrossSection(float t, int32 SegmentIndex, float Phase);
};

/**
 * Component for managing multiple prominence instances
 */
UCLASS(BlueprintType, ClassGroup = "Sun")
class REALISTICSUN_API USunProminenceManager : public USceneComponent
{
        GENERATED_BODY()

public:
        USunProminenceManager();

        /** Spawn a new prominence */
        UFUNCTION(BlueprintCallable, Category = "Prominences")
        USunProminenceComponent* SpawnProminence(const FRealisticProminenceData& Data, float SunRadius);

        /** Remove a prominence */
        UFUNCTION(BlueprintCallable, Category = "Prominences")
        void RemoveProminence(USunProminenceComponent* Prominence);

        /** Update all prominences */
        UFUNCTION(BlueprintCallable, Category = "Prominences")
        void UpdateAllProminences(float DeltaTime);

        /** Get all active prominences */
        UFUNCTION(BlueprintPure, Category = "Prominences")
        const TArray<USunProminenceComponent*>& GetActiveProminences() const { return ActiveProminences; }

private:
        UPROPERTY()
        TArray<USunProminenceComponent*> ActiveProminences;

        UPROPERTY()
        TArray<USunProminenceComponent*> InactivePool;

        USunProminenceComponent* GetOrCreateComponent();
};
