#include "SpawnObject.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "RocketActor.h"
#include "HellionActor.h"

ACelestialBodyActor* FSpawnObject::SpawnCelestialBody(UWorld* World, const FCelestialBodyData& Data, float MetersPerUU, float VisualScale)
{
    FActorSpawnParameters Params;
    Params.Name = *Data.Name;
    
    ACelestialBodyActor* Body = nullptr;
    
    // Для Hellion используем специализированный актор с реалистичным материалом Солнца
    if (Data.Name == "Hellion")
    {
        Body = World->SpawnActor<AHellionActor>(AHellionActor::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
        UE_LOG(LogTemp, Log, TEXT("Spawning Hellion with AHellionActor (RealisticSunPlugin materials)"));
    }
    else
    {
        Body = World->SpawnActor<ACelestialBodyActor>(ACelestialBodyActor::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
    }
    
    Body->BodyData = Data;
#if WITH_EDITOR
    Body->SetActorLabel(Data.Name);
#endif

    // Для не-Hellion тел устанавливаем меш
    if (Data.Name != "Hellion")
    {
        UStaticMesh* SphereMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
        if (SphereMesh && Body->MeshComponent)
        {
            Body->MeshComponent->SetStaticMesh(SphereMesh);
            float VisualRadius = Body->BodyData.Radius / MetersPerUU * VisualScale;
            Body->MeshComponent->SetWorldScale3D(FVector(VisualRadius / 50.0f));
        }
    }
    // HellionActor сам управляет своим мешем в SetupVisual()
    
    return Body;
}

ARocketActor* FSpawnObject::SpawnRocket(UWorld* World,
                                        const FCelestialBodyData& Data,
                                        float MetersPerUU,
                                        float VisualScale,
                                        ACelestialBodyActor* ParentBody,
                                        bool bPlayerControlled)
{
    if (!World) return nullptr;

    FActorSpawnParameters Params;
    Params.Name = *Data.Name;

    ARocketActor* Rocket = World->SpawnActor<ARocketActor>(ARocketActor::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
    if (!Rocket) return nullptr;

    Rocket->BodyData = Data;
#if WITH_EDITOR
    Rocket->SetActorLabel(Data.Name);
#endif

    // Визуальный размер: пусть длина 10м, ширина/высота 4м (на глаз). Базовый куб 100 UU -> масштаб = (размер_в_UU / 100).
    const float LenUU = (10.0f / MetersPerUU) * VisualScale;
    const float WidUU = (4.0f  / MetersPerUU) * VisualScale;
    if (Rocket->MeshComponent)
    {
        UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
        if (CubeMesh)
        {
            Rocket->MeshComponent->SetStaticMesh(CubeMesh);
            // Преобразуем в scale: базовый куб 100 UU — хотим LenUU x WidUU x WidUU
            Rocket->MeshComponent->SetWorldScale3D(FVector(LenUU/100.f, WidUU/100.f, WidUU/100.f));
        }
    }

    Rocket->bPlayerControlled = bPlayerControlled;
    Rocket->ParentBody = ParentBody;

    return Rocket;
}
