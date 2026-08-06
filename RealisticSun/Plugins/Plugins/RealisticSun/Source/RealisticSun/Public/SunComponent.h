#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "ProceduralMeshComponent.h"
#include "SunDataTypes.h"
#include "SunShaderParameters.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "NiagaraComponent.h"
#include "SunComponent.generated.h"

UCLASS(ClassGroup=(Rendering), meta=(BlueprintSpawnableComponent))
class REALISTICSUN_API USunComponent : public USceneComponent
{
    GENERATED_BODY()

public:
    USunComponent();

    // ============================================================
    // Lifecycle
    // ============================================================
    virtual void OnRegister() override;
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
                               FActorComponentTickFunction* ThisTickFunction) override;
    virtual void OnUnregister() override;

    // ============================================================
    // Конфигурация
    // ============================================================

    /** Основная конфигурация солнца */
    UPROPERTY(EditAnywhere, Category = "Sun|Configuration")
    FSunConfiguration Config;

    // ============================================================
    // API: Параметры фотосферы
    // ============================================================

    /** Установить температуру поверхности */
    UFUNCTION(Category = "Sun|Photosphere")
    void SetSurfaceTemperature(float TemperatureKelvin);

    /** Получить текущую температуру */
    UFUNCTION(Category = "Sun|Photosphere")
    float GetSurfaceTemperature() const { return Config.Photosphere.Temperature; }

    /** Установить интенсивность грануляции */
    UFUNCTION(Category = "Sun|Photosphere")
    void SetGranulationIntensity(float Intensity);

    /** Установить масштаб гранул */
    UFUNCTION(Category = "Sun|Photosphere")
    void SetGranulationScale(float Scale);

    /** Установить коэффициент потемнения к краю */
    UFUNCTION(Category = "Sun|Photosphere")
    void SetLimbDarkening(float Coefficient);

    /** Установить интенсивность излучения */
    UFUNCTION(Category = "Sun|Photosphere")
    void SetEmissiveIntensity(float Intensity);

    // ============================================================
    // API: Солнечные пятна
    // ============================================================

    /** Добавить солнечное пятно. Возвращает индекс. */
    UFUNCTION(Category = "Sun|Sunspots")
    int32 AddSunspot(const FSunspot& Sunspot);

    /** Удалить пятно по индексу */
    UFUNCTION(Category = "Sun|Sunspots")
    void RemoveSunspot(int32 Index);

    /** Удалить все пятна */
    UFUNCTION(Category = "Sun|Sunspots")
    void ClearAllSunspots();

    /** Получить текущее количество пятен */
    UFUNCTION(Category = "Sun|Sunspots")
    int32 GetSunspotCount() const { return Sunspots.Num(); }

    /** Автоматическая генерация пятен по уровню активности */
    UFUNCTION(Category = "Sun|Sunspots")
    void GenerateSunspotsFromActivity(float Activity, int32 MaxSpots = 16);

    // ============================================================
    // API: Корона
    // ============================================================

    /** Установить параметры короны */
    UFUNCTION(Category = "Sun|Corona")
    void SetCoronaParameters(const FCoronaParameters& Params);

    /** Установить интенсивность короны */
    UFUNCTION(Category = "Sun|Corona")
    void SetCoronaIntensity(float Intensity);

    /** Установить размер короны */
    UFUNCTION(Category = "Sun|Corona")
    void SetCoronaSize(float Size);

    // ============================================================
    // API: Протуберанцы
    // ============================================================

    /** Добавить протуберанец */
    UFUNCTION(Category = "Sun|Prominences")
    int32 AddProminence(const FSunProminence& Prominence);

    /** Удалить протуберанец */
    UFUNCTION(Category = "Sun|Prominences")
    void RemoveProminence(int32 Index);

    /** Очистить все протуберанцы */
    UFUNCTION(Category = "Sun|Prominences")
    void ClearAllProminences();

    // ============================================================
    // API: Вспышки
    // ============================================================

    /** Запустить солнечную вспышку */
    UFUNCTION(Category = "Sun|Flares")
    void TriggerFlare(const FSunFlareEvent& FlareEvent);

    /** Запустить случайную вспышку */
    UFUNCTION(Category = "Sun|Flares")
    void TriggerRandomFlare(uint8 FlareClass = 2);

    // ============================================================
    // API: CME (Корональный выброс массы)
    // ============================================================

    /** Запустить CME */
    UFUNCTION(Category = "Sun|CME")
    void TriggerCME(const FSunCMEEvent& CMEEvent);

    /** Запустить CME в заданном направлении */
    UFUNCTION(Category = "Sun|CME")
    void TriggerCMEInDirection(FVector Direction, float Speed = 1500.0f, float AngularWidth = 60.0f);

    // ============================================================
    // API: Солнечный ветер
    // ============================================================

    /** Установить параметры солнечного ветра */
    UFUNCTION(Category = "Sun|SolarWind")
    void SetSolarWindParameters(const FSolarWindParameters& Params);

    /** Включить/выключить солнечный ветер */
    UFUNCTION(Category = "Sun|SolarWind")
    void SetSolarWindEnabled(bool bEnabled);

    // ============================================================
    // API: Глобальное управление
    // ============================================================

    /** Установить уровень активности (0-1) */
    UFUNCTION(Category = "Sun|Global")
    void SetActivityLevel(float Level);

    /** Установить фазу активности */
    UFUNCTION(Category = "Sun|Global")
    void SetActivityPhase(ESunActivityPhase Phase);

    /** Установить спектральный класс (автоматически меняет температуру и цвет) */
    UFUNCTION(Category = "Sun|Global")
    void SetSpectralClass(ESunSpectralClass SpectralClass);

    /** Установить радиус */
    UFUNCTION(Category = "Sun|Global")
    void SetRadius(float NewRadius);

    /** Установить масштаб времени */
    UFUNCTION(Category = "Sun|Global")
    void SetTimeScale(float Scale);

    /** Пауза/возобновление симуляции */
    UFUNCTION(Category = "Sun|Global")
    void SetPaused(bool bPause);

    /** Сброс к значениям по умолчанию (наше Солнце) */
    UFUNCTION(Category = "Sun|Global")
    void ResetToDefaults();

    /** Применить пресет */
    UFUNCTION(Category = "Sun|Global")
    void ApplyPreset(ESunSpectralClass Preset);

    // ============================================================
    // API: Конфигурация целиком
    // ============================================================

    /** Получить текущую конфигурацию */
    UFUNCTION(Category = "Sun|Config")
    FSunConfiguration GetConfiguration() const { return Config; }

    /** Установить конфигурацию целиком */
    UFUNCTION(Category = "Sun|Config")
    void SetConfiguration(const FSunConfiguration& NewConfig);

    // ============================================================
    // Делегаты (события)
    // ============================================================

    UPROPERTY(Category = "Sun|Events")
    FOnSolarFlare OnSolarFlare;

    UPROPERTY(Category = "Sun|Events")
    FOnCME OnCME;

    UPROPERTY(Category = "Sun|Events")
    FOnSunspotCreated OnSunspotCreated;

    UPROPERTY(Category = "Sun|Events")
    FOnSunspotDestroyed OnSunspotDestroyed;

    UPROPERTY(Category = "Sun|Events")
    FOnActivityChanged OnActivityChanged;

