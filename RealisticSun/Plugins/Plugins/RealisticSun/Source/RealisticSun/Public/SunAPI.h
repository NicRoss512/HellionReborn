#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SunActor.h"
#include "SunDataTypes.h"
#include "SunAPI.generated.h"

/**
 * USunAPI — статическая библиотека функций для управления Солнцем
 * из любого места в коде проекта.
 *
 * Пример использования:
 *   USunAPI::SetTemperature(GetWorld(), 6500.0f);
 *   USunAPI::TriggerFlare(GetWorld());
 *   USunAPI::SetPreset(GetWorld(), ESunSpectralClass::M_RedDwarf);
 */
UCLASS()
class REALISTICSUN_API USunAPI : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:

    // ============================================================
    // Поиск солнца в мире
    // ============================================================

    /** Найти первый SunActor в текущем мире */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static ASunActor* FindSunActor(const UObject* WorldContextObject);

    /** Найти SunComponent в текущем мире */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static USunComponent* FindSunComponent(const UObject* WorldContextObject);

    // ============================================================
    // Быстрый доступ к параметрам
    // ============================================================

    /** Установить температуру */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void SetTemperature(const UObject* WorldContextObject, float TemperatureK);

    /** Установить уровень активности */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void SetActivity(const UObject* WorldContextObject, float ActivityLevel);

    /** Установить спектральный класс */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void SetPreset(const UObject* WorldContextObject, ESunSpectralClass SpectralClass);

    /** Запустить вспышку */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void TriggerFlare(const UObject* WorldContextObject, uint8 FlareClass = 2);

    /** Запустить CME */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void TriggerCME(const UObject* WorldContextObject,
                            FVector Direction = FVector::ForwardVector,
                            float Speed = 1500.0f);

    /** Добавить солнечное пятно */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static int32 AddSunspot(const UObject* WorldContextObject, FSunspot Sunspot);

    /** Добавить протуберанец */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static int32 AddProminence(const UObject* WorldContextObject, FSunProminence Prominence);

    /** Пауза */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void SetPaused(const UObject* WorldContextObject, bool bPaused);

    /** Масштаб времени */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void SetTimeScale(const UObject* WorldContextObject, float Scale);

    /** Установить интенсивность короны */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void SetCoronaIntensity(const UObject* WorldContextObject, float Intensity);

    /** Установить размер короны */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void SetCoronaSize(const UObject* WorldContextObject, float Size);

    /** Включить/выключить солнечный ветер */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void SetSolarWind(const UObject* WorldContextObject, bool bEnabled);

    /** Сброс к стандартному Солнцу */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void ResetSun(const UObject* WorldContextObject);

    /** Установить полную конфигурацию */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static void SetFullConfiguration(const UObject* WorldContextObject,
                                      const FSunConfiguration& Config);

    // ============================================================
    // Спавн Солнца программно
    // ============================================================

    /** Создать солнце в мире программно */
    UFUNCTION(Category = "SunAPI", meta = (WorldContext = "WorldContextObject"))
    static ASunActor* SpawnSun(const UObject* WorldContextObject,
                                FVector Location = FVector::ZeroVector,
                                FRotator Rotation = FRotator::ZeroRotator,
                                const FSunConfiguration& Config = FSunConfiguration());
};
