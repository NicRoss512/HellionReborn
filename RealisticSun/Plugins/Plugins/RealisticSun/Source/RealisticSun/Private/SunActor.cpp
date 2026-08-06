#include "SunActor.h"
#include "Components/DirectionalLightComponent.h"

ASunActor::ASunActor()
{
    PrimaryActorTick.bCanEverTick = true;

    // Корневая сцена
    RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
    SetRootComponent(RootScene);

    // Sun Component
    SunSimulation = CreateDefaultSubobject<USunComponent>(TEXT("SunSimulation"));
    SunSimulation->SetupAttachment(RootScene);

    // Направленный свет
    SunLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("SunLight"));
    SunLight->SetupAttachment(RootScene);
    SunLight->SetIntensity(BaseLightIntensity);
    SunLight->SetLightColor(FLinearColor(1.0f, 0.95f, 0.85f));
    SunLight->bUseTemperature = true;
    SunLight->Temperature = 5778.0f;
    SunLight->SetAtmosphereSunLight(true);
    SunLight->SetCastShadows(true);
    SunLight->SetDynamicShadowCascades(4);
    SunLight->bEnableLightShaftBloom = true;
    SunLight->BloomScale = 0.5f;
    SunLight->BloomThreshold = 0.0f;

    // Post-Process
    SunPostProcess = CreateDefaultSubobject<UPostProcessComponent>(TEXT("SunPostProcess"));
    SunPostProcess->SetupAttachment(RootScene);
}

void ASunActor::BeginPlay()
{
    Super::BeginPlay();
    SetupPostProcess();
}

void ASunActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bSyncLightWithTemperature)
    {
        UpdateLighting();
    }
}

void ASunActor::UpdateLighting()
{
    if (!SunSimulation || !SunLight)
        return;

    float Temp = SunSimulation->GetSurfaceTemperature();
    SunLight->SetTemperature(Temp);

    // Интенсивность зависит от температуры (закон Стефана-Больцмана: L ∝ T⁴)
    float TempRatio = Temp / 5778.0f;
    float LuminosityFactor = FMath::Pow(TempRatio, 4.0f);
    SunLight->SetIntensity(BaseLightIntensity * LuminosityFactor);

    // Во время вспышек — увеличиваем интенсивность
    // (SunComponent передаёт информацию через свой внутренний стейт)
}

void ASunActor::SetupPostProcess()
{
    if (!SunPostProcess)
        return;

    FPostProcessSettings& Settings = SunPostProcess->Settings;

    // Bloom
    Settings.bOverride_BloomIntensity = true;
    Settings.BloomIntensity = BloomIntensity;

    Settings.bOverride_BloomThreshold = true;
    Settings.BloomThreshold = 1.0f;

    // Bloom convolution для реалистичных лучей
    Settings.bOverride_BloomMethod = true;
    Settings.BloomMethod = EBloomMethod::BM_SOG; // Standard

    // Bloom size tiers
    Settings.bOverride_BloomSizeScale = true;
    Settings.BloomSizeScale = 1.5f;

    // Lens flare
    Settings.bOverride_LensFlareIntensity = true;
    Settings.LensFlareIntensity = 1.0f;

    // Auto exposure
    Settings.bOverride_AutoExposureMethod = true;
    Settings.AutoExposureMethod = EAutoExposureMethod::AEM_Histogram;

    Settings.bOverride_AutoExposureBias = true;
    Settings.AutoExposureBias = -2.0f; // Солнце очень яркое

    // Chromatic aberration у краёв
    Settings.bOverride_SceneFringeIntensity = true;
    Settings.SceneFringeIntensity = 0.3f;

    UE_LOG(LogTemp, Log, TEXT("[RealisticSun] Post-process configured."));
}
