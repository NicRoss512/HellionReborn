// Copyright Epic Games, Inc. All Rights Reserved.

#include "SunProminenceComponent.h"
#include "RealisticSunActor.h"

USunProminenceComponent::USunProminenceComponent(const FObjectInitializer& ObjectInitializer)
        : Super(ObjectInitializer)
{
        PrimaryComponentTick.bCanEverTick = false;
        bUseComplexAsSimpleCollision = false;
        SetCollisionEnabled(ECollisionEnabled::NoCollision);
        SetCastShadow(false);
}

void USunProminenceComponent::GenerateGeometry(const FRealisticProminenceData& Data, float SunRadius)
{
        // Cache parameters
        CachedSunRadius = SunRadius;
        CachedBaseLatitude = Data.BaseLatitude;
        CachedBaseLongitude = Data.BaseLongitude;
        CachedHeightExtent = Data.HeightExtent;
        CachedArcSpan = Data.ArcSpan;
        CachedTemperature = Data.Temperature;
        CachedIntensity = Data.Intensity;

        // Clear existing data
        Vertices.Empty();
        Triangles.Empty();
        Normals.Empty();
        UVs.Empty();
        Colors.Empty();
        Tangents.Empty();

        const int32 NumArchSegments = ArchSegments;
        const int32 NumCrossSegments = CrossSectionSegments;
        const float AnimationPhase = 0.0f;

        // Generate vertices along the arch
        for (int32 i = 0; i <= NumArchSegments; i++)
        {
                float t = static_cast<float>(i) / static_cast<float>(NumArchSegments);
                GenerateCrossSection(t, i, AnimationPhase);
        }

        // Generate triangles
        for (int32 i = 0; i < NumArchSegments; i++)
        {
                for (int32 j = 0; j < NumCrossSegments; j++)
                {
                        int32 V0 = i * NumCrossSegments + j;
                        int32 V1 = i * NumCrossSegments + ((j + 1) % NumCrossSegments);
                        int32 V2 = (i + 1) * NumCrossSegments + j;
                        int32 V3 = (i + 1) * NumCrossSegments + ((j + 1) % NumCrossSegments);

                        Triangles.Add(V0);
                        Triangles.Add(V2);
                        Triangles.Add(V1);

                        Triangles.Add(V1);
                        Triangles.Add(V2);
                        Triangles.Add(V3);
                }
        }

        // Create mesh section (UE5.6 API - 8 parameters)
        CreateMeshSection(
                0,
                Vertices,
                Triangles,
                Normals,
                UVs,
                Colors,
                Tangents,
                false
        );
}

void USunProminenceComponent::UpdateAnimation(float DeltaTime, float Time)
{
        if (Vertices.Num() == 0 || CachedSunRadius <= 0)
        {
                return;
        }

        // Store old counts
        int32 OldVertCount = Vertices.Num();
        
        // Clear buffers
        Vertices.Empty();
        Normals.Empty();
        UVs.Empty();
        Colors.Empty();
        Tangents.Empty();

        const float AnimationPhase = Time * 0.1f;
        const int32 NumArchSegments = ArchSegments;

        // Regenerate vertices with animation
        for (int32 i = 0; i <= NumArchSegments; i++)
        {
                float t = static_cast<float>(i) / static_cast<float>(NumArchSegments);
                GenerateCrossSection(t, i, AnimationPhase);
        }

        // Update mesh
        if (Vertices.Num() == OldVertCount)
        {
                UpdateMeshSection(
                        0,
                        Vertices,
                        Normals,
                        UVs,
                        Colors,
                        Tangents
                );
        }
}

void USunProminenceComponent::ClearGeometry()
{
        ClearAllMeshSections();
        Vertices.Empty();
        Triangles.Empty();
        Normals.Empty();
        UVs.Empty();
        Colors.Empty();
        Tangents.Empty();
}

FVector USunProminenceComponent::CalculateArchPosition(float t, float SunRadius, float Phase)
{
        // Convert to radians
        float BaseLatRad = FMath::DegreesToRadians(CachedBaseLatitude);
        float BaseLonRad = FMath::DegreesToRadians(CachedBaseLongitude);
        float ArcSpanRad = FMath::DegreesToRadians(CachedArcSpan);

        // Height along arch (parabolic profile)
        float Height = FMath::Sin(PI * t) * CachedHeightExtent * SunRadius;

        // Angular position along arch
        float ArcPosition = (t - 0.5f) * ArcSpanRad;

        // Base position on sun surface
        FVector BasePos = FVector(
                FMath::Cos(BaseLatRad) * FMath::Cos(BaseLonRad),
                FMath::Sin(BaseLatRad),
                FMath::Cos(BaseLatRad) * FMath::Sin(BaseLonRad)
        ) * SunRadius;

        // Direction away from sun center
        FVector Radial = BasePos.GetSafeNormal();

        // Add twist effect
        float TwistAngle = CachedTemperature * 0.0001f;
        float HelixOffset = FMath::Sin(TWO_PI * t + Phase + TwistAngle) * 0.1f * SunRadius;

        // Calculate final position
        FVector ArchPos = BasePos + Radial * Height;

        // Add arch span rotation
        FRotator ArcRotation(0.0f, FMath::RadiansToDegrees(ArcPosition), 0.0f);
        ArchPos = ArcRotation.RotateVector(ArchPos);

        // Add helical twist
        FVector Right = FVector::CrossProduct(Radial, FVector::UpVector).GetSafeNormal();
        if (Right.IsNearlyZero())
        {
                Right = FVector::CrossProduct(Radial, FVector::ForwardVector).GetSafeNormal();
        }
        ArchPos += Right * HelixOffset;

        return ArchPos;
}

