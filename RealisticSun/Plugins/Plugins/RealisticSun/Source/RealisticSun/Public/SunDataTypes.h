#pragma once

#include "CoreMinimal.h"
#include "SunDataTypes.generated.h"

// ============================================================
// Спектральный класс звезды
// ============================================================
UENUM(BlueprintType)
enum class ESunSpectralClass : uint8
{
    O_BlueSupergiant    UMETA(DisplayName = "O - Blue Supergiant"),
    B_BlueGiant         UMETA(DisplayName = "B - Blue Giant"),
    A_White             UMETA(DisplayName = "A - White"),
    F_YellowWhite       UMETA(DisplayName = "F - Yellow-White"),
    G_Yellow            UMETA(DisplayName = "G - Yellow (Sol)"),
    K_Orange            UMETA(DisplayName = "K - Orange Dwarf"),
    M_RedDwarf          UMETA(DisplayName = "M - Red Dwarf")
};

// ============================================================
// Фаза активности
// ============================================================
UENUM(BlueprintType)
enum class ESunActivityPhase : uint8
{
    SolarMinimum    UMETA(DisplayName = "Solar Minimum"),
    Rising          UMETA(DisplayName = "Rising Phase"),
    SolarMaximum    UMETA(DisplayName = "Solar Maximum"),
    Declining       UMETA(DisplayName = "Declining Phase"),
    Custom          UMETA(DisplayName = "Custom")
};

// ============================================================
// Структура: Солнечное пятно
// ============================================================
USTRUCT(BlueprintType)
struct REALISTICSUN_API FSunspot
{
    GENERATED_BODY()

    /** Позиция на сфере (latitude, longitude) в радианах */
    UPROPERTY(EditAnywhere, Category = "Sunspot")
    FVector2D SphericalPosition = FVector2D(0.0f, 0.0f);

    /** Радиус умбры (внутренняя тень) в долях радиуса солнца */
    UPROPERTY(EditAnywhere, Category = "Sunspot", meta = (ClampMin = "0.001", ClampMax = "0.15"))
    float UmbraRadius = 0.02f;

    /** Радиус пенумбры (внешняя полутень) */
    UPROPERTY(EditAnywhere, Category = "Sunspot", meta = (ClampMin = "0.005", ClampMax = "0.3"))
    float PenumbraRadius = 0.05f;

    /** Температура умбры в Кельвинах */
    UPROPERTY(EditAnywhere, Category = "Sunspot", meta = (ClampMin = "2500", ClampMax = "5000"))
    float UmbraTemperature = 3700.0f;

    /** Интенсивность магнитного поля (Гаусс) */
    UPROPERTY(EditAnywhere, Category = "Sunspot", meta = (ClampMin = "500", ClampMax = "6000"))
    float MagneticFieldStrength = 3000.0f;

    /** Время жизни (секунды симуляции) */
    UPROPERTY(EditAnywhere, Category = "Sunspot")
    float Lifetime = 120.0f;

    /** Текущий возраст */
    float CurrentAge = 0.0f;

    /** Активно ли пятно */
    bool bIsActive = true;
};

// ============================================================
// Структура: Протуберанец
// ============================================================
USTRUCT(BlueprintType)
struct REALISTICSUN_API FSunProminence
{
    GENERATED_BODY()

    /** Позиция на лимбе (угол в радианах) */
    UPROPERTY(EditAnywhere, Category = "Prominence")
    float LimbAngle = 0.0f;

    /** Высота протуберанца в долях радиуса */
    UPROPERTY(EditAnywhere, Category = "Prominence", meta = (ClampMin = "0.05", ClampMax = "2.0"))
    float Height = 0.3f;

    /** Ширина у основания */
    UPROPERTY(EditAnywhere, Category = "Prominence", meta = (ClampMin = "0.01", ClampMax = "0.5"))
    float BaseWidth = 0.08f;

    /** Тип: Loop (петля), Arch (арка), Erupting (извергающийся) */
    UPROPERTY(EditAnywhere, Category = "Prominence")
    uint8 Type = 0; // 0=Loop, 1=Arch, 2=Erupting

    /** Температура (K) */
    UPROPERTY(EditAnywhere, Category = "Prominence")
    float Temperature = 8000.0f;

    /** Скорость анимации */
    UPROPERTY(EditAnywhere, Category = "Prominence")
    float AnimationSpeed = 1.0f;

    float CurrentPhase = 0.0f;
    bool bIsActive = true;
};

// ============================================================
// Структура: Корональный выброс массы (CME)
// ============================================================
USTRUCT(BlueprintType)
struct REALISTICSUN_API FSunCMEEvent
{
    GENERATED_BODY()