protected:
    // ============================================================
    // Внутренние компоненты
    // ============================================================

    /** Меш фотосферы */
    UPROPERTY()
    TObjectPtr<UProceduralMeshComponent> PhotosphereMesh;

    /** Меш короны (полупрозрачная оболочка) */
    UPROPERTY()
    TObjectPtr<UProceduralMeshComponent> CoronaMesh;

    /** Меш хромосферы */
    UPROPERTY()
    TObjectPtr<UProceduralMeshComponent> ChromosphereMesh;

    /** Niagara компонент для солнечного ветра */
    UPROPERTY()
    TObjectPtr<UNiagaraComponent> SolarWindNiagara;

    /** Niagara компонент для CME */
    UPROPERTY()
    TObjectPtr<UNiagaraComponent> CMENiagara;

    /** Динамические материалы */
    UPROPERTY()
    TObjectPtr<UMaterialInstanceDynamic> PhotosphereMID;

    UPROPERTY()
    TObjectPtr<UMaterialInstanceDynamic> CoronaMID;

    UPROPERTY()
    TObjectPtr<UMaterialInstanceDynamic> ChromosphereMID;

    // ============================================================
    // Данные симуляции
    // ============================================================

    /** Массив солнечных пятен */
    TArray<FSunspot> Sunspots;

    /** Массив протуберанцев */
    TArray<FSunProminence> Prominences;

    /** Массив активных вспышек */
    TArray<FSunFlareEvent> ActiveFlares;

    /** Массив активных CME */
    TArray<FSunCMEEvent> ActiveCMEs;

    /** Накопленное время */
    float AccumulatedTime = 0.0f;

    /** Текущий угол вращения */
    float CurrentRotationAngle = 0.0f;

    /** Пауза */
    bool bIsPaused = false;

    // ============================================================
    // Внутренние методы
    // ============================================================

    /** Генерация сферического меша с заданной тесселяцией */
    void GenerateSphereMesh(UProceduralMeshComponent* MeshComp,
                            float Radius, int32 Segments, int32 Rings);

    /** Создание меша короны (увеличенная сфера с альфой) */
    void GenerateCoronaMesh(float InnerRadius, float OuterRadius,
                            int32 Segments, int32 Rings);

    /** Создание и настройка материалов */
    void InitializeMaterials();

    /** Обновление Uniform Buffer */
    void UpdateShaderParameters(float DeltaTime);

    /** Обновление солнечных пятен (возраст, удаление старых) */
    void UpdateSunspots(float DeltaTime);

    /** Обновление протуберанцев */
    void UpdateProminences(float DeltaTime);

    /** Обновление вспышек */
    void UpdateFlares(float DeltaTime);

    /** Обновление CME */
    void UpdateCMEs(float DeltaTime);

    /** Обновление солнечного ветра */
    void UpdateSolarWind(float DeltaTime);

    /** Обновление вращения */
    void UpdateRotation(float DeltaTime);

    /** Передача параметров в материалы */
    void PushParametersToMaterials();

    /** Конвертация температуры в цвет (Planck blackbody) */
    FLinearColor TemperatureToColor(float TemperatureK) const;

    /** Генерация случайной позиции на поверхности с учётом зоны активности */
    FVector2D GenerateRandomSunspotPosition() const;
};
