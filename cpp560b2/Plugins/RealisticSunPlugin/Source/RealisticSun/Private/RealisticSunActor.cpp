// Copyright Epic Games, Inc. All Rights Reserved.

#include "RealisticSunActor.h"
#include "ProceduralMeshComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

// Physical constants
static constexpr float STEFAN_BOLTZMANN = 5.670374419e-8f;  // W/(m^2·K^4)
static constexpr float PLANCK_CONSTANT = 6.62607015e-34f;   // J·s
static constexpr float SPEED_OF_LIGHT = 2.99792458e8f;       // m/s
static constexpr float WIEN_CONSTANT = 2897771.955f;         // nm·K

// Solar physics constants
static constexpr float SOLAR_MASS = 1.989e30f;               // kg
static constexpr float SOLAR_RADIUS = 6.9634e8f;             // m
static constexpr float SOLAR_LUMINOSITY = 3.828e26f;         // W

ARealisticSunActor::ARealisticSunActor(const FObjectInitializer& ObjectInitializer)
        : Super(ObjectInitializer)
{
        // Enable ticking
        PrimaryActorTick.bCanEverTick = true;
        PrimaryActorTick.bStartWithTickEnabled = true;

        // Initialize random stream
        RandomStream.Initialize(FDateTime::Now().GetTicks());

        // Create root component
        USceneComponent* RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
        SetRootComponent(RootSceneComponent);

        // Create surface mesh (sphere)
        SurfaceMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SurfaceMesh"));
        SurfaceMesh->SetupAttachment(RootComponent);
        SurfaceMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        SurfaceMesh->SetCastShadow(false);
        SurfaceMesh->SetReceivesDecals(false);

        // Load default sphere mesh
        static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMeshAsset(TEXT("/Engine/BasicShapes/Sphere"));
        if (SphereMeshAsset.Succeeded())
        {
                SurfaceMesh->SetStaticMesh(SphereMeshAsset.Object);
        }

        // Create corona mesh (larger sphere with inverted normals or custom material)
        CoronaMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CoronaMesh"));
        CoronaMesh->SetupAttachment(RootComponent);
        CoronaMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        CoronaMesh->SetCastShadow(false);
        CoronaMesh->SetReceivesDecals(false);
        if (SphereMeshAsset.Succeeded())
        {
                CoronaMesh->SetStaticMesh(SphereMeshAsset.Object);
        }

        // Create chromosphere mesh
        ChromosphereMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ChromosphereMesh"));
        ChromosphereMesh->SetupAttachment(RootComponent);
        ChromosphereMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        ChromosphereMesh->SetCastShadow(false);
        if (SphereMeshAsset.Succeeded())
        {
                ChromosphereMesh->SetStaticMesh(SphereMeshAsset.Object);
        }

        // Create prominence procedural mesh
        ProminenceMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("ProminenceMesh"));
        ProminenceMesh->SetupAttachment(RootComponent);
        ProminenceMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        ProminenceMesh->SetCastShadow(false);

        // Create billboard for LOD
        SunBillboard = CreateDefaultSubobject<UBillboardComponent>(TEXT("SunBillboard"));
        SunBillboard->SetupAttachment(RootComponent);
        SunBillboard->SetHiddenInGame(true);

        // Set default scales
        SurfaceMesh->SetWorldScale3D(FVector(SunRadius / 50.0f));
}

void ARealisticSunActor::BeginPlay()
{
        Super::BeginPlay();

        InitializeComponents();
        CreateMaterialInstances();

        // Generate initial sunspots if auto-generate is enabled
        if (bAutoGenerateSunspots && Sunspots.Num() == 0)
        {
                int32 TargetCount = 0;
                switch (ActivityLevel)
                {
                case ERealisticSunActivityLevel::Minimum: TargetCount = FMath::RandRange(0, 5); break;
                case ERealisticSunActivityLevel::Low: TargetCount = FMath::RandRange(5, 15); break;
                case ERealisticSunActivityLevel::Moderate: TargetCount = FMath::RandRange(15, 40); break;
                case ERealisticSunActivityLevel::High: TargetCount = FMath::RandRange(40, 80); break;
                case ERealisticSunActivityLevel::Maximum: TargetCount = FMath::RandRange(80, 150); break;
                }
                GenerateProceduralSunspots(TargetCount);
        }
}

