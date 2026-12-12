// HellionActor.h
// Актор Солнца: гравитация + визуал. Весь визуал (оболочки, материалы, свет,
// пост-процесс) принадлежит плагину RealisticSun (USunStarVisualComponent).

#pragma once

#include "CoreMinimal.h"
#include "CelestialBodyActor.h"
#include "SunStarVisual.h"
#include "HellionActor.generated.h"

UCLASS()
class CPP560B2_API AHellionActor : public ACelestialBodyActor
{
    GENERATED_BODY()

public:
    AHellionActor();

    virtual void BeginPlay() override;

    // Настройка визуала из JSON данных (делегирует плагину RealisticSun)
    void SetupVisual(double Radius, double RotationPeriod, float MetersPerUU, float VisualScale);

protected:
    // Корневой компонент для визуальных компонентов
    UPROPERTY(VisibleAnywhere, Category = "Visual|Root")
    USceneComponent* VisualRoot;

    // Владелец всего визуала звезды (плагин RealisticSun)
    UPROPERTY(VisibleAnywhere, Category = "Visual")
    USunStarVisualComponent* StarVisual;

    // Кэш физических параметров (для повторных настроек)
    float CachedMetersPerUU = 1.0f;
    float CachedVisualScale = 1.0f;
    double CachedRadius = 0.0;
    double CachedRotationPeriod = 0.0;
};
