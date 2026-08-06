// =============================================================================
// SunMaterialManager.cpp — Полное управление материалами Солнца
// =============================================================================

#include "SunMaterialManager.h"
#include "SunTextureGenerator.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "EngineUtils.h"

USunMaterialManager::USunMaterialManager()
{
    PrimaryComponentTick.bCanEverTick = true;

    // Загрузка мастер-материалов из плагина
    static ConstructorHelpers::FObjectFinder<UMaterial> PhotoMat(
        TEXT("/RealisticSun/Materials/Master/M_Sun_Photosphere"));
    static ConstructorHelpers::FObjectFinder<UMaterial> ChromoMat(
        TEXT("/RealisticSun/Materials/Master/M_Sun_Chromosphere"));
    static ConstructorHelpers::FObjectFinder<UMaterial> CoronaMat(
        TEXT("/RealisticSun/Materials/Master/M_Sun_Corona"));
    static ConstructorHelpers::FObjectFinder<UMaterial> PromMat(
        TEXT("/RealisticSun/Materials/Master/M_Sun_Prominences"));
    static ConstructorHelpers::FObjectFinder<UMaterial> FlareMat(
        TEXT("/RealisticSun/Materials/Master/M_Sun_Flare"));
    static ConstructorHelpers::FObjectFinder<UMaterial> CMEMat(
        TEXT("/RealisticSun/Materials/Master/M_Sun_CME"));
    static ConstructorHelpers::FObjectFinder<UMaterial> GlowMat(
        TEXT("/RealisticSun/Materials/Master/M_Sun_Glow"));
    static ConstructorHelpers::FObjectFinder<UMaterialParameterCollection> MPCFinder(
        TEXT("/RealisticSun/Materials/ParameterCollections/MPC_SunParameters"));

    if (PhotoMat.Succeeded()) PhotosphereMasterMaterial = PhotoMat.Object;
    if (ChromoMat.Succeeded()) ChromosphereMasterMaterial = ChromoMat.Object;
    if (CoronaMat.Succeeded()) CoronaMasterMaterial = CoronaMat.Object;
    if (PromMat.Succeeded()) ProminenceMasterMaterial = PromMat.Object;
    if (FlareMat.Succeeded()) FlareMasterMaterial = FlareMat.Object;
    if (CMEMat.Succeeded()) CMEMasterMaterial = CMEMat.Object;
    if (GlowMat.Succeeded()) GlowMasterMaterial = GlowMat.Object;
    if (MPCFinder.Succeeded()) SunMPC = MPCFinder.Object;
}

void USunMaterialManager::BeginPlay()
{
    Super::BeginPlay();

    CreateDynamicMaterials();
    AssignMaterialsToMeshes();
    CreateNiagaraSystems();
}