void ARealisticSunActor::Tick(float DeltaTime)
{
        Super::Tick(DeltaTime);

        float ScaledDeltaTime = DeltaTime * SimulationSpeed;

        // Update simulation time
        SimulationTimeHours += ScaledDeltaTime / 3600.0f;

        // Update rotation (with differential rotation if enabled)
        if (bEnableDifferentialRotation)
        {
                // Average rotation
                float AverageRotationRate = 360.0f / (RotationPeriod * 3600.0f); // degrees per second
                CurrentRotationAngle += AverageRotationRate * ScaledDeltaTime;
        }
        else
        {
                CurrentRotationAngle += (360.0f / (RotationPeriod * 3600.0f)) * ScaledDeltaTime;
        }

        // Normalize angle
        CurrentRotationAngle = FMath::Fmod(CurrentRotationAngle, 360.0f);

        // Update all systems
        UpdateMaterialParameters(ScaledDeltaTime);
        UpdateSunspots(ScaledDeltaTime);
        UpdateProminences(ScaledDeltaTime);
        UpdateFlares(ScaledDeltaTime);
        ProcessRandomEvents(ScaledDeltaTime);

        // Update actor rotation
        FRotator NewRotation = GetActorRotation();
        NewRotation.Yaw = CurrentRotationAngle;
        SetActorRotation(NewRotation);
}

void ARealisticSunActor::OnConstruction(const FTransform& Transform)
{
        Super::OnConstruction(Transform);

        // Update scales based on sun radius
        if (SurfaceMesh)
        {
                float Scale = SunRadius / 50.0f; // Sphere default radius is 50
                SurfaceMesh->SetWorldScale3D(FVector(Scale));
        }

        if (CoronaMesh)
        {
                float Scale = (SunRadius * CoronaExtent) / 50.0f;
                CoronaMesh->SetWorldScale3D(FVector(Scale));
        }

        if (ChromosphereMesh)
        {
                float Scale = (SunRadius * 1.02f) / 50.0f;
                ChromosphereMesh->SetWorldScale3D(FVector(Scale));
        }
}

void ARealisticSunActor::PostLoad()
{
        Super::PostLoad();
        InitializeComponents();
}

void ARealisticSunActor::InitializeComponents()
{
        // Component initialization logic
        if (SurfaceMesh)
        {
                SurfaceMesh->SetVisibility(bEnableGranulation || bEnableSunspots);
        }

        if (CoronaMesh)
        {
                CoronaMesh->SetVisibility(CoronaIntensity > 0.0f);
        }

        if (ChromosphereMesh)
        {
                ChromosphereMesh->SetVisibility(bEnableChromosphere);
        }

        if (ProminenceMesh)
        {
                ProminenceMesh->SetVisibility(bEnableProminences);
        }
}

void ARealisticSunActor::CreateMaterialInstances()
{
        // Create surface material instance
        if (SurfaceMaterial && SurfaceMesh)
        {
                SurfaceMID = UMaterialInstanceDynamic::Create(SurfaceMaterial, this);
                SurfaceMesh->SetMaterial(0, SurfaceMID);
        }

        // Create corona material instance
        if (CoronaMaterial && CoronaMesh)
        {
                CoronaMID = UMaterialInstanceDynamic::Create(CoronaMaterial, this);
                CoronaMesh->SetMaterial(0, CoronaMID);
        }

        // Create chromosphere material instance
        if (ChromosphereMaterial && ChromosphereMesh)
        {
                ChromosphereMID = UMaterialInstanceDynamic::Create(ChromosphereMaterial, this);
                ChromosphereMesh->SetMaterial(0, ChromosphereMID);
        }

        // Create prominence material instance
        if (ProminenceMaterial && ProminenceMesh)
        {
                ProminenceMID = UMaterialInstanceDynamic::Create(ProminenceMaterial, this);
                ProminenceMesh->SetMaterial(0, ProminenceMID);
        }
}

