// HellionActor.cpp
// Актор Солнца: гравитация + визуал с реалистичным материалом из плагина

#include "HellionActor.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AHellionActor::AHellionActor()
{
    PrimaryActorTick.bCanEverTick = false; // GravitySystem управляет позицией

    // Создаём корневой компонент для визуалов
    VisualRoot = CreateDefaultSubobject<USceneComponent>(TEXT("VisualRoot"));
    RootComponent = VisualRoot;

    // Основной меш поверхности
    SunSurfaceMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SunSurfaceMesh"));
    SunSurfaceMesh->SetupAttachment(VisualRoot);
    SunSurfaceMesh->SetMobility(EComponentMobility::Movable);
    SunSurfaceMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SunSurfaceMesh->SetHiddenInGame(false);

    // Загружаем базовую сферу
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMeshFinder(TEXT("/Engine/EngineMeshes/Sphere.Sphere"));
    if (SphereMeshFinder.Succeeded())
    {
        SunSurfaceMesh->SetStaticMesh(SphereMeshFinder.Object);
    }

    // Меш короны (чуть больше основного)
    CoronaMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CoronaMesh"));
    CoronaMesh->SetupAttachment(VisualRoot);
    CoronaMesh->SetMobility(EComponentMobility::Movable);
    CoronaMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    CoronaMesh->SetHiddenInGame(false);
    CoronaMesh->SetCastShadow(false);

    if (SphereMeshFinder.Succeeded())
    {
        CoronaMesh->SetStaticMesh(SphereMeshFinder.Object);
    }

    // Меш хромосферы (между поверхностью и короной)
    ChromosphereMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ChromosphereMesh"));
    ChromosphereMesh->SetupAttachment(VisualRoot);
    ChromosphereMesh->SetMobility(EComponentMobility::Movable);
    ChromosphereMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ChromosphereMesh->SetHiddenInGame(false);
    ChromosphereMesh->SetCastShadow(false);

    if (SphereMeshFinder.Succeeded())
    {
        ChromosphereMesh->SetStaticMesh(SphereMeshFinder.Object);
    }

    // Скрываем стандартный меш родителя (он будет использоваться для коллизий если нужно)
    MeshComponent->SetVisibility(false);
}

void AHellionActor::BeginPlay()
{
    Super::BeginPlay();

    // Скрываем стандартный меш родителя
    if (MeshComponent)
    {
        MeshComponent->SetVisibility(false);
    }
}

void AHellionActor::SetupVisual(double Radius, double RotationPeriod, float MetersPerUU, float VisualScale)
{
    CachedMetersPerUU = MetersPerUU;
    CachedVisualScale = VisualScale;
    CachedRadius = Radius;
    CachedRotationPeriod = RotationPeriod;

    // Рассчитываем размер в UU
    float SunRadiusUU = static_cast<float>(Radius / MetersPerUU) * VisualScale;

    // Масштабируем основной меш (базовая сфера имеет радиус 50 UU)
    SunSurfaceMesh->SetWorldScale3D(FVector(SunRadiusUU / 50.0f));

    // Масштабируем хромосферу (на 5% больше)
    ChromosphereMesh->SetWorldScale3D(FVector(SunRadiusUU / 50.0f * 1.05f));

    // Масштабируем корону (в 1.5 раза больше)
    CoronaMesh->SetWorldScale3D(FVector(SunRadiusUU / 50.0f * 1.5f));

    // Инициализируем материалы из плагина
    InitializeSunMaterials();

    UE_LOG(LogTemp, Log, TEXT("AHellionActor: Setup visual with Radius=%.3f UU, RotationPeriod=%.3f hours"), SunRadiusUU, RotationPeriod / 3600.0f);
}

