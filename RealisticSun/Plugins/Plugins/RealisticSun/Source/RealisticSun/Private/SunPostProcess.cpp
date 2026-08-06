#include "SunPostProcess.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"

USunPostProcessComponent::USunPostProcessComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void USunPostProcessComponent::BeginPlay()
{
    Super::BeginPlay();

    // Загрузка пост-процесс материала
    UMaterialInterface* PPMaterial = LoadObject<UMaterialInterface>(nullptr,
        TEXT("/RealisticSun/Materials/M_SunPostProcess"));

    if (PPMaterial)
    {
        PostProcessMID = UMaterialInstanceDynamic::Create(PPMaterial, this);
    }
}

void USunPostProcessComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                              FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    UpdatePostProcessParameters();
}

void USunPostProcessComponent::UpdatePostProcessParameters()
{
    if (!PostProcessMID)
        return;

    PostProcessMID->SetScalarParameterValue(TEXT("BloomIntensity"),
        bEnableBloom ? BloomIntensity : 0.0f);
    PostProcessMID->SetScalarParameterValue(TEXT("GodRayIntensity"),
        bEnableGodRays ? GodRayIntensity : 0.0f);
    PostProcessMID->SetScalarParameterValue(TEXT("LensFlareIntensity"),
        bEnableLensFlare ? LensFlareIntensity : 0.0f);
    PostProcessMID->SetScalarParameterValue(TEXT("BloomThreshold"), BloomThreshold);
}

void USunPostProcessComponent::SetBloomIntensity(float Intensity)
{
    BloomIntensity = FMath::Clamp(Intensity, 0.0f, 10.0f);
}

void USunPostProcessComponent::SetGodRayIntensity(float Intensity)
{
    GodRayIntensity = FMath::Clamp(Intensity, 0.0f, 5.0f);
}

void USunPostProcessComponent::SetLensFlareIntensity(float Intensity)
{
    LensFlareIntensity = FMath::Clamp(Intensity, 0.0f, 5.0f);
}