// =============================================================================
// CreateDynamicMaterials
// =============================================================================
void USunMaterialManager::CreateDynamicMaterials()
{
    // Фотосфера
    if (PhotosphereMasterMaterial)
    {
        PhotosphereMID = UMaterialInstanceDynamic::Create(
            PhotosphereMasterMaterial, this, FName("PhotosphereMID"));

        // Начальные параметры
        PhotosphereMID->SetScalarParameterValue("Temperature", Configuration.Temperature);
        PhotosphereMID->SetScalarParameterValue("GranulationScale", Configuration.Photosphere.GranulationScale);
        PhotosphereMID->SetScalarParameterValue("GranulationSpeed", Configuration.Photosphere.GranulationSpeed);
        PhotosphereMID->SetScalarParameterValue("GranulationContrast", Configuration.Photosphere.GranulationContrast);
        PhotosphereMID->SetScalarParameterValue("GranulationDisplacement", Configuration.Photosphere.GranulationDisplacement);
        PhotosphereMID->SetScalarParameterValue("SunspotCount", Configuration.Photosphere.SunspotCount);
        PhotosphereMID->SetScalarParameterValue("SunspotSize", Configuration.Photosphere.SunspotSize);
        PhotosphereMID->SetScalarParameterValue("SunspotDarkness", Configuration.Photosphere.SunspotDarkness);
        PhotosphereMID->SetScalarParameterValue("PenumbraRatio", Configuration.Photosphere.PenumbraRatio);
        PhotosphereMID->SetScalarParameterValue("FaculaeIntensity", Configuration.Photosphere.FaculaeIntensity);
        PhotosphereMID->SetScalarParameterValue("LimbDarkeningStrength", Configuration.Photosphere.LimbDarkeningStrength);
        PhotosphereMID->SetScalarParameterValue("EmissiveIntensity", Configuration.EmissiveIntensity);
        PhotosphereMID->SetScalarParameterValue("RotationSpeed", Configuration.RotationSpeed);
        PhotosphereMID->SetScalarParameterValue("SolarActivity", Configuration.SolarActivity);
    }

    // Хромосфера
    if (ChromosphereMasterMaterial)
    {
        ChromosphereMID = UMaterialInstanceDynamic::Create(
            ChromosphereMasterMaterial, this, FName("ChromosphereMID"));

        ChromosphereMID->SetScalarParameterValue("ChromosphereThickness", 0.02f);
        ChromosphereMID->SetVectorParameterValue("ChromosphereColor",
            FLinearColor(1.0f, 0.15f, 0.05f, 1.0f));
        ChromosphereMID->SetScalarParameterValue("ChromosphereIntensity", 15.0f);
        ChromosphereMID->SetScalarParameterValue("SpiculeScale", 80.0f);
        ChromosphereMID->SetScalarParameterValue("SpiculeHeight", 0.03f);
        ChromosphereMID->SetScalarParameterValue("SpiculeSpeed", 0.05f);
    }

    // Корона
    if (CoronaMasterMaterial)
    {
        CoronaMID = UMaterialInstanceDynamic::Create(
            CoronaMasterMaterial, this, FName("CoronaMID"));

        CoronaMID->SetScalarParameterValue("CoronaSize", Configuration.Corona.Size);
        CoronaMID->SetScalarParameterValue("CoronaIntensity", Configuration.Corona.Intensity);
        CoronaMID->SetVectorParameterValue("CoronaColor",
            FLinearColor(Configuration.Corona.Color));
        CoronaMID->SetScalarParameterValue("StreamerCount", Configuration.Corona.StreamerCount);
        CoronaMID->SetScalarParameterValue("StreamerLength", Configuration.Corona.StreamerLength);
        CoronaMID->SetScalarParameterValue("StreamerWidth", Configuration.Corona.StreamerWidth);
        CoronaMID->SetScalarParameterValue("LoopCount", Configuration.Corona.LoopCount);
        CoronaMID->SetScalarParameterValue("LoopHeight", Configuration.Corona.LoopHeight);
        CoronaMID->SetScalarParameterValue("CoronaSpeed", Configuration.Corona.AnimationSpeed);
        CoronaMID->SetScalarParameterValue("CoronaTurbulence", Configuration.Corona.Turbulence);
        CoronaMID->SetScalarParameterValue("SolarActivity", Configuration.SolarActivity);
        CoronaMID->SetScalarParameterValue("KCoronaFalloff", 2.5f);
        CoronaMID->SetScalarParameterValue("FCoronaFalloff", 3.0f);
    }

    // Протуберанцы
    if (ProminenceMasterMaterial)
    {
        ProminenceMID = UMaterialInstanceDynamic::Create(
            ProminenceMasterMaterial, this, FName("ProminenceMID"));

        ProminenceMID->SetVectorParameterValue("ProminenceColor",
            FLinearColor(1.0f, 0.3f, 0.1f, 1.0f));
        ProminenceMID->SetScalarParameterValue("ProminenceIntensity", 20.0f);
        ProminenceMID->SetScalarParameterValue("PlasmaSpeed", 0.1f);
        ProminenceMID->SetScalarParameterValue("PlasmaScale", 5.0f);
        ProminenceMID->SetScalarParameterValue("PlasmaThickness", 0.3f);
        ProminenceMID->SetScalarParameterValue("TurbulenceAmount", 0.4f);
    }

    // Вспышка
    if (FlareMasterMaterial)
    {
        FlareMID = UMaterialInstanceDynamic::Create(
            FlareMasterMaterial, this, FName("FlareMID"));

        FlareMID->SetVectorParameterValue("FlareColor",
            FLinearColor(1.0f, 0.9f, 0.7f, 1.0f));
        FlareMID->SetScalarParameterValue("FlareIntensity", 100.0f);
        FlareMID->SetScalarParameterValue("FlarePhase", 0.0f);
        FlareMID->SetScalarParameterValue("FlareSize", 0.05f);
        FlareMID->SetScalarParameterValue("FlareRibbonLength", 0.15f);
    }

    // CME
    if (CMEMasterMaterial)
    {
        CMEMID = UMaterialInstanceDynamic::Create(
            CMEMasterMaterial, this, FName("CMEMID"));

        CMEMID->SetVectorParameterValue("CMEColor",
            FLinearColor(1.0f, 0.8f, 0.5f, 1.0f));
        CMEMID->SetScalarParameterValue("CMEIntensity", 25.0f);
        CMEMID->SetScalarParameterValue("CMEPhase", 0.0f);
        CMEMID->SetScalarParameterValue("CMESpeed", 1.0f);
        CMEMID->SetScalarParameterValue("CMESpread", 0.5f);
        CMEMID->SetScalarParameterValue("ShockFrontIntensity", 2.0f);
        CMEMID->SetScalarParameterValue("FluxRopeVisibility", 1.0f);
    }

    // Glow
    if (GlowMasterMaterial)
    {
        GlowMID = UMaterialInstanceDynamic::Create(
            GlowMasterMaterial, this, FName("GlowMID"));

        GlowMID->SetVectorParameterValue("GlowColor",
            FLinearColor(1.0f, 0.95f, 0.85f, 1.0f));
        GlowMID->SetScalarParameterValue("GlowIntensity", 10.0f);
        GlowMID->SetScalarParameterValue("GlowFalloff", 3.0f);
        GlowMID->SetScalarParameterValue("GlowSize", 2.0f);
    }
}

