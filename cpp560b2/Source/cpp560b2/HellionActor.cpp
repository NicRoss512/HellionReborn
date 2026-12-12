// HellionActor.cpp
// Актор Солнца: гравитация + визуал. Визуал целиком делегирован плагину
// RealisticSun: USunStarVisualComponent строит оболочки, материалы, PointLight
// в центре и PostProcessVolume с оптическими эффектами.

#include "HellionActor.h"
#include "Components/SceneComponent.h"

AHellionActor::AHellionActor()
{
    PrimaryActorTick.bCanEverTick = false; // GravitySystem управляет позицией

    // Создаём корневой компонент для визуалов
    VisualRoot = CreateDefaultSubobject<USceneComponent>(TEXT("VisualRoot"));
    RootComponent = VisualRoot;

    // Компонент-владелец визуала звезды (плагин RealisticSun)
    StarVisual = CreateDefaultSubobject<USunStarVisualComponent>(TEXT("SunStarVisual"));

    // Скрываем стандартный меш родителя (он используется для коллизий, если нужно)
    if (MeshComponent)
    {
        MeshComponent->SetVisibility(false);
    }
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

    // Параметры визуала → плагин (масштабы оболочек, свет, PP — внутри плагина)
    FSunStarVisualConfig Config;
    Config.SunRadiusUU = SunRadiusUU;
    if (RotationPeriod > 0.0)
    {
        Config.RotationSpeedDegPerSec = 360.0f / static_cast<float>(RotationPeriod);
    }

    StarVisual->BuildStar(VisualRoot, Config);

    UE_LOG(LogTemp, Log, TEXT("AHellionActor: Setup visual with Radius=%.3f UU, RotationPeriod=%.3f hours"),
        SunRadiusUU, RotationPeriod / 3600.0f);
}