    /** Направление выброса (нормализованный вектор) */
    UPROPERTY(EditAnywhere, Category = "CME")
    FVector Direction = FVector::ForwardVector;

    /** Скорость (км/с, масштабируется) */
    UPROPERTY(EditAnywhere, Category = "CME", meta = (ClampMin = "100", ClampMax = "3000"))
    float Speed = 1500.0f;

    /** Угловая ширина (градусы) */
    UPROPERTY(EditAnywhere, Category = "CME", meta = (ClampMin = "10", ClampMax = "360"))
    float AngularWidth = 60.0f;

    /** Масса (относительная) */
    UPROPERTY(EditAnywhere, Category = "CME", meta = (ClampMin = "0.1", ClampMax = "10.0"))
    float Mass = 1.0f;

    /** Количество частиц */
    UPROPERTY(EditAnywhere, Category = "CME", meta = (ClampMin = "100", ClampMax = "50000"))
    int32 ParticleCount = 5000;

    float ElapsedTime = 0.0f;
    bool bIsActive = false;
};

// ============================================================
// Структура: Солнечная вспышка
// ============================================================
USTRUCT(BlueprintType)
struct REALISTICSUN_API FSunFlareEvent
{
    GENERATED_BODY()

    /** Позиция на поверхности */
    UPROPERTY(EditAnywhere, Category = "Flare")
    FVector2D Position = FVector2D::ZeroVector;

    /** Класс вспышки: C, M, X */
    UPROPERTY(EditAnywhere, Category = "Flare")
    uint8 FlareClass = 2; // 0=C, 1=M, 2=X

    /** Интенсивность (1.0 - 9.9 внутри класса) */
    UPROPERTY(EditAnywhere, Category = "Flare", meta = (ClampMin = "1.0", ClampMax = "9.9"))
    float Intensity = 5.0f;

    /** Длительность (секунды) */
    UPROPERTY(EditAnywhere, Category = "Flare", meta = (ClampMin = "0.5", ClampMax = "30.0"))
    float Duration = 5.0f;

    float ElapsedTime = 0.0f;
    bool bIsActive = false;
};

// ============================================================
// Структура: Параметры короны
// ============================================================
USTRUCT(BlueprintType)
struct REALISTICSUN_API FCoronaParameters
{
    GENERATED_BODY()

    /** Базовая интенсивность свечения короны */
    UPROPERTY(EditAnywhere, Category = "Corona", meta = (ClampMin = "0.0", ClampMax = "10.0"))
    float Intensity = 1.5f;

    /** Размер короны (множитель радиуса) */
    UPROPERTY(EditAnywhere, Category = "Corona", meta = (ClampMin = "1.0", ClampMax = "5.0"))
    float Size = 2.5f;

    /** Температура короны (Кельвин) — обычно 1-3 млн K */
    UPROPERTY(EditAnywhere, Category = "Corona", meta = (ClampMin = "500000", ClampMax = "5000000"))
    float Temperature = 1500000.0f;

    /** Количество корональных стримеров */
    UPROPERTY(EditAnywhere, Category = "Corona", meta = (ClampMin = "0", ClampMax = "24"))
    int32 StreamerCount = 8;

    /** Длина стримеров */
    UPROPERTY(EditAnywhere, Category = "Corona", meta = (ClampMin = "0.5", ClampMax = "4.0"))
    float StreamerLength = 2.0f;

    /** Анимация магнитных петель */
    UPROPERTY(EditAnywhere, Category = "Corona")
    bool bAnimateLoops = true;

    /** Скорость анимации */
    UPROPERTY(EditAnywhere, Category = "Corona", meta = (ClampMin = "0.1", ClampMax = "5.0"))
    float AnimationSpeed = 1.0f;
};

// ============================================================
// Структура: Параметры фотосферы
// ============================================================
USTRUCT(BlueprintType)
struct REALISTICSUN_API FPhotosphereParameters
{
    GENERATED_BODY()

    /** Эффективная температура поверхности (K) */
    UPROPERTY(EditAnywhere, Category = "Photosphere", meta = (ClampMin = "2500", ClampMax = "50000"))
    float Temperature = 5778.0f;

    /** Интенсивность грануляции */
    UPROPERTY(EditAnywhere, Category = "Photosphere", meta = (ClampMin = "0.0", ClampMax = "2.0"))
    float GranulationIntensity = 1.0f;

    /** Масштаб гранул */
    UPROPERTY(EditAnywhere, Category = "Photosphere", meta = (ClampMin = "10.0", ClampMax = "200.0"))
    float GranulationScale = 60.0f;