// =============================================================================
// AssignMaterialsToMeshes
// =============================================================================
void USunMaterialManager::AssignMaterialsToMeshes()
{
    // Фотосфера (ProceduralMeshComponent или StaticMeshComponent, index 0)
    if (PhotosphereMeshComponent && PhotosphereMID)
    {
        PhotosphereMeshComponent->SetMaterial(0, PhotosphereMID);
    }

    // Хромосфера (чуть большая сфера, index 0)
    if (ChromosphereMeshComponent && ChromosphereMID)
    {
        ChromosphereMeshComponent->SetMaterial(0, ChromosphereMID);
    }

    // Корона (ещё большая сфера, index 0)
    if (CoronaMeshComponent && CoronaMID)
    {
        CoronaMeshComponent->SetMaterial(0, CoronaMID);
    }

    // Glow (Billboard или самая большая сфера)
    if (GlowMeshComponent && GlowMID)
    {
        GlowMeshComponent->SetMaterial(0, GlowMID);
    }
}

// =============================================================================
// CreateNiagaraSystems
// =============================================================================
void USunMaterialManager::CreateNiagaraSystems()
{
    // Solar Wind
    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> SolarWindSystem(
        TEXT("/RealisticSun/Niagara/NS_SolarWind"));

    if (SolarWindSystem.Succeeded())
    {
        SolarWindNiagara = NewObject<UNiagaraComponent>(GetOwner());
        SolarWindNiagara->SetAsset(SolarWindSystem.Object);
        SolarWindNiagara->RegisterComponent();
        SolarWindNiagara->AttachToComponent(
            GetOwner()->GetRootComponent(),
            FAttachmentTransformRules::KeepRelativeTransform);

        // Передать параметры
        SolarWindNiagara->SetVariableFloat("SunRadius", Configuration.SunRadius);
        SolarWindNiagara->SetVariableFloat("WindSpeed", Configuration.SolarWind.Speed);
        SolarWindNiagara->SetVariableFloat("ParticleDensity", Configuration.SolarWind.Density);
    }

    // CME (неактивный по умолчанию)
    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> CMESystem(
        TEXT("/RealisticSun/Niagara/NS_CME_Particles"));

    if (CMESystem.Succeeded())
    {
        CMENiagara = NewObject<UNiagaraComponent>(GetOwner());
        CMENiagara->SetAsset(CMESystem.Object);
        CMENiagara->RegisterComponent();
        CMENiagara->AttachToComponent(
            GetOwner()->GetRootComponent(),
            FAttachmentTransformRules::KeepRelativeTransform);
        CMENiagara->Deactivate(); // Ждёт триггера
    }
}