void ARealisticSunActor::UpdateMaterialParameters(float DeltaTime)
{
        // Surface material parameters
        if (SurfaceMID)
        {
                // Set time for animated noise
                SurfaceMID->SetScalarParameterValue(FName("Time"), SimulationTimeHours * 3600.0f);
                SurfaceMID->SetScalarParameterValue(FName("GranulationScale"), GranulationScale);
                SurfaceMID->SetScalarParameterValue(FName("GranulationContrast"), GranulationContrast);
                SurfaceMID->SetScalarParameterValue(FName("SurfaceTemperature"), SurfaceTemperature);

                // Sunspot parameters
                SurfaceMID->SetScalarParameterValue(FName("SunspotCount"), Sunspots.Num());

                // Activity level
                float ActivityScalar = 0.0f;
                switch (ActivityLevel)
                {
                case ERealisticSunActivityLevel::Minimum: ActivityScalar = 0.1f; break;
                case ERealisticSunActivityLevel::Low: ActivityScalar = 0.3f; break;
                case ERealisticSunActivityLevel::Moderate: ActivityScalar = 0.5f; break;
                case ERealisticSunActivityLevel::High: ActivityScalar = 0.75f; break;
                case ERealisticSunActivityLevel::Maximum: ActivityScalar = 1.0f; break;
                }
                SurfaceMID->SetScalarParameterValue(FName("ActivityLevel"), ActivityScalar);

                // Surface color based on temperature
                FLinearColor SurfaceColor = TemperatureToColor(SurfaceTemperature);
                SurfaceMID->SetVectorParameterValue(FName("SurfaceColor"), SurfaceColor);
        }

        // Corona material parameters
        if (CoronaMID)
        {
                CoronaMID->SetScalarParameterValue(FName("Time"), SimulationTimeHours * 3600.0f);
                CoronaMID->SetScalarParameterValue(FName("CoronaIntensity"), CoronaIntensity);
                CoronaMID->SetScalarParameterValue(FName("CoronaExtent"), CoronaExtent);
                CoronaMID->SetScalarParameterValue(FName("CoronaTemperature"), CoronaTemperature);

                FLinearColor CoronaColor = TemperatureToColor(CoronaTemperature);
                CoronaMID->SetVectorParameterValue(FName("CoronaColor"), CoronaColor);
        }

        // Chromosphere material parameters
        if (ChromosphereMID)
        {
                ChromosphereMID->SetScalarParameterValue(FName("Time"), SimulationTimeHours * 3600.0f);
                ChromosphereMID->SetScalarParameterValue(FName("ChromosphereIntensity"), ChromosphereIntensity);
                // Chromosphere appears reddish (H-alpha emission at 656.3nm)
                ChromosphereMID->SetVectorParameterValue(FName("ChromosphereColor"), FLinearColor(1.0f, 0.2f, 0.1f));
        }

        // Prominence material parameters
        if (ProminenceMID)
        {
                ProminenceMID->SetScalarParameterValue(FName("Time"), SimulationTimeHours * 3600.0f);
        }
}

