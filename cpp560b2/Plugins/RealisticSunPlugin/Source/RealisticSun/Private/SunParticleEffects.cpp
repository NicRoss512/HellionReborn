// Copyright Epic Games, Inc. All Rights Reserved.

#include "SunParticleEffects.h"
#include "RealisticSunActor.h"
#include "NiagaraFunctionLibrary.h"

USunParticleEffects::USunParticleEffects()
{
        PrimaryComponentTick.bCanEverTick = false;
}

void USunParticleEffects::InitializeSolarEffects(float SunRadius, float ActivityLevel)
{
        CurrentSunRadius = SunRadius;
        CurrentActivityLevel = ActivityLevel;

        // Set asset if provided
        if (SolarWindSystem)
        {
                SetAsset(SolarWindSystem);
                SetFloatParameter(FName("SunRadius"), SunRadius);
                SetFloatParameter(FName("ActivityLevel"), ActivityLevel);
        }
}

void USunParticleEffects::UpdateParticleEffects(float DeltaTime, const FRealisticSolarFlareData& FlareData)
{
        // Update time-based parameters
        float Time = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;

        // Update solar wind
        if (SolarWindSystem)
        {
                SetFloatParameter(FName("Time"), Time);
        }

        // Update flare if active
        if (FlareData.Progress > 0.0f && FlareData.Progress < 1.0f)
        {
                SetFloatParameter(FName("FlareIntensity"), FlareData.IntensityClass);
                SetFloatParameter(FName("FlareProgress"), FlareData.Progress);
        }
}

void USunParticleEffects::TriggerFlareEffect(const FRealisticSolarFlareData& FlareData)
{
        if (FlareSystem)
        {
                // Spawn flare effect at position
                UNiagaraComponent* FlareComponent = UNiagaraFunctionLibrary::SpawnSystemAttached(
                        FlareSystem,
                        this,
                        NAME_None,
                        FVector::ZeroVector,
                        FRotator::ZeroRotator,
                        EAttachLocation::KeepRelativeOffset,
                        false
                );

                if (FlareComponent)
                {
                        FlareComponent->SetFloatParameter(FName("Intensity"), FlareData.IntensityClass);
                        FlareComponent->SetFloatParameter(FName("Duration"), FlareData.Duration);
                        FlareComponent->SetFloatParameter(FName("Latitude"), FlareData.Latitude);
                        FlareComponent->SetFloatParameter(FName("Longitude"), FlareData.Longitude);
                }
        }
}

void USunParticleEffects::SetSolarWindIntensity(float Intensity)
{
        SetFloatParameter(FName("WindIntensity"), Intensity);
}

void USunParticleEffects::UpdateProminencePositions(const TArray<FRealisticProminenceData>& Prominences, float SunRadius)
{
        if (Prominences.Num() == 0)
        {
                return;
        }

        // Update prominence count
        SetIntParameter(FName("ProminenceCount"), Prominences.Num());

        // Set individual prominence positions
        int32 MaxProms = FMath::Min(Prominences.Num(), 8);
        for (int32 i = 0; i < MaxProms; i++)
        {
                FString Prefix = FString::Printf(TEXT("Prom%d_"), i);
                SetFloatParameter(FName(*(Prefix + "Lat")), Prominences[i].BaseLatitude);
                SetFloatParameter(FName(*(Prefix + "Lon")), Prominences[i].BaseLongitude);
                SetFloatParameter(FName(*(Prefix + "Height")), Prominences[i].HeightExtent);
        }
}

// ============== Data Interface Implementation ==============

FVector USolarParticleDataInterface::GenerateSolarWindVelocity(float BaseSpeed, float Spread, int32 Seed)
{
        FRandomStream Random(Seed);

        // Radial direction with some spread
        float Theta = Random.FRandRange(0.0f, TWO_PI);
        float Phi = Random.FRandRange(0.0f, Spread * PI / 180.0f);

        FVector Direction = FVector(
                FMath::Cos(Theta) * FMath::Sin(Phi),
                FMath::Sin(Theta) * FMath::Sin(Phi),
                FMath::Cos(Phi)
        );

        float Speed = BaseSpeed * Random.FRandRange(0.8f, 1.2f);

        return Direction * Speed;
}