// =============================================================================
// TickComponent — обновление всех MID каждый кадр
// =============================================================================
void USunMaterialManager::TickComponent(float DeltaTime,
    ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    AccumulatedTime += DeltaTime * TimeScale;
    CurrentRotationAngle += DeltaTime * Configuration.RotationSpeed;

    // === Обновление всех MID ===
    UpdatePhotosphereMaterial(DeltaTime);
    UpdateChromosphereMaterial(DeltaTime);
    UpdateCoronaMaterial(DeltaTime);
    UpdateProminencesMaterial(DeltaTime);
    UpdateFlareMaterial(DeltaTime);
    UpdateCMEMaterial(DeltaTime);
    UpdateGlowMaterial(DeltaTime);

    // === MPC для пост-процессов ===
    UpdateMaterialParameterCollection();
}

void USunMaterialManager::UpdatePhotosphereMaterial(float DeltaTime)
{
    if (!PhotosphereMID) return;

    PhotosphereMID->SetScalarParameterValue("Temperature", Configuration.Temperature);
    PhotosphereMID->SetScalarParameterValue("SolarActivity", Configuration.SolarActivity);
    PhotosphereMID->SetScalarParameterValue("SunspotCount",
        Configuration.Photosphere.SunspotCount * Configuration.SolarActivity * 2.0f);

    // Передаём позицию Солнца
    FVector Loc = GetOwner()->GetActorLocation();
    PhotosphereMID->SetVectorParameterValue("SunCenter",
        FLinearColor(Loc.X, Loc.Y, Loc.Z, 0));
}

void USunMaterialManager::UpdateChromosphereMaterial(float DeltaTime)
{
    if (!ChromosphereMID) return;
    ChromosphereMID->SetScalarParameterValue("Temperature", Configuration.Temperature);
}

void USunMaterialManager::UpdateCoronaMaterial(float DeltaTime)
{
    if (!CoronaMID) return;

    CoronaMID->SetScalarParameterValue("CoronaSize", Configuration.Corona.Size);
    CoronaMID->SetScalarParameterValue("CoronaIntensity", Configuration.Corona.Intensity);
    CoronaMID->SetScalarParameterValue("SolarActivity", Configuration.SolarActivity);
    CoronaMID->SetScalarParameterValue("StreamerCount", Configuration.Corona.StreamerCount);

    // Радиус для шейдера
    CoronaMID->SetScalarParameterValue("SunRadius",
        Configuration.SunRadius * GetOwner()->GetActorScale3D().X);

    FVector Loc = GetOwner()->GetActorLocation();
    CoronaMID->SetVectorParameterValue("SunCenter",
        FLinearColor(Loc.X, Loc.Y, Loc.Z, 0));
}

void USunMaterialManager::UpdateProminencesMaterial(float DeltaTime)
{
    if (!ProminenceMID) return;
    // Протуберанцы обновляются через API (LifePhase и т.д.)
}

void USunMaterialManager::UpdateFlareMaterial(float DeltaTime)
{
    if (!FlareMID) return;

    // Обновляем фазу активной вспышки
    if (bFlareActive)
    {
        FlareCurrentPhase += DeltaTime * FlareSpeed;

        if (FlareCurrentPhase >= 1.0f)
        {
            bFlareActive = false;
            FlareCurrentPhase = 0.0f;
        }

        FlareMID->SetScalarParameterValue("FlarePhase", FlareCurrentPhase);
        FlareMID->SetVectorParameterValue("FlarePosition",
            FLinearColor(FlareUVPosition.X, FlareUVPosition.Y, 0, 0));
    }
}