void ARealisticSunActor::UpdateSunspots(float DeltaTime)
{
        // Process sunspot lifecycle
        for (int32 i = Sunspots.Num() - 1; i >= 0; --i)
        {
                FRealisticSunspotData& Spot = Sunspots[i];
                Spot.Age += DeltaTime / 3600.0f;

                // Remove old sunspots
                if (Spot.Age > Spot.Lifespan)
                {
                        Sunspots.RemoveAt(i);
                }
        }

        // Auto-generate new sunspots based on activity
        if (bAutoGenerateSunspots)
        {
                float SpawnChance = 0.0f;
                switch (ActivityLevel)
                {
                case ERealisticSunActivityLevel::Minimum: SpawnChance = 0.001f; break;
                case ERealisticSunActivityLevel::Low: SpawnChance = 0.005f; break;
                case ERealisticSunActivityLevel::Moderate: SpawnChance = 0.01f; break;
                case ERealisticSunActivityLevel::High: SpawnChance = 0.02f; break;
                case ERealisticSunActivityLevel::Maximum: SpawnChance = 0.03f; break;
                }

                if (RandomStream.FRand() < SpawnChance * DeltaTime / 3600.0f)
                {
                        FRealisticSunspotData NewSpot;
                        NewSpot.Latitude = RandomStream.FRandRange(-35.0f, 35.0f); // Sunspots appear in "activity belts"
                        NewSpot.Longitude = RandomStream.FRandRange(-180.0f, 180.0f);
                        NewSpot.RelativeSize = RandomStream.FRandRange(0.005f, 0.05f);
                        NewSpot.UmbraIntensity = RandomStream.FRandRange(0.15f, 0.3f);
                        NewSpot.PenumbraRatio = RandomStream.FRandRange(0.4f, 0.6f);
                        NewSpot.TwistAngle = RandomStream.FRandRange(-45.0f, 45.0f);
                        NewSpot.Lifespan = RandomStream.FRandRange(50.0f, 200.0f);
                        Sunspots.Add(NewSpot);
                }
        }
}

void ARealisticSunActor::UpdateProminences(float DeltaTime)
{
        // Update existing prominences
        for (int32 i = Prominences.Num() - 1; i >= 0; --i)
        {
                FRealisticProminenceData& Prom = Prominences[i];

                // Animate prominence height
                float TimeFactor = FMath::Sin(SimulationTimeHours * 0.1f);
                Prom.HeightExtent = FMath::Clamp(Prom.HeightExtent + Prom.Velocity * DeltaTime / 3600.0f * TimeFactor * 0.01f, 0.1f, MaxProminenceHeight);

                // Randomly decay prominences
                if (RandomStream.FRand() < 0.0001f * DeltaTime)
                {
                        Prom.Intensity *= 0.9f;
                        if (Prom.Intensity < 0.1f)
                        {
                                Prominences.RemoveAt(i);
                        }
                }
        }
}

void ARealisticSunActor::UpdateFlares(float DeltaTime)
{
        if (ActiveFlare.Progress > 0.0f && ActiveFlare.Progress < 1.0f)
        {
                ActiveFlare.Progress += DeltaTime / ActiveFlare.Duration;

                // Calculate flare intensity curve (fast rise, slow decay)
                float NormalizedTime = ActiveFlare.Progress;
                float FlareIntensity = 0.0f;

                if (NormalizedTime < ActiveFlare.PeakTime)
                {
                        // Rise phase - exponential increase
                        FlareIntensity = FMath::Pow(NormalizedTime / ActiveFlare.PeakTime, 2.0f);
                }
                else
                {
                        // Decay phase - exponential decay
                        float DecayTime = (NormalizedTime - ActiveFlare.PeakTime) / (1.0f - ActiveFlare.PeakTime);
                        FlareIntensity = FMath::Exp(-DecayTime * 3.0f);
                }

                // Update material flare parameters
                if (SurfaceMID)
                {
                        SurfaceMID->SetScalarParameterValue(FName("FlareIntensity"), FlareIntensity * ActiveFlare.IntensityClass);
                        SurfaceMID->SetScalarParameterValue(FName("FlareLatitude"), ActiveFlare.Latitude);
                        SurfaceMID->SetScalarParameterValue(FName("FlareLongitude"), ActiveFlare.Longitude);
                }

                if (ActiveFlare.Progress >= 1.0f)
                {
                        // Flare ended
                        ActiveFlare.Progress = 0.0f;
                        if (SurfaceMID)
                        {
                                SurfaceMID->SetScalarParameterValue(FName("FlareIntensity"), 0.0f);
                        }
                }
        }
}

