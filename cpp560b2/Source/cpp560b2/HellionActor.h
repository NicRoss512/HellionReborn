// HellionActor.h
// Актор Солнца: гравитация + визуал с реалистичным материалом из плагина

#pragma once

#include "CoreMinimal.h"
#include "CelestialBodyActor.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "RealisticSunMaterialGenerator.h"
#include "HellionActor.generated.h"

UCLASS()
class CPP560B2_API AHellionActor : public ACelestialBodyActor
{
    GENERATED_BODY()

public:
    AHellionActor();

    virtual void BeginPlay() override;

    // Настройка визуала из JSON данных
    void SetupVisual(double Radius, double RotationPeriod, float MetersPerUU, float VisualScale);

    // Обновление материалов (для динамических изменений)
    void UpdateSunMaterialParameters();

protected:
    // Корневой компонент для всех визуальных компонентов
    UPROPERTY(VisibleAnywhere, Category = "Visual|Root")
    USceneComponent* VisualRoot;

    // Основной меш поверхности Солнца
    UPROPERTY(VisibleAnywhere, Category = "Visual|Surface")
    UStaticMeshComponent* SunSurfaceMesh;

    // Меш короны
    UPROPERTY(VisibleAnywhere, Category = "Visual|Corona")
    UStaticMeshComponent* CoronaMesh;

    // Меш хромосферы
    UPROPERTY(VisibleAnywhere, Category = "Visual|Chromosphere")
    UStaticMeshComponent* ChromosphereMesh;

    // Динамические материалы
    UPROPERTY()
    UMaterialInstanceDynamic* SurfaceMaterialInstance;

    UPROPERTY()
    UMaterialInstanceDynamic* CoronaMaterialInstance;

    UPROPERTY()
    UMaterialInstanceDynamic* ChromosphereMaterialInstance;

    // Параметры для синхронизации
    float CachedMetersPerUU = 1.0f;
    float CachedVisualScale = 1.0f;
    double CachedRadius = 0.0;
    double CachedRotationPeriod = 0.0;

    // Приватные методы
private:
    // Инициализация всех материалов
    void InitializeSunMaterials();

    // Настройка параметров поверхности
    void SetupSurfaceMaterial(UMaterialInterface* BaseMaterial);

    // Настройка параметров короны
    void SetupCoronaMaterial(UMaterialInterface* BaseMaterial);

    // Настройка параметров хромосферы
    void SetupChromosphereMaterial(UMaterialInterface* BaseMaterial);
};