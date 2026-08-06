// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BillboardComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Curves/CurveFloat.h"
#include "RealisticSunActor.generated.h"

// Forward declarations
class USunSurfaceComponent;
class USunCoronaComponent;
class USunProminenceComponent;
class USunFlareComponent;
class UProceduralMeshComponent;
class UNiagaraComponent;

/**
 * Enumeration for sun activity levels affecting all visual phenomena
 */
UENUM(BlueprintType)
enum class ERealisticSunActivityLevel : uint8
{
        Minimum     UMETA(DisplayName = "Solar Minimum"),
        Low         UMETA(DisplayName = "Low Activity"),
        Moderate    UMETA(DisplayName = "Moderate Activity"),
        High        UMETA(DisplayName = "High Activity"),
        Maximum     UMETA(DisplayName = "Solar Maximum")
};

/**
 * Structure defining a sunspot with physically accurate parameters
 */
USTRUCT(BlueprintType)
struct FRealisticSunspotData
{
        GENERATED_BODY()

        // Latitude on sun surface (degrees, -90 to 90)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sunspot")
        float Latitude = 0.0f;

        // Longitude on sun surface (degrees, -180 to 180)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sunspot")
        float Longitude = 0.0f;

        // Size relative to sun radius (0.0 - 0.1)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sunspot")
        float RelativeSize = 0.02f;

        // Umbral intensity (darker center, 0.0 - 1.0)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sunspot")
        float UmbraIntensity = 0.2f;

        // Penumbra intensity ratio
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sunspot")
        float PenumbraRatio = 0.5f;

        // Rotation/magnetic twist angle
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sunspot")
        float TwistAngle = 0.0f;

        // Age in simulation hours
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sunspot")
        float Age = 0.0f;

        // Lifespan in simulation hours
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sunspot")
        float Lifespan = 100.0f;
};

/**
 * Structure defining a prominence event
 */
USTRUCT(BlueprintType)
struct FRealisticProminenceData
{
        GENERATED_BODY()

        // Base latitude on sun surface
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prominence")
        float BaseLatitude = 30.0f;

        // Base longitude
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prominence")
        float BaseLongitude = 45.0f;

        // Height extent in solar radii
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prominence")
        float HeightExtent = 0.3f;

        // Arc span in degrees
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prominence")
        float ArcSpan = 45.0f;

        // Plasma temperature (Kelvin, affects color)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prominence")
        float Temperature = 10000.0f;

        // Velocity for animation
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prominence")
        float Velocity = 50.0f;

        // Intensity multiplier
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prominence")
        float Intensity = 1.0f;
};

/**
 * Structure for solar flare parameters
 */
USTRUCT(BlueprintType)
struct FRealisticSolarFlareData
{
        GENERATED_BODY()

        // Flare class (A, B, C, M, X) as intensity multiplier
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flare")
        float IntensityClass = 1.0f;

        // Duration in simulation seconds
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flare")
        float Duration = 300.0f;

        // Position on surface (latitude)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flare")
        float Latitude = 0.0f;

        // Position on surface (longitude)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flare")
        float Longitude = 0.0f;

        // Peak time offset (0-1 normalized)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flare")
        float PeakTime = 0.3f;

        // Current progress (0-1)
        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Flare")
        float Progress = 0.0f;
};

/**
 * Dynamic delegate for solar events
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRealisticSolarFlareEvent, const FRealisticSolarFlareData&, FlareData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRealisticProminenceEvent, const FRealisticProminenceData&, ProminenceData);

/**
 * Main actor class for realistic sun rendering
 * Implements physically-based solar phenomena with full C++ implementation
 */
UCLASS(BlueprintType, ClassGroup = "Sun", meta = (BlueprintSpawnableComponent))
class REALISTICSUN_API ARealisticSunActor : public AActor
{
        GENERATED_BODY()

public:
        ARealisticSunActor(const FObjectInitializer& ObjectInitializer);

        virtual void BeginPlay() override;
        virtual void Tick(float DeltaTime) override;
        virtual void OnConstruction(const FTransform& Transform) override;
        virtual void PostLoad() override;

        // ============== Sun Physical Properties ==============

        // Radius of the sun in world units
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Physics", meta = (ClampMin = "100.0", UIMin = "100.0"))
        float SunRadius = 1000.0f;