void ARealisticSunActor::ProcessRandomEvents(float DeltaTime)
{
        TimeSinceLastProminence += DeltaTime;
        TimeSinceLastFlareCheck += DeltaTime;

        // Check for prominence spawn
        if (bEnableProminences && TimeSinceLastProminence > 3600.0f / FMath::Max(ProminenceSpawnRate, 0.01f))
        {
                float ActivityMultiplier = 0.0f;
                switch (ActivityLevel)
                {
                case ERealisticSunActivityLevel::Minimum: ActivityMultiplier = 0.2f; break;
                case ERealisticSunActivityLevel::Low: ActivityMultiplier = 0.5f; break;
                case ERealisticSunActivityLevel::Moderate: ActivityMultiplier = 1.0f; break;
                case ERealisticSunActivityLevel::High: ActivityMultiplier = 1.5f; break;
                case ERealisticSunActivityLevel::Maximum: ActivityMultiplier = 2.0f; break;
                }

                if (RandomStream.FRand() < 0.5f * ActivityMultiplier)
                {
                        FRealisticProminenceData NewProminence = GenerateRandomProminence();
                        SpawnProminence(NewProminence);
                }
                TimeSinceLastProminence = 0.0f;
        }

        // Check for flare spawn
        if (bEnableSolarFlares && TimeSinceLastFlareCheck > 3600.0f)
        {
                float FlareChance = BaseFlareProbability;
                switch (ActivityLevel)
                {
                case ERealisticSunActivityLevel::Minimum: FlareChance *= 0.1f; break;
                case ERealisticSunActivityLevel::Low: FlareChance *= 0.5f; break;
                case ERealisticSunActivityLevel::Moderate: FlareChance *= 1.0f; break;
                case ERealisticSunActivityLevel::High: FlareChance *= 2.0f; break;
                case ERealisticSunActivityLevel::Maximum: FlareChance *= 4.0f; break;
                }

                if (RandomStream.FRand() < FlareChance)
                {
                        FRealisticSolarFlareData NewFlare = GenerateRandomFlare();
                        TriggerSolarFlare(NewFlare);
                }
                TimeSinceLastFlareCheck = 0.0f;
        }
}

float ARealisticSunActor::GetDifferentialRotationRate(float Latitude) const
{
        // Sun's differential rotation formula
        // ω = 14.713 - 2.396·sin²(θ) - 1.787·sin⁴(θ) degrees/day
        // where θ is latitude

        float SinLat = FMath::Sin(FMath::DegreesToRadians(Latitude));
        float SinLat2 = SinLat * SinLat;
        float SinLat4 = SinLat2 * SinLat2;

        float AngularVelocity = 14.713f - 2.396f * SinLat2 - 1.787f * SinLat4; // degrees per day

        // Convert to simulation rotation rate
        return AngularVelocity * 360.0f / (RotationPeriod * 24.0f);
}

