// =============================================================================
// SunMaterialManager.h — Управление всеми материалами Солнца
// Создание MID, обновление параметров, MPC, Niagara интеграция
// =============================================================================

#pragma once

#include "CoreMinimal.h"
#include "SunDataTypes.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialParameterCollection.h"
#include "NiagaraComponent.h"
#include "SunMaterialManager.generated.h"

/**
 * Enum пресетов Солнца
 */
UENUM(BlueprintType)
enum class ESunPreset : uint8
{
    CalmSun        UMETA(DisplayName = "Calm Sun"),
    ActiveSun      UMETA(DisplayName = "Active Sun"),
    SolarMaximum   UMETA(DisplayName = "Solar Maximum"),
    RedDwarf       UMETA(DisplayName = "Red Dwarf"),
    BlueGiant      UMETA(DisplayName = "Blue Giant"),
    RedGiant       UMETA(DisplayName = "Red Giant"),
};

/**
 * Управление всеми материалами солнечного плагина.
 * Создаёт MID, обновляет параметры каждый кадр,
 * синхронизирует MPC и Niagara.
 */
UCLASS(ClassGroup=(RealisticSun), meta=(BlueprintSpawnableComponent))
class REALISTICSUN_API USunMaterialManager : public UActorComponent
{
    GENERATED_BODY()

public:
    USunMaterialManager();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* ThisTickFunction) override;

    // === Мастер-материалы (загружаются из Content) ===
    UPROPERTY()
    UMaterialInterface* PhotosphereMasterMaterial;
    UPROPERTY()
    UMaterialInterface* ChromosphereMasterMaterial;
    UPROPERTY()
    UMaterialInterface* CoronaMasterMaterial;
    UPROPERTY()
    UMaterialInterface* ProminenceMasterMaterial;
    UPROPERTY()
    UMaterialInterface* FlareMasterMaterial;
    UPROPERTY()
    UMaterialInterface* CMEMasterMaterial;
    UPROPERTY()
    UMaterialInterface* GlowMasterMaterial;

    // === Dynamic Material Instances ===
    UPROPERTY()
    UMaterialInstanceDynamic* PhotosphereMID;
    UPROPERTY()
    UMaterialInstanceDynamic* ChromosphereMID;
    UPROPERTY()
    UMaterialInstanceDynamic* CoronaMID;
    UPROPERTY()
    UMaterialInstanceDynamic* ProminenceMID;
    UPROPERTY()
    UMaterialInstanceDynamic* FlareMID;
    UPROPERTY()
    UMaterialInstanceDynamic* CMEMID;
    UPROPERTY()
    UMaterialInstanceDynamic* GlowMID;

    // === Material Parameter Collection ===
    UPROPERTY()
    UMaterialParameterCollection* SunMPC;

    // === Niagara ===
    UPROPERTY(VisibleAnywhere)
    UNiagaraComponent* SolarWindNiagara;
    UPROPERTY(VisibleAnywhere)
    UNiagaraComponent* CMENiagara;

    // === Mesh Components (назначаются извне) ===
    UPROPERTY()
    UMeshComponent* PhotosphereMeshComponent;
    UPROPERTY()
    UMeshComponent* ChromosphereMeshComponent;
    UPROPERTY()
    UMeshComponent* CoronaMeshComponent;
    UPROPERTY()
    UMeshComponent* GlowMeshComponent;
    UPROPERTY()
    UMeshComponent* FlareMeshComponent;

    // === API ===
    UFUNCTION(BlueprintCallable, Category = "Sun|Materials")
    void SetTemperature(float NewTemp);

    UFUNCTION(BlueprintCallable, Category = "Sun|Materials")
    void SetSolarActivity(float Activity);

    UFUNCTION(BlueprintCallable, Category = "Sun|Materials")
    void SetCoronaParameters(float Size, float Intensity, int32 Streamers);

    UFUNCTION(BlueprintCallable, Category = "Sun|Materials")
    void TriggerFlare(FVector2D Position, float Intensity, float Duration);

    UFUNCTION(BlueprintCallable, Category = "Sun|Materials")
    void TriggerCME(FVector Direction, float Speed, float Spread);

    UFUNCTION(BlueprintCallable, Category = "Sun|Materials")
    void ApplyPreset(ESunPreset Preset);

    UFUNCTION(BlueprintCallable, Category = "Sun|Debug")
    void SetDebugVisualization(int32 Mode);

    // === Делегаты ===
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTemperatureChanged, float, Temperature);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActivityChanged, float, Activity);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnFlareTriggered, FVector2D, Position, float, Intensity);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCMETriggered, FVector, Direction, float, Speed);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPresetApplied, ESunPreset, Preset);

    UPROPERTY(BlueprintAssignable)
    FOnTemperatureChanged OnTemperatureChanged;
    UPROPERTY(BlueprintAssignable)
    FOnActivityChanged OnActivityChanged;
    UPROPERTY(BlueprintAssignable)
    FOnFlareTriggered OnFlareTriggered;
    UPROPERTY(BlueprintAssignable)
    FOnCMETriggered OnCMETriggered;
    UPROPERTY(BlueprintAssignable)
    FOnPresetApplied OnPresetApplied;

    // === Конфигурация ===
    UPROPERTY(EditAnywhere, Category = "Sun|Configuration")
    FSunConfiguration Configuration;

protected:
    void CreateDynamicMaterials();
    void AssignMaterialsToMeshes();
    void CreateNiagaraSystems();

    void UpdatePhotosphereMaterial(float DeltaTime);
    void UpdateChromosphereMaterial(float DeltaTime);
    void UpdateCoronaMaterial(float DeltaTime);
    void UpdateProminencesMaterial(float DeltaTime);
    void UpdateFlareMaterial(float DeltaTime);
    void UpdateCMEMaterial(float DeltaTime);
    void UpdateGlowMaterial(float DeltaTime);
    void UpdateMaterialParameterCollection();
    void UpdateMaterialLOD(float DistanceToCamera);
    void UpdateLightColor();

    void AutoTriggerFlare();

    // Internal state
    float AccumulatedTime = 0.0f;
    float TimeScale = 1.0f;
    float CurrentRotationAngle = 0.0f;

    bool bFlareActive = false;
    float FlareCurrentPhase = 0.0f;
    float FlareSpeed = 1.0f;
    FVector2D FlareUVPosition;

    bool bCMEActive = false;
    float CMECurrentPhase = 0.0f;
    float CMESpeed = 1.0f;
    FVector CMEDirection;

    ESunPreset CurrentPreset = ESunPreset::CalmSun;
    int32 CurrentLOD = 2;

    FTimerHandle AutoFlareTimer;

    // LOD distances
    float LODDistance_Medium = 50000.0f;
    float LODDistance_Far = 200000.0f;

    // LOD material instances
    UPROPERTY()
    UMaterialInstanceDynamic* PhotosphereMID_Low;
    UPROPERTY()
    UMaterialInstanceDynamic* PhotosphereMID_Medium;
    UPROPERTY()
    UMaterialInstanceDynamic* CoronaMID_Medium;

    FLinearColor CalculateBlackbodyColor(float Temperature);
};
