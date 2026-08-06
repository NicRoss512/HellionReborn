#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SunComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PostProcessComponent.h"
#include "SunActor.generated.h"

/**
 * ASunActor — размещаемый в мире актор реалистичного Солнца.
 * Содержит SunComponent + DirectionalLight + PostProcess.
 * Управляется через API SunComponent.
 */
UCLASS(HideCategories=(Input, Collision, LOD, Cooking))
class REALISTICSUN_API ASunActor : public AActor
{
    GENERATED_BODY()

public:
    ASunActor();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    // ============================================================
    // Компоненты
    // ============================================================

    /** Корневой компонент-сцена */
    UPROPERTY(VisibleAnywhere, Category = "Sun")
    TObjectPtr<USceneComponent> RootScene;

    /** Компонент симуляции Солнца */
    UPROPERTY(VisibleAnywhere, Category = "Sun")
    TObjectPtr<USunComponent> SunSimulation;

    /** Направленный свет от Солнца */
    UPROPERTY(VisibleAnywhere, Category = "Sun|Lighting")
    TObjectPtr<UDirectionalLightComponent> SunLight;

    /** Post-process для bloom и цветокоррекции */
    UPROPERTY(VisibleAnywhere, Category = "Sun|PostProcess")
    TObjectPtr<UPostProcessComponent> SunPostProcess;

    // ============================================================
    // Параметры освещения
    // ============================================================

    /** Автоматически синхронизировать свет с температурой солнца */
    UPROPERTY(EditAnywhere, Category = "Sun|Lighting")
    bool bSyncLightWithTemperature = true;

    /** Базовая интенсивность света (lux) */
    UPROPERTY(EditAnywhere, Category = "Sun|Lighting", meta = (ClampMin = "0.0", ClampMax = "150000.0"))
    float BaseLightIntensity = 100000.0f;

    /** Включить volumetric bloom */
    UPROPERTY(EditAnywhere, Category = "Sun|PostProcess")
    bool bEnableBloom = true;

    /** Интенсивность bloom */
    UPROPERTY(EditAnywhere, Category = "Sun|PostProcess", meta = (ClampMin = "0.0", ClampMax = "10.0"))
    float BloomIntensity = 2.0f;

    // ============================================================
    // API доступ к SunComponent
    // ============================================================

    /** Получить компонент Солнца для прямого управления */
    UFUNCTION(Category = "Sun")
    USunComponent* GetSunComponent() const { return SunSimulation; }

protected:
    /** Синхронизация света */
    void UpdateLighting();

    /** Настройка Post-Process */
    void SetupPostProcess();
};