FLinearColor ARealisticSunActor::TemperatureToColor(float Temperature)
{
        // Blackbody color approximation using Planck's law
        // This is a simplified approximation for real-time rendering

        // Wien's displacement law gives peak wavelength
        float PeakWavelength = WIEN_CONSTANT / Temperature; // nm

        // Approximate RGB based on temperature ranges
        FLinearColor Color;

        if (Temperature < 1000.0f)
        {
                // Very cool - deep red to dark
                Color = FLinearColor(0.5f * (Temperature / 1000.0f), 0.0f, 0.0f);
        }
        else if (Temperature < 1500.0f)
        {
                // Red
                float t = (Temperature - 1000.0f) / 500.0f;
                Color = FLinearColor(0.5f + 0.5f * t, 0.1f * t, 0.0f);
        }
        else if (Temperature < 2000.0f)
        {
                // Orange
                float t = (Temperature - 1500.0f) / 500.0f;
                Color = FLinearColor(1.0f, 0.1f + 0.2f * t, 0.0f);
        }
        else if (Temperature < 3500.0f)
        {
                // Orange-yellow
                float t = (Temperature - 2000.0f) / 1500.0f;
                Color = FLinearColor(1.0f, 0.3f + 0.4f * t, 0.0f);
        }
        else if (Temperature < 5000.0f)
        {
                // Yellow
                float t = (Temperature - 3500.0f) / 1500.0f;
                Color = FLinearColor(1.0f, 0.7f + 0.2f * t, 0.1f + 0.3f * t);
        }
        else if (Temperature < 6500.0f)
        {
                // White-yellow (Sun's surface temperature range)
                float t = (Temperature - 5000.0f) / 1500.0f;
                Color = FLinearColor(1.0f, 0.9f + 0.1f * t, 0.4f + 0.4f * t);
        }
        else if (Temperature < 10000.0f)
        {
                // White to blue-white
                float t = (Temperature - 6500.0f) / 3500.0f;
                Color = FLinearColor(1.0f - 0.1f * t, 1.0f - 0.05f * t, 0.8f + 0.2f * t);
        }
        else
        {
                // Hot blue-white (corona temperatures)
                // For millions of Kelvin, use a special color scheme
                if (Temperature > 100000.0f)
                {
                        // Very hot - intense blue-white
                        Color = FLinearColor(0.8f, 0.85f, 1.0f);
                }
                else
                {
                        float t = FMath::Min((Temperature - 10000.0f) / 100000.0f, 1.0f);
                        Color = FLinearColor(0.9f - 0.1f * t, 0.95f - 0.1f * t, 1.0f);
                }
        }

        return Color;
}

float ARealisticSunActor::BlackbodyRadiance(float Temperature, float WavelengthNm)
{
        // Planck's law: B(λ,T) = (2hc²/λ⁵) × 1/(exp(hc/λkT) - 1)
        // Simplified for real-time use

        float WavelengthM = WavelengthNm * 1e-9f; // Convert to meters

        float h = PLANCK_CONSTANT;
        float c = SPEED_OF_LIGHT;
        float k = 1.380649e-23f; // Boltzmann constant

        float Exponent = (h * c) / (WavelengthM * k * Temperature);

        // Avoid overflow
        if (Exponent > 700.0f)
        {
                return 0.0f;
        }

        float Denominator = FMath::Exp(Exponent) - 1.0f;
        if (Denominator < 1e-10f)
        {
                return 0.0f;
        }

        float Wavelength5 = FMath::Pow(WavelengthM, 5.0f);
        float Numerator = 2.0f * h * c * c / Wavelength5;

        return Numerator / Denominator;
}

void ARealisticSunActor::GenerateProceduralSunspots(int32 Count)
{
        Sunspots.Empty();

        for (int32 i = 0; i < Count; ++i)
        {
                FRealisticSunspotData NewSpot;

                // Sunspots appear in activity belts around ±5° to ±35° latitude
                float BeltCenter = (RandomStream.FRand() > 0.5f) ? 15.0f : -15.0f;
                NewSpot.Latitude = BeltCenter + RandomStream.FRandRange(-20.0f, 20.0f);
                NewSpot.Longitude = RandomStream.FRandRange(-180.0f, 180.0f);

                // Size distribution follows power law
                float SizeRand = RandomStream.FRand();
                NewSpot.RelativeSize = 0.005f + 0.045f * FMath::Pow(SizeRand, 2.0f);

                // Magnetic properties
                NewSpot.UmbraIntensity = 0.15f + 0.15f * RandomStream.FRand();
                NewSpot.PenumbraRatio = 0.35f + 0.25f * RandomStream.FRand();
                NewSpot.TwistAngle = RandomStream.FRandRange(-60.0f, 60.0f);

                // Lifecycle
                NewSpot.Age = RandomStream.FRandRange(0.0f, 100.0f);
                NewSpot.Lifespan = RandomStream.FRandRange(50.0f, 300.0f);

                Sunspots.Add(NewSpot);
        }
}