void USunMaterialManager::UpdateCMEMaterial(float DeltaTime)
{
    if (!CMEMID) return;

    if (bCMEActive)
    {
        CMECurrentPhase += DeltaTime * CMESpeed;

        if (CMECurrentPhase >= 1.0f)
        {
            bCMEActive = false;
            CMECurrentPhase = 0.0f;
        }

        CMEMID->SetScalarParameterValue("CMEPhase", CMECurrentPhase);
        CMEMID->SetVectorParameterValue("CMEDirection",
            FLinearColor(CMEDirection.X, CMEDirection.Y, CMEDirection.Z, 0));
    }
}

void USunMaterialManager::UpdateGlowMaterial(float DeltaTime)
{
    if (!GlowMID) return;
    GlowMID->SetScalarParameterValue("Temperature", Configuration.Temperature);
}

// =============================================================================
// UpdateMaterialParameterCollection — синхронизация MPC
// =============================================================================
void USunMaterialManager::UpdateMaterialParameterCollection()
{
    if (!SunMPC || !GetWorld()) return;

    UKismetMaterialLibrary::SetScalarParameterValue(
        GetWorld(), SunMPC, "Sun_Temperature", Configuration.Temperature);
    UKismetMaterialLibrary::SetScalarParameterValue(
        GetWorld(), SunMPC, "Sun_Activity", Configuration.SolarActivity);
    UKismetMaterialLibrary::SetScalarParameterValue(
        GetWorld(), SunMPC, "Sun_Time", AccumulatedTime);
    UKismetMaterialLibrary::SetScalarParameterValue(
        GetWorld(), SunMPC, "Sun_Radius", Configuration.SunRadius);
    UKismetMaterialLibrary::SetScalarParameterValue(
        GetWorld(), SunMPC, "Sun_GranulationScale", Configuration.Photosphere.GranulationScale);
    UKismetMaterialLibrary::SetScalarParameterValue(
        GetWorld(), SunMPC, "Sun_CoronaIntensity", Configuration.Corona.Intensity);
    UKismetMaterialLibrary::SetScalarParameterValue(
        GetWorld(), SunMPC, "Sun_EmissiveMultiplier", Configuration.EmissiveIntensity);
    UKismetMaterialLibrary::SetScalarParameterValue(
        GetWorld(), SunMPC, "Sun_RotationAngle", CurrentRotationAngle);

    FVector Loc = GetOwner()->GetActorLocation();
    UKismetMaterialLibrary::SetVectorParameterValue(
        GetWorld(), SunMPC, "Sun_WorldPosition",
        FLinearColor(Loc.X, Loc.Y, Loc.Z, 0));

    FLinearColor BBColor = CalculateBlackbodyColor(Configuration.Temperature);
    UKismetMaterialLibrary::SetVectorParameterValue(
        GetWorld(), SunMPC, "Sun_BaseColor", BBColor);
}

// =============================================================================
// API: Температура
// =============================================================================
void USunMaterialManager::SetTemperature(float NewTemp)
{
    Configuration.Temperature = FMath::Clamp(NewTemp, 2000.0f, 50000.0f);

    if (PhotosphereMID)
        PhotosphereMID->SetScalarParameterValue("Temperature", Configuration.Temperature);
    if (ChromosphereMID)
        ChromosphereMID->SetScalarParameterValue("Temperature", Configuration.Temperature);
    if (GlowMID)
        GlowMID->SetScalarParameterValue("Temperature", Configuration.Temperature);

    // Обновить DirectionalLight цвет
    UpdateLightColor();

    OnTemperatureChanged.Broadcast(Configuration.Temperature);
}

