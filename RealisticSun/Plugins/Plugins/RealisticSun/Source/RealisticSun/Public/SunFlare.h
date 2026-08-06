#pragma once

#include "CoreMinimal.h"
#include "SunDataTypes.h"

/**
 * Вспомогательный класс для солнечных вспышек.
 */
class REALISTICSUN_API FSunFlareHelper
{
public:
    /** Создать вспышку C-класса */
    static FSunFlareEvent CreateCClassFlare(FVector2D Position = FVector2D::ZeroVector);

    /** Создать вспышку M-класса */
    static FSunFlareEvent CreateMClassFlare(FVector2D Position = FVector2D::ZeroVector);

    /** Создать вспышку X-класса */
    static FSunFlareEvent CreateXClassFlare(FVector2D Position = FVector2D::ZeroVector);

    /** Получить строковое имя класса */
    static FString GetFlareClassName(uint8 FlareClass);

    /** Рассчитать кривую яркости вспышки */
    static float ComputeFlareLightCurve(float Progress);
};