void ARealisticSunActor::SpawnProminence(const FRealisticProminenceData& Prominence)
{
        Prominences.Add(Prominence);

        // Broadcast event
        OnProminenceEvent.Broadcast(Prominence);

        // Generate procedural mesh for prominence
        if (ProminenceMesh && ProminenceMID)
        {
                // This would create a procedural arch geometry
                // Implementation depends on specific visualization needs
        }
}

void ARealisticSunActor::TriggerSolarFlare(const FRealisticSolarFlareData& Flare)
{
        // Only allow one active flare at a time
        if (ActiveFlare.Progress > 0.0f && ActiveFlare.Progress < 1.0f)
        {
                return;
        }

        ActiveFlare = Flare;
        ActiveFlare.Progress = 0.001f; // Start flare

        // Broadcast event
        OnSolarFlareEvent.Broadcast(ActiveFlare);
}

FRealisticProminenceData ARealisticSunActor::GenerateRandomProminence()
{
        FRealisticProminenceData Prom;

        // Prominences typically occur near the solar limb
        Prom.BaseLatitude = RandomStream.FRandRange(-45.0f, 45.0f);
        Prom.BaseLongitude = RandomStream.FRandRange(-180.0f, 180.0f);

        // Height varies based on activity
        float ActivityMult = 1.0f;
        switch (ActivityLevel)
        {
        case ERealisticSunActivityLevel::Minimum: ActivityMult = 0.3f; break;
        case ERealisticSunActivityLevel::Low: ActivityMult = 0.6f; break;
        case ERealisticSunActivityLevel::Moderate: ActivityMult = 1.0f; break;
        case ERealisticSunActivityLevel::High: ActivityMult = 1.3f; break;
        case ERealisticSunActivityLevel::Maximum: ActivityMult = 1.5f; break;
        }

        Prom.HeightExtent = RandomStream.FRandRange(0.1f, MaxProminenceHeight) * ActivityMult;
        Prom.ArcSpan = RandomStream.FRandRange(20.0f, 90.0f);
        Prom.Temperature = RandomStream.FRandRange(8000.0f, 15000.0f);
        Prom.Velocity = RandomStream.FRandRange(10.0f, 100.0f);
        Prom.Intensity = RandomStream.FRandRange(0.5f, 1.0f);

        return Prom;
}

FRealisticSolarFlareData ARealisticSunActor::GenerateRandomFlare()
{
        FRealisticSolarFlareData Flare;

        // Flare class distribution (logarithmic)
        float ClassRand = RandomStream.FRand();
        if (ClassRand < 0.5f)
        {
                // C-class (minor)
                Flare.IntensityClass = RandomStream.FRandRange(1.0f, 9.0f);
        }
        else if (ClassRand < 0.8f)
        {
                // M-class (medium)
                Flare.IntensityClass = RandomStream.FRandRange(10.0f, 90.0f);
        }
        else if (ClassRand < 0.95f)
        {
                // X-class (major)
                Flare.IntensityClass = RandomStream.FRandRange(100.0f, 900.0f);
        }
        else
        {
                // Extreme X-class
                Flare.IntensityClass = RandomStream.FRandRange(100.0f, 1000.0f);
        }

        // Scale for visual effect
        Flare.IntensityClass = FMath::LogX(10.0f, Flare.IntensityClass + 1.0f) / 3.0f;

        // Duration scales with class
        Flare.Duration = FMath::Lerp(60.0f, 600.0f, Flare.IntensityClass / 3.0f);

        // Position
        Flare.Latitude = RandomStream.FRandRange(-35.0f, 35.0f);
        Flare.Longitude = RandomStream.FRandRange(-180.0f, 180.0f);

        // Peak time (typically within first third of duration)
        Flare.PeakTime = RandomStream.FRandRange(0.2f, 0.4f);
        Flare.Progress = 0.0f;

        return Flare;
}
