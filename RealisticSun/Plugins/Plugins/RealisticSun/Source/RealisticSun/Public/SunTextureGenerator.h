// =============================================================================
// SunTextureGenerator.h — Процедурная генерация текстур для солнечных материалов
// =============================================================================

#pragma once

#include "CoreMinimal.h"
#include "Engine/Texture2D.h"

/**
 * Утилитарный класс для процедурной генерации текстур,
 * используемых в солнечных материалах.
 */
class REALISTICSUN_API FSunTextureGenerator
{
public:
    /**
     * Генерация текстуры грануляции (Voronoi)
     * @param Size - Размер текстуры (Size x Size)
     * @return Процедурная текстура грануляции
     */
    static UTexture2D* GenerateGranulationTexture(int32 Size);

    /**
     * Генерация Blackbody LUT (температура → цвет)
     * @param Width - Ширина LUT (1024 рекомендуется)
     * @return HDR текстура 1D LUT
     */
    static UTexture2D* GenerateBlackbodyLUT(int32 Width);

    /**
     * Вычисление цвета абсолютно чёрного тела на CPU
     * @param TempKelvin - Температура в Кельвинах
     * @return Линейный цвет (sRGB)
     */
    static FLinearColor BlackbodyToColor(float TempKelvin);
};