void AHellionActor::InitializeSunMaterials()
{
    // Генерируем материалы из RealisticSunPlugin
    UMaterialInterface* SurfaceMat = URealisticSunMaterialGenerator::GenerateSurfaceMaterial("/Game/Materials/Sun/");
    UMaterialInterface* CoronaMat = URealisticSunMaterialGenerator::GenerateCoronaMaterial("/Game/Materials/Sun/");
    UMaterialInterface* ChromosphereMat = URealisticSunMaterialGenerator::GenerateChromosphereMaterial("/Game/Materials/Sun/");

    if (SurfaceMat)
    {
        SetupSurfaceMaterial(SurfaceMat);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("AHellionActor: Failed to generate surface material, using default"));
        // Fallback на базовый emissive материал
        static ConstructorHelpers::FObjectFinder<UMaterialInterface> DefaultMatFinder(TEXT("/Engine/EngineResources/DefaultMaterial.DefaultMaterial"));
        if (DefaultMatFinder.Succeeded())
        {
            SurfaceMaterialInstance = UMaterialInstanceDynamic::Create(DefaultMatFinder.Object, this);
            SunSurfaceMesh->SetMaterial(0, SurfaceMaterialInstance);
            SurfaceMaterialInstance->SetScalarParameterValue(TEXT("Emissive"), 1.0f);
            SurfaceMaterialInstance->SetVectorParameterValue(TEXT("EmissiveColor"), FLinearColor(1.0f, 0.9f, 0.7f, 1.0f));
        }
    }

    if (CoronaMat)
    {
        SetupCoronaMaterial(CoronaMat);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("AHellionActor: Failed to generate corona material"));
    }

    if (ChromosphereMat)
    {
        SetupChromosphereMaterial(ChromosphereMat);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("AHellionActor: Failed to generate chromosphere material"));
    }
}

void AHellionActor::SetupSurfaceMaterial(UMaterialInterface* BaseMaterial)
{
    if (!BaseMaterial || CachedRadius <= 0.0)
        return;

    SurfaceMaterialInstance = UMaterialInstanceDynamic::Create(BaseMaterial, this);
    SunSurfaceMesh->SetMaterial(0, SurfaceMaterialInstance);

    // Рассчитываем параметры
    float SunRadiusUU = static_cast<float>(CachedRadius / CachedMetersPerUU) * CachedVisualScale;

    // Устанавливаем параметры материала (без проверки - просто устанавливаем)
    SurfaceMaterialInstance->SetScalarParameterValue(TEXT("SunRadius"), SunRadiusUU);

    // Скорость вращения (градусы в секунду)
    if (CachedRotationPeriod > 0.0)
    {
        float RotationSpeedDegPerSec = 360.0f / static_cast<float>(CachedRotationPeriod);
        SurfaceMaterialInstance->SetScalarParameterValue(TEXT("RotationSpeed"), RotationSpeedDegPerSec);
    }

    // Температура поверхности (по умолчанию 5778K)
    SurfaceMaterialInstance->SetScalarParameterValue(TEXT("SurfaceTemperature"), 5778.0f);

    UE_LOG(LogTemp, Log, TEXT("AHellionActor: Surface material configured, Radius=%.3f UU"), SunRadiusUU);
}

void AHellionActor::SetupCoronaMaterial(UMaterialInterface* BaseMaterial)
{
    if (!BaseMaterial)
        return;

    CoronaMaterialInstance = UMaterialInstanceDynamic::Create(BaseMaterial, this);
    CoronaMesh->SetMaterial(0, CoronaMaterialInstance);

    // Параметры короны
    CoronaMaterialInstance->SetScalarParameterValue(TEXT("CoronaIntensity"), 1.0f);
    CoronaMaterialInstance->SetScalarParameterValue(TEXT("CoronaTemperature"), 2000000.0f);

    UE_LOG(LogTemp, Log, TEXT("AHellionActor: Corona material configured"));
}

void AHellionActor::SetupChromosphereMaterial(UMaterialInterface* BaseMaterial)
{
    if (!BaseMaterial)
        return;

    ChromosphereMaterialInstance = UMaterialInstanceDynamic::Create(BaseMaterial, this);
    ChromosphereMesh->SetMaterial(0, ChromosphereMaterialInstance);

    // Параметры хромосферы
    ChromosphereMaterialInstance->SetScalarParameterValue(TEXT("ChromosphereIntensity"), 0.5f);

    UE_LOG(LogTemp, Log, TEXT("AHellionActor: Chromosphere material configured"));
}

void AHellionActor::UpdateSunMaterialParameters()
{
    // Обновление параметров если они изменились
    if (SurfaceMaterialInstance && CachedRotationPeriod > 0.0)
    {
        float RotationSpeedDegPerSec = 360.0f / static_cast<float>(CachedRotationPeriod);
        SurfaceMaterialInstance->SetScalarParameterValue(TEXT("RotationSpeed"), RotationSpeedDegPerSec);
    }
}
