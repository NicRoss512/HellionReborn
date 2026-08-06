#pragma once

#include "CoreMinimal.h"
#include "SunDataTypes.h"

/**
 * Вспомогательный класс для CME (корональных выбросов массы).
 */
class REALISTICSUN_API FSunCMEHelper
{
public:
    /** Создать CME с параметрами */
    static FSunCMEEvent CreateCME(FVector Direction, float Speed = 1500.0f,
                                   float AngularWidth = 60.0f, float Mass = 1.0f);

    /** Создать случайный CME */
    static FSunCMEEvent CreateRandomCME();

    /** Рассчитать радиус фронта CME */
    static float ComputeFrontRadius(float ElapsedTime, float Speed);

    /** Проверить, попадает ли точка в конус CME */
    static bool IsInCMECone(FVector Point, const FSunCMEEvent& CME);
};