// =============================================================================
// API: Солнечная активность
// =============================================================================
void USunMaterialManager::SetSolarActivity(float Activity)
{
    Configuration.SolarActivity = FMath::Clamp(Activity, 0.0f, 1.0f);

    if (PhotosphereMID)
    {
        PhotosphereMID->SetScalarParameterValue("SolarActivity", Configuration.SolarActivity);
        PhotosphereMID->SetScalarParameterValue("SunspotCount",
            Configuration.Photosphere.SunspotCount * Configuration.SolarActivity * 2.0f);
    }
    if (CoronaMID)
        CoronaMID->SetScalarParameterValue("SolarActivity", Configuration.SolarActivity);

    OnActivityChanged.Broadcast(Configuration.SolarActivity);
}

// =============================================================================
// API: Корона
// =============================================================================
void USunMaterialManager::SetCoronaParameters(float Size, float Intensity, int32 Streamers)
{
    Configuration.Corona.Size = FMath::Clamp(Size, 1.0f, 10.0f);
    Configuration.Corona.Intensity = FMath::Clamp(Intensity, 0.0f, 50.0f);
    Configuration.Corona.StreamerCount = FMath::Clamp(Streamers, 0, 12);

    if (CoronaMID)
    {
        CoronaMID->SetScalarParameterValue("CoronaSize", Configuration.Corona.Size);
        CoronaMID->SetScalarParameterValue("CoronaIntensity", Configuration.Corona.Intensity);
        CoronaMID->SetScalarParameterValue("StreamerCount", (float)Configuration.Corona.StreamerCount);
    }
}

// =============================================================================
// API: Триггер вспышки
// =============================================================================
void USunMaterialManager::TriggerFlare(FVector2D Position, float Intensity, float Duration)
{
    bFlareActive = true;
    FlareCurrentPhase = 0.001f; // Начало
    FlareUVPosition = Position;
    FlareSpeed = 1.0f / FMath::Max(Duration, 0.1f);

    if (FlareMID)
    {
        FlareMID->SetScalarParameterValue("FlareIntensity", Intensity);
        FlareMID->SetScalarParameterValue("FlareSize", 0.03f + 0.02f * (Intensity / 100.0f));
    }

    // Сделать флэш-меш видимым
    if (FlareMeshComponent)
        FlareMeshComponent->SetVisibility(true);

    OnFlareTriggered.Broadcast(Position, Intensity);
}

// =============================================================================
// API: Триггер CME
// =============================================================================
void USunMaterialManager::TriggerCME(FVector Direction, float Speed, float Spread)
{
    bCMEActive = true;
    CMECurrentPhase = 0.001f;
    CMEDirection = Direction.GetSafeNormal();
    CMESpeed = Speed;

    if (CMEMID)
    {
        CMEMID->SetScalarParameterValue("CMESpeed", Speed);
        CMEMID->SetScalarParameterValue("CMESpread", Spread);
        CMEMID->SetVectorParameterValue("CMEDirection",
            FLinearColor(CMEDirection.X, CMEDirection.Y, CMEDirection.Z, 0));
    }

    // Активировать Niagara CME частицы
    if (CMENiagara)
    {
        CMENiagara->Activate(true);
        CMENiagara->SetVariableVec3("CMEDirection", CMEDirection);
        CMENiagara->SetVariableFloat("CMESpeed", Speed);
    }

    OnCMETriggered.Broadcast(CMEDirection, Speed);
}

