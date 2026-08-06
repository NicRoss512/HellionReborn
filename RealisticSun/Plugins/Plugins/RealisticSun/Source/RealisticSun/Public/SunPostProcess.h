#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PostProcess/PostProcessMaterialInput.h"
#include "Materials/MaterialInterface.h"
#include "SunPostProcess.generated.h"

/**
 * Компонент для пост-процесса солнца
 * (bloom, lens flare, god rays)
 */
UCLASS(ClassGroup=(Rendering), meta=(BlueprintSpawnableComponent))
class REALISTICSUN_API USunPostProcessComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USunPostProcessComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
                               FActorComponentTickFunction* ThisTickFunction) override;

    /** Включить bloom */
    UPROPERTY(EditAnywhere, Category = "SunPostProcess")
    bool bEnableBloom = true;

    /** Интенсивность bloom */
    UPROPERTY(EditAnywhere, Category = "SunPostProcess", meta = (ClampMin = "0.0", ClampMax = "10.0"))
    float BloomIntensity = 2.5f;

    /** Bloom threshold (EV) */
    UPROPERTY(EditAnywhere, Category = "SunPostProcess", meta = (ClampMin = "-2.0", ClampMax = "10.0"))
    float BloomThreshold = 1.0f;

    /** Включить God Rays */
    UPROPERTY(EditAnywhere, Category = "SunPostProcess")
    bool bEnableGodRays = true;

    /** Интенсивность God Rays */
    UPROPERTY(EditAnywhere, Category = "SunPostProcess", meta = (ClampMin = "0.0", ClampMax = "5.0"))
    float GodRayIntensity = 1.0f;

    /** Включить Lens Flare */
    UPROPERTY(EditAnywhere, Category = "SunPostProcess")
    bool bEnableLensFlare = true;

    /** Интенсивность Lens Flare */
    UPROPERTY(EditAnywhere, Category = "SunPostProcess", meta = (ClampMin = "0.0", ClampMax = "5.0"))
    float LensFlareIntensity = 1.0f;

    // ============================================================
    // API
    // ============================================================

    UFUNCTION(Category = "SunPostProcess")
    void SetBloomIntensity(float Intensity);

    UFUNCTION(Category = "SunPostProcess")
    void SetGodRayIntensity(float Intensity);

    UFUNCTION(Category = "SunPostProcess")
    void SetLensFlareIntensity(float Intensity);

private:
    UPROPERTY()
    TObjectPtr<UMaterialInstanceDynamic> PostProcessMID;

    void UpdatePostProcessParameters();
};