        // Surface temperature in Kelvin (affects color temperature)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Physics", meta = (ClampMin = "4000.0", ClampMax = "8000.0"))
        float SurfaceTemperature = 5778.0f;

        // Corona temperature in Kelvin
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Physics", meta = (ClampMin = "1000000.0", ClampMax = "3000000.0"))
        float CoronaTemperature = 2000000.0f;

        // Solar activity level affecting all phenomena
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Physics")
        ERealisticSunActivityLevel ActivityLevel = ERealisticSunActivityLevel::Moderate;

        // Rotation period in simulation hours (Earth hours, real Sun: ~609 hours at equator)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Physics", meta = (ClampMin = "1.0"))
        float RotationPeriod = 609.12f;

        // ============== Surface Features ==============

        // Enable granulation simulation
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Features")
        bool bEnableGranulation = true;

        // Granulation cell size scale (0.5 - 2.0)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Features", meta = (ClampMin = "0.5", ClampMax = "2.0"))
        float GranulationScale = 1.0f;

        // Granulation contrast (affects visibility of convection cells)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Features", meta = (ClampMin = "0.0", ClampMax = "1.0"))
        float GranulationContrast = 0.3f;

        // Enable sunspots
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Features")
        bool bEnableSunspots = true;

        // Array of sunspots
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Features")
        TArray<FRealisticSunspotData> Sunspots;

        // Auto-generate sunspots based on activity level
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Features")
        bool bAutoGenerateSunspots = true;

        // Enable faculae (bright regions around sunspots)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface Features")
        bool bEnableFaculae = true;

        // ============== Atmospheric Layers ==============

        // Corona visibility (0 - 1)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Corona", meta = (ClampMin = "0.0", ClampMax = "1.0"))
        float CoronaIntensity = 1.0f;

        // Corona extent in solar radii
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Corona", meta = (ClampMin = "1.0", ClampMax = "5.0"))
        float CoronaExtent = 2.5f;

        // Enable chromosphere layer
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chromosphere")
        bool bEnableChromosphere = true;

        // Chromosphere intensity
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chromosphere", meta = (ClampMin = "0.0", ClampMax = "1.0"))
        float ChromosphereIntensity = 0.5f;

        // ============== Prominences ==============

        // Enable prominences
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prominences")
        bool bEnableProminences = true;

        // Array of active prominences
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prominences")
        TArray<FRealisticProminenceData> Prominences;

        // Maximum prominence height in solar radii
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prominences", meta = (ClampMin = "0.1", ClampMax = "2.0"))
        float MaxProminenceHeight = 0.5f;

        // Prominence spawn rate (per simulation hour)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prominences", meta = (ClampMin = "0.0"))
        float ProminenceSpawnRate = 2.0f;

        // ============== Solar Flares ==============

        // Enable solar flares
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flares")
        bool bEnableSolarFlares = true;

        // Current active flare
        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Flares")
        FRealisticSolarFlareData ActiveFlare;

        // Flare probability per hour based on activity level
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flares", meta = (ClampMin = "0.0"))
        float BaseFlareProbability = 0.1f;

        // ============== Optical Effects ==============

        // Enable god rays / volumetric light
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Optical Effects")
        bool bEnableGodRays = true;

        // God ray intensity
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Optical Effects", meta = (ClampMin = "0.0", ClampMax = "2.0"))
        float GodRayIntensity = 1.0f;

        // Enable lens flare
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Optical Effects")
        bool bEnableLensFlare = true;

        // Lens flare intensity
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Optical Effects", meta = (ClampMin = "0.0", ClampMax = "1.0"))
        float LensFlareIntensity = 0.5f;

        // Bloom intensity
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Optical Effects", meta = (ClampMin = "0.0", ClampMax = "5.0"))
        float BloomIntensity = 2.0f;

        // ============== Animation ==============

        // Global simulation speed multiplier
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation", meta = (ClampMin = "0.0"))
        float SimulationSpeed = 1.0f;

        // Enable differential rotation (equator rotates faster than poles)
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
        bool bEnableDifferentialRotation = true;

        // ============== Materials ==============

        // Surface material
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Materials")
        UMaterialInterface* SurfaceMaterial;

        // Corona material
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Materials")
        UMaterialInterface* CoronaMaterial;