// =============================================================================
// API: Пресеты
// =============================================================================
void USunMaterialManager::ApplyPreset(ESunPreset Preset)
{
    switch (Preset)
    {
    case ESunPreset::CalmSun:
        SetTemperature(5778.0f);
        SetSolarActivity(0.1f);
        SetCoronaParameters(2.0f, 5.0f, 2);
        break;

    case ESunPreset::ActiveSun:
        SetTemperature(5778.0f);
        SetSolarActivity(0.9f);
        SetCoronaParameters(4.0f, 12.0f, 6);
        break;

    case ESunPreset::SolarMaximum:
        SetTemperature(5800.0f);
        SetSolarActivity(1.0f);
        SetCoronaParameters(5.0f, 15.0f, 8);
        // Автоматические вспышки
        GetWorld()->GetTimerManager().SetTimer(
            AutoFlareTimer, this,
            &USunMaterialManager::AutoTriggerFlare, 5.0f, true);
        break;

    case ESunPreset::RedDwarf:
        SetTemperature(3200.0f);
        SetSolarActivity(0.7f);
        SetCoronaParameters(1.5f, 3.0f, 1);
        if (PhotosphereMID)
            PhotosphereMID->SetScalarParameterValue("EmissiveIntensity", 15.0f);
        break;

    case ESunPreset::BlueGiant:
        SetTemperature(25000.0f);
        SetSolarActivity(0.3f);
        SetCoronaParameters(6.0f, 20.0f, 4);
        if (PhotosphereMID)
            PhotosphereMID->SetScalarParameterValue("EmissiveIntensity", 150.0f);
        break;

    case ESunPreset::RedGiant:
        SetTemperature(3500.0f);
        SetSolarActivity(0.2f);
        SetCoronaParameters(8.0f, 4.0f, 2);
        if (PhotosphereMID)
        {
            PhotosphereMID->SetScalarParameterValue("EmissiveIntensity", 30.0f);
            PhotosphereMID->SetScalarParameterValue("GranulationScale", 15.0f);
        }
        // Увеличенный масштаб актора для красного гиганта
        GetOwner()->SetActorScale3D(FVector(5.0f));
        break;
    }

    CurrentPreset = Preset;
    OnPresetApplied.Broadcast(Preset);
}

// =============================================================================
// API: Debug visualization
// =============================================================================
void USunMaterialManager::SetDebugVisualization(int32 Mode)
{
    if (PhotosphereMID)
    {
        // Static Switch нельзя менять в runtime,
        // поэтому используем Scalar + Branch в шейдере
        PhotosphereMID->SetScalarParameterValue("DebugMode", (float)Mode);
    }
}

// =============================================================================
// AutoTriggerFlare — для пресета SolarMaximum
// =============================================================================
void USunMaterialManager::AutoTriggerFlare()
{
    FVector2D RandomPos(FMath::FRand(), 0.3f + FMath::FRand() * 0.4f);
    float RandomIntensity = 50.0f + FMath::FRand() * 100.0f;
    TriggerFlare(RandomPos, RandomIntensity, 3.0f + FMath::FRand() * 5.0f);
}

// =============================================================================
// UpdateMaterialLOD
// =============================================================================
void USunMaterialManager::UpdateMaterialLOD(float DistanceToCamera)
{
    // Переключение Material Instance при изменении LOD
    if (DistanceToCamera > LODDistance_Far)
    {
        if (CurrentLOD != 0)
        {
            if (PhotosphereMID_Low)
                PhotosphereMeshComponent->SetMaterial(0, PhotosphereMID_Low);
            if (CoronaMeshComponent)
                CoronaMeshComponent->SetVisibility(false); // Скрыть корону
            CurrentLOD = 0;
        }
    }
    else if (DistanceToCamera > LODDistance_Medium)
    {
        if (CurrentLOD != 1)
        {
            if (PhotosphereMID_Medium)
                PhotosphereMeshComponent->SetMaterial(0, PhotosphereMID_Medium);
            if (CoronaMeshComponent)
            {
                CoronaMeshComponent->SetVisibility(true);
                if (CoronaMID_Medium)
                    CoronaMeshComponent->SetMaterial(0, CoronaMID_Medium);
            }
            CurrentLOD = 1;
        }
    }
    else
    {
        if (CurrentLOD != 2)
        {
            PhotosphereMeshComponent->SetMaterial(0, PhotosphereMID);
            if (CoronaMeshComponent)
            {
                CoronaMeshComponent->SetVisibility(true);
                CoronaMeshComponent->SetMaterial(0, CoronaMID);
            }
            CurrentLOD = 2;
        }
    }
}

// =============================================================================
// UpdateLightColor
// =============================================================================
void USunMaterialManager::UpdateLightColor()
{
    // Подкласс может переопределить для обновления DirectionalLight
}

// =============================================================================
// CalculateBlackbodyColor (CPU)
// =============================================================================
FLinearColor USunMaterialManager::CalculateBlackbodyColor(float Temperature)
{
    return FSunTextureGenerator::BlackbodyToColor(Temperature);
}
