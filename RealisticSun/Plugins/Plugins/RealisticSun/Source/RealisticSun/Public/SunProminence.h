#pragma once

#include "CoreMinimal.h"
#include "SunDataTypes.h"

/**
 * Вспомогательный класс для управления протуберанцами.
 */
class REALISTICSUN_API FSunProminenceHelper
{
public:
    /** Создать случайный протуберанец */
    static FSunProminence CreateRandom(float MaxHeight = 0.5f);

    /** Создать петлеобразный протуберанец */
    static FSunProminence CreateLoop(float LimbAngle, float Height, float Width);

    /** Создать арочный протуберанец */
    static FSunProminence CreateArch(float LimbAngle, float Height, float Width);

    /** Создать извергающийся протуберанец */
    static FSunProminence CreateErupting(float LimbAngle, float Height, float Width);
};