float USunProminenceComponent::CalculateRadius(float t, float BaseRadius, float Variation, float Phase)
{
        // Radius varies along arch
        float BaseRadiusFactor = FMath::Sin(PI * t);

        // Add turbulent variation
        float Turbulence = FMath::PerlinNoise3D(FVector(t * 10.0f, Phase * 0.1f, 0.0f)) * 0.5f + 0.5f;

        // Combine
        float Radius = BaseRadius * (BaseRadiusFactor + Variation * Turbulence * (1.0f - BaseRadiusFactor));

        return FMath::Max(Radius, BaseRadius * 0.2f);
}

void USunProminenceComponent::GenerateCrossSection(float t, int32 SegmentIndex, float Phase)
{
        const int32 NumCrossSegments = CrossSectionSegments;

        // Get position on magnetic field line
        FVector ArchCenter = CalculateArchPosition(t, CachedSunRadius, Phase);

        // Calculate plasma radius
        float BaseRadius = PlasmaRadius * CachedSunRadius;
        float Radius = CalculateRadius(t, BaseRadius, RadiusVariation, Phase);

        // Calculate tangent direction along arch
        FVector NextPos = CalculateArchPosition(FMath::Min(t + 0.01f, 1.0f), CachedSunRadius, Phase);
        FVector PrevPos = CalculateArchPosition(FMath::Max(t - 0.01f, 0.0f), CachedSunRadius, Phase);
        FVector TangentDir = (NextPos - PrevPos).GetSafeNormal();

        // Create coordinate frame
        FVector UpDir = ArchCenter.GetSafeNormal();
        FVector RightDir = FVector::CrossProduct(UpDir, TangentDir).GetSafeNormal();
        if (RightDir.IsNearlyZero())
        {
                RightDir = FVector::CrossProduct(UpDir, FVector::ForwardVector).GetSafeNormal();
        }
        FVector NormalDir = FVector::CrossProduct(TangentDir, RightDir).GetSafeNormal();

        // Generate vertices around cross-section
        for (int32 j = 0; j < NumCrossSegments; j++)
        {
                float Angle = TWO_PI * static_cast<float>(j) / static_cast<float>(NumCrossSegments);

                // Position on tube surface
                FVector LocalPos = FMath::Cos(Angle) * RightDir + FMath::Sin(Angle) * NormalDir;
                FVector VertexPos = ArchCenter + LocalPos * Radius;

                Vertices.Add(VertexPos);

                // Normal pointing outward
                Normals.Add(LocalPos);

                // UV coordinates
                FVector2D UV(t, static_cast<float>(j) / static_cast<float>(NumCrossSegments));
                UVs.Add(UV);

                // Color based on plasma temperature
                float TempFactor = FMath::GetRangePct(8000.0f, 20000.0f, CachedTemperature);
                FLinearColor VertexColor(
                        FMath::Lerp(0.8f, 1.0f, TempFactor),
                        FMath::Lerp(0.3f, 0.6f, TempFactor),
                        FMath::Lerp(0.1f, 0.4f, TempFactor),
                        CachedIntensity * (1.0f - t * 0.5f)
                );
                Colors.Add(VertexColor.ToFColor(true));

                // Tangent for normal mapping
                Tangents.Add(FProcMeshTangent(TangentDir, false));
        }
}

// ============== Prominence Manager ==============

USunProminenceManager::USunProminenceManager()
{
        PrimaryComponentTick.bCanEverTick = false;
}

USunProminenceComponent* USunProminenceManager::SpawnProminence(const FRealisticProminenceData& Data, float SunRadius)
{
        USunProminenceComponent* Component = GetOrCreateComponent();
        if (Component)
        {
                Component->GenerateGeometry(Data, SunRadius);
                Component->SetVisibility(true);
                ActiveProminences.Add(Component);
        }
        return Component;
}

void USunProminenceManager::RemoveProminence(USunProminenceComponent* Prominence)
{
        if (Prominence)
        {
                Prominence->ClearGeometry();
                Prominence->SetVisibility(false);
                ActiveProminences.Remove(Prominence);
                InactivePool.Add(Prominence);
        }
}

void USunProminenceManager::UpdateAllProminences(float DeltaTime)
{
        float Time = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;

        for (USunProminenceComponent* Prominence : ActiveProminences)
        {
                if (Prominence)
                {
                        Prominence->UpdateAnimation(DeltaTime, Time);
                }
        }
}

USunProminenceComponent* USunProminenceManager::GetOrCreateComponent()
{
        if (InactivePool.Num() > 0)
        {
                return InactivePool.Pop();
        }

        USunProminenceComponent* NewComponent = NewObject<USunProminenceComponent>(this, NAME_None, RF_Transient);
        if (NewComponent)
        {
                NewComponent->SetupAttachment(this);
                NewComponent->RegisterComponent();
        }
        return NewComponent;
}