    /** Скорость конвекции (анимация гранул) */
    UPROPERTY(EditAnywhere, Category = "Photosphere", meta = (ClampMin = "0.0", ClampMax = "5.0"))
    float ConvectionSpeed = 0.8f;

    /** Потемнение к краю (Limb Darkening coefficient) */
    UPROPERTY(EditAnywhere, Category = "Photosphere", meta = (ClampMin = "0.0", ClampMax = "2.0"))
    float LimbDarkeningCoeff = 0.6f;

    /** Интенсивность факелов (faculae) */
    UPROPERTY(EditAnywhere, Category = "Photosphere", meta = (ClampMin = "0.0", ClampMax = "3.0"))
    float FaculaeIntensity = 0.5f;

    /** Интенсивность свечения поверхности */
    UPROPERTY(EditAnywhere, Category = "Photosphere", meta = (ClampMin = "1.0", ClampMax = "100.0"))
    float EmissiveIntensity = 20.0f;
};

// ============================================================
// Структура: Параметры солнечного ветра
// ============================================================
USTRUCT(BlueprintType)
struct REALISTICSUN_API FSolarWindParameters
{
    GENERATED_BODY()

    /** Включить солнечный ветер */
    UPROPERTY(EditAnywhere, Category = "SolarWind")
    bool bEnabled = true;

    /** Количество частиц */
    UPROPERTY(EditAnywhere, Category = "SolarWind", meta = (ClampMin = "100", ClampMax = "100000"))
    int32 ParticleCount = 10000;

    /** Скорость (км/с, масштабируется визуально) */
    UPROPERTY(EditAnywhere, Category = "SolarWind", meta = (ClampMin = "200", ClampMax = "800"))
    float Speed = 450.0f;

    /** Плотность (частиц/см³, масштабируется визуально) */
    UPROPERTY(EditAnywhere, Category = "SolarWind", meta = (ClampMin = "1", ClampMax = "50"))
    float Density = 7.0f;

    /** Максимальная дистанция частиц */
    UPROPERTY(EditAnywhere, Category = "SolarWind", meta = (ClampMin = "5.0", ClampMax = "100.0"))
    float MaxDistance = 30.0f;
};

// ============================================================
// Главная конфигурация Солнца
// ============================================================
USTRUCT(BlueprintType)
struct REALISTICSUN_API FSunConfiguration
{
    GENERATED_BODY()

    /** Радиус солнца (в UE units) */
    UPROPERTY(EditAnywhere, Category = "Sun", meta = (ClampMin = "100.0", ClampMax = "100000.0"))
    float Radius = 5000.0f;

    /** Спектральный класс */
    UPROPERTY(EditAnywhere, Category = "Sun")
    ESunSpectralClass SpectralClass = ESunSpectralClass::G_Yellow;

    /** Фаза активности */
    UPROPERTY(EditAnywhere, Category = "Sun")
    ESunActivityPhase ActivityPhase = ESunActivityPhase::Rising;

    /** Уровень активности (0 = минимум, 1 = максимум) */
    UPROPERTY(EditAnywhere, Category = "Sun", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float ActivityLevel = 0.5f;

    /** Период вращения (секунды на 1 оборот, реальное ~25.4 дней) */
    UPROPERTY(EditAnywhere, Category = "Sun", meta = (ClampMin = "1.0", ClampMax = "600.0"))
    float RotationPeriod = 60.0f;

    /** Дифференциальное вращение (экватор вращается быстрее) */
    UPROPERTY(EditAnywhere, Category = "Sun")
    bool bDifferentialRotation = true;

    /** Коэффициент дифференциального вращения */
    UPROPERTY(EditAnywhere, Category = "Sun", meta = (ClampMin = "0.0", ClampMax = "0.5"))
    float DifferentialRotationFactor = 0.2f;

    /** Масштаб времени симуляции */
    UPROPERTY(EditAnywhere, Category = "Sun", meta = (ClampMin = "0.01", ClampMax = "100.0"))
    float TimeScale = 1.0f;

    /** Параметры фотосферы */
    UPROPERTY(EditAnywhere, Category = "Sun")
    FPhotosphereParameters Photosphere;

    /** Параметры короны */
    UPROPERTY(EditAnywhere, Category = "Sun")
    FCoronaParameters Corona;

    /** Параметры солнечного ветра */
    UPROPERTY(EditAnywhere, Category = "Sun")
    FSolarWindParameters SolarWind;
};

// ============================================================
// Делегаты событий
// ============================================================
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSolarFlare, const FSunFlareEvent&, FlareEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCME, const FSunCMEEvent&, CMEEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSunspotCreated, int32, Index, const FSunspot&, Sunspot);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSunspotDestroyed, int32, Index);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActivityChanged, float, NewLevel);
