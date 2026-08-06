#pragma once

#include "CoreMinimal.h"
#include "SunDataTypes.h"

/**
 * Вспомогательный класс для солнечного ветра.
 */
class REALISTICSUN_API FSunSolarWindHelper
{
public:
    /** Получить скорость солнечного ветра на заданном расстоянии */
    static float GetWindSpeedAtDistance(float DistanceAU, float BaseSpeed = 450.0f);

    /** Получить плотность солнечного ветра на заданном расстоянии */
    static float GetWindDensityAtDistance(float DistanceAU, float BaseDensity = 7.0f);

    /** Создать параметры солнечного ветра по умолчанию */
    static FSolarWindParameters CreateDefault();

    /** Создать параметры для быстрого потока */
    static FSolarWindParameters CreateFastStream();

    /** Создать параметры для медленного потока */
    static FSolarWindParameters CreateSlowStream();
};
