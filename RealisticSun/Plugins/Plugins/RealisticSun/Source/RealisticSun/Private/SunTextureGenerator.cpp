// =============================================================================
// SunTextureGenerator.cpp — Процедурная генерация текстур
// =============================================================================

#include "SunTextureGenerator.h"
#include "Engine/Texture2D.h"

FLinearColor FSunTextureGenerator::BlackbodyToColor(float TempKelvin)
{
    float t = TempKelvin;
    float t2 = t * t;

    float x, y;
    if (t <= 4000.0f)
    {
        x = -0.2661239e9f / (t2 * t) - 0.2343589e6f / t2 + 0.8776956e3f / t + 0.179910f;
    }
    else
    {
        x = -3.0258469e9f / (t2 * t) + 2.1070379e6f / t2 + 0.2226347e3f / t + 0.240390f;
    }

    float x2 = x * x;
    if (t <= 2222.0f)
    {
        y = -1.1063814f * x2 * x - 1.34811020f * x2 + 2.18555832f * x - 0.20219683f;
    }
    else if (t <= 4000.0f)
    {
        y = -0.9549476f * x2 * x - 1.37418593f * x2 + 2.09137015f * x - 0.16748867f;
    }
    else
    {
        y = 3.0817580f * x2 * x - 5.87338670f * x2 + 3.75112997f * x - 0.37001483f;
    }

    float Y = 1.0f;
    float X = (Y / FMath::Max(y, 0.001f)) * x;
    float Z = (Y / FMath::Max(y, 0.001f)) * (1.0f - x - y);

    FLinearColor Result;
    Result.R = FMath::Max(0.0f, 3.2404542f * X - 1.5371385f * Y - 0.4985314f * Z);
    Result.G = FMath::Max(0.0f, -0.9692660f * X + 1.8760108f * Y + 0.0415560f * Z);
    Result.B = FMath::Max(0.0f, 0.0556434f * X - 0.2040259f * Y + 1.0572252f * Z);
    Result.A = 1.0f;

    return Result;
}

UTexture2D* FSunTextureGenerator::GenerateGranulationTexture(int32 Size)
{
    UTexture2D* Texture = UTexture2D::CreateTransient(Size, Size, PF_R8G8B8A8);
    Texture->UpdateResource();

    FTexture2DMipMap& Mip = Texture->GetPlatformData()->Mips[0];
    Mip.BulkData.Lock(LOCK_READ_WRITE);
    uint8* Data = (uint8*)Mip.BulkData.Realloc(Size * Size * 4);

    for (int32 Y = 0; Y < Size; Y++)
    {
        for (int32 X = 0; X < Size; X++)
        {
            float U = (float)X / Size;
            float V = (float)Y / Size;

            // Voronoi на CPU (упрощённо)
            float minDist = 1.0f;
            for (int i = 0; i < 100; i++)
            {
                float px = FMath::Frac(FMath::Sin(i * 127.1f) * 43758.5453f);
                float py = FMath::Frac(FMath::Sin(i * 311.7f) * 22573.1f);
                float dx = FMath::Abs(U - px);
                dx = FMath::Min(dx, 1.0f - dx); // Tiling
                float dy = FMath::Abs(V - py);
                dy = FMath::Min(dy, 1.0f - dy);
                float d = FMath::Sqrt(dx * dx + dy * dy);
                minDist = FMath::Min(minDist, d);
            }

            uint8 Value = FMath::Clamp((int32)(minDist * 255.0f * 10.0f), 0, 255);
            int32 Idx = (Y * Size + X) * 4;
            Data[Idx + 0] = Value; // R
            Data[Idx + 1] = Value; // G
            Data[Idx + 2] = Value; // B
            Data[Idx + 3] = 255;   // A
        }
    }

    Mip.BulkData.Unlock();
    Texture->UpdateResource();

    return Texture;
}

UTexture2D* FSunTextureGenerator::GenerateBlackbodyLUT(int32 Width)
{
    UTexture2D* Texture = UTexture2D::CreateTransient(Width, 1, PF_FloatRGBA);

    FTexture2DMipMap& Mip = Texture->GetPlatformData()->Mips[0];
    Mip.BulkData.Lock(LOCK_READ_WRITE);
    FFloat16Color* Data = (FFloat16Color*)Mip.BulkData.Realloc(Width * sizeof(FFloat16Color));

    for (int32 X = 0; X < Width; X++)
    {
        // Температура от 1000K до 40000K
        float T = FMath::Lerp(1000.0f, 40000.0f, (float)X / (float)(Width - 1));
        FLinearColor Color = BlackbodyToColor(T);

        Data[X] = FFloat16Color(Color);
    }

    Mip.BulkData.Unlock();
    Texture->UpdateResource();

    return Texture;
}