float USolarParticleDataInterface::CalculateParticleLifetime(float Distance, float Speed)
{
        // Time to travel distance at speed
        if (Speed < KINDA_SMALL_NUMBER)
        {
                return 0.0f;
        }

        return Distance / Speed;
}

FVector USolarParticleDataInterface::GenerateFlareVelocity(float IntensityClass, float Latitude, float Longitude, int32 Seed)
{
        FRandomStream Random(Seed);

        // Convert position to direction
        float LatRad = FMath::DegreesToRadians(Latitude);
        float LonRad = FMath::DegreesToRadians(Longitude);

        FVector Radial = FVector(
                FMath::Cos(LatRad) * FMath::Cos(LonRad),
                FMath::Sin(LatRad),
                FMath::Cos(LatRad) * FMath::Sin(LonRad)
        );

        // Add random spread based on flare intensity
        float Spread = 30.0f * IntensityClass / 3.0f;
        float SpreadTheta = Random.FRandRange(-Spread, Spread) * PI / 180.0f;
        float SpreadPhi = Random.FRandRange(-Spread, Spread) * PI / 180.0f;

        // Apply spread
        FVector SpreadVec = FVector(
                FMath::Sin(SpreadTheta) * FMath::Cos(SpreadPhi),
                FMath::Sin(SpreadTheta) * FMath::Sin(SpreadPhi),
                FMath::Cos(SpreadTheta)
        );

        FVector FinalDirection = (Radial + SpreadVec * 0.5f).GetSafeNormal();

        // Speed based on flare intensity
        float Speed = 500000.0f * IntensityClass; // m/s, scaled for visualization

        return FinalDirection * Speed;
}

FLinearColor USolarParticleDataInterface::TemperatureToParticleColor(float Temperature)
{
        // Simplified temperature to color
        if (Temperature < 5000.0f)
        {
                return FLinearColor(1.0f, 0.3f, 0.1f); // Deep red
        }
        else if (Temperature < 10000.0f)
        {
                float t = (Temperature - 5000.0f) / 5000.0f;
                return FLinearColor(1.0f, 0.3f + 0.4f * t, 0.1f + 0.3f * t); // Red to orange
        }
        else if (Temperature < 50000.0f)
        {
                float t = (Temperature - 10000.0f) / 40000.0f;
                return FLinearColor(1.0f - 0.2f * t, 0.7f + 0.2f * t, 0.4f + 0.4f * t); // Orange to yellow
        }
        else
        {
                float t = FMath::Min((Temperature - 50000.0f) / 2000000.0f, 1.0f);
                return FLinearColor(0.8f + 0.2f * t, 0.9f + 0.1f * t, 1.0f); // White-blue (corona)
        }
}

FVector USolarParticleDataInterface::GenerateProminenceFlow(float BaseLatitude, float BaseLongitude, float Time, int32 Seed)
{
        FRandomStream Random(Seed + FMath::FloorToInt(Time * 10.0f));

        // Convert base position to direction
        float LatRad = FMath::DegreesToRadians(BaseLatitude);
        float LonRad = FMath::DegreesToRadians(BaseLongitude);

        FVector Radial = FVector(
                FMath::Cos(LatRad) * FMath::Cos(LonRad),
                FMath::Sin(LatRad),
                FMath::Cos(LatRad) * FMath::Sin(LonRad)
        );

        // Flow direction has tangential component (along prominence arch)
        float FlowAngle = Time * 0.5f + Random.FRand() * TWO_PI;

        FVector Tangent = FVector::CrossProduct(Radial, FVector::UpVector).GetSafeNormal();
        if (Tangent.IsNearlyZero())
        {
                Tangent = FVector::CrossProduct(Radial, FVector::ForwardVector).GetSafeNormal();
        }
        FVector Binormal = FVector::CrossProduct(Radial, Tangent);

        // Combine radial and tangential flow
        FVector Flow = Radial * 0.7f + (Tangent * FMath::Cos(FlowAngle) + Binormal * FMath::Sin(FlowAngle)) * 0.3f;

        return Flow.GetSafeNormal();
}
