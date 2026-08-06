#pragma once

#include "CoreMinimal.h"
#include "SunDataTypes.h"

/**
 * Вспомогательный класс для расчётов короны.
 * Основная логика реализована в шейдерах (SunCorona.usf).
 * Этот класс предоставляет CPU-сторону управления.
 */
class REALISTICSUN_API FSunCoronaHelper
{
public:
    /** Рассчитать радиальное затухание K-короны */
    static float ComputeKCoronaFalloff(float NormalizedDistance);

    /** Рассчитать радиальное затухание F-короны */
    static float ComputeFCoronaFalloff(float NormalizedDistance);

    /** Получить оптимальное количество стримеров для заданного уровня активности */
    static int32 GetStreamerCountForActivity(float ActivityLevel);
};