        // Chromosphere material
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Materials")
        UMaterialInterface* ChromosphereMaterial;

        // Prominence material
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Materials")
        UMaterialInterface* ProminenceMaterial;

        // ============== Events ==============

        // Broadcast when a solar flare occurs
        UPROPERTY(BlueprintAssignable, Category = "Events")
        FOnRealisticSolarFlareEvent OnSolarFlareEvent;

        // Broadcast when a prominence spawns
        UPROPERTY(BlueprintAssignable, Category = "Events")
        FOnRealisticProminenceEvent OnProminenceEvent;

        // ============== Components ==============

protected:
        // Main surface mesh component
        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
        UStaticMeshComponent* SurfaceMesh;

        // Corona mesh component
        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
        UStaticMeshComponent* CoronaMesh;

        // Chromosphere mesh component
        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
        UStaticMeshComponent* ChromosphereMesh;

        // Prominence procedural mesh
        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
        UProceduralMeshComponent* ProminenceMesh;

        // Billboard for sun representation at distance
        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
        UBillboardComponent* SunBillboard;

public:
        // ============== Dynamic Material Instances ==============

        // Get the surface dynamic material instance
        UFUNCTION(BlueprintPure, Category = "Sun Materials")
        UMaterialInstanceDynamic* GetSurfaceMID() const { return SurfaceMID; }

        // Get the corona dynamic material instance
        UFUNCTION(BlueprintPure, Category = "Sun Materials")
        UMaterialInstanceDynamic* GetCoronaMID() const { return CoronaMID; }

        // ============== Utility Functions ==============

        // Convert temperature to RGB color
        UFUNCTION(BlueprintPure, Category = "Sun Physics")
        static FLinearColor TemperatureToColor(float Temperature);

        // Calculate blackbody radiance at given wavelength
        UFUNCTION(BlueprintPure, Category = "Sun Physics")
        static float BlackbodyRadiance(float Temperature, float WavelengthNm);

        // Generate procedural sunspots based on activity level
        UFUNCTION(BlueprintCallable, Category = "Sun Generation")
        void GenerateProceduralSunspots(int32 Count);

        // Spawn a new prominence
        UFUNCTION(BlueprintCallable, Category = "Sun Events")
        void SpawnProminence(const FRealisticProminenceData& Prominence);

        // Trigger a solar flare
        UFUNCTION(BlueprintCallable, Category = "Sun Events")
        void TriggerSolarFlare(const FRealisticSolarFlareData& Flare);

        // Get current rotation angle in degrees
        UFUNCTION(BlueprintPure, Category = "Sun State")
        float GetCurrentRotationAngle() const { return CurrentRotationAngle; }

        // Get simulation time in hours
        UFUNCTION(BlueprintPure, Category = "Sun State")
        float GetSimulationTime() const { return SimulationTimeHours; }

protected:
        // Dynamic material instances
        UPROPERTY()
        UMaterialInstanceDynamic* SurfaceMID;

        UPROPERTY()
        UMaterialInstanceDynamic* CoronaMID;

        UPROPERTY()
        UMaterialInstanceDynamic* ChromosphereMID;

        UPROPERTY()
        UMaterialInstanceDynamic* ProminenceMID;

        // State variables
        float CurrentRotationAngle = 0.0f;
        float SimulationTimeHours = 0.0f;
        float TimeSinceLastProminence = 0.0f;
        float TimeSinceLastFlareCheck = 0.0f;

        // Random stream for procedural generation
        FRandomStream RandomStream;

        // Initialize components
        void InitializeComponents();

        // Create dynamic material instances
        void CreateMaterialInstances();

        // Update all material parameters
        void UpdateMaterialParameters(float DeltaTime);

        // Update sunspot simulation
        void UpdateSunspots(float DeltaTime);

        // Update prominences
        void UpdateProminences(float DeltaTime);

        // Update flare effects
        void UpdateFlares(float DeltaTime);

        // Check and spawn random events
        void ProcessRandomEvents(float DeltaTime);

        // Calculate differential rotation rate at given latitude
        float GetDifferentialRotationRate(float Latitude) const;

        // Generate procedural prominence data
        FRealisticProminenceData GenerateRandomProminence();

        // Generate procedural flare data
        FRealisticSolarFlareData GenerateRandomFlare();
};
