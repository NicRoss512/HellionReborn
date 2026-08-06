#include "SunFlare.h"

FSunFlareEvent FSunFlareHelper::CreateCClassFlare(FVector2D Position)
{
    FSunFlareEvent Flare;
    Flare.Position = Position;
    Flare.FlareClass = 0;
    Flare.Intensity = FMath::FRandRange(1.0f, 9.9f);
    Flare.Duration = FMath::FRandRange(1.0f, 5.0f);
    return Flare;
}

FSunFlareEvent FSunFlareHelper::CreateMClassFlare(FVector2D Position)
{
    FSunFlareEvent Flare;
    Flare.Position = Position;
    Flare.FlareClass = 1;
    Flare.Intensity = FMath::FRandRange(1.0f, 9.9f);
    Flare.Duration = FMath::FRandRange(3.0f, 10.0f);
    return Flare;
}

FSunFlareEvent FSunFlareHelper::CreateXClassFlare(FVector2D Position)
{
    FSunFlareEvent Flare;
    Flare.Position = Position;
    Flare.FlareClass = 2;
    Flare.Intensity = FMath::FRandRange(1.0f, 9.9f);
    Flare.Duration = FMath::FRandRange(5.0f, 20.0f);
    return Flare;
}

FString FSunFlareHelper::GetFlareClassName(uint8 FlareClass)
{
    switch (FlareClass)
    {
    case 0: return TEXT("C");
    case 1: return TEXT("M");
    case 2: return TEXT("X");
    default: return TEXT("Unknown");
    }
}

float FSunFlareHelper::ComputeFlareLightCurve(float Progress)
{
    // Impulsive phase: быстрый рост (0-10% времени)
    // Gradual phase: экспоненциальное затухание (10-100%)
    if (Progress < 0.1f)
    {
        return Progress / 0.1f;
    }
    else
    {
        return FMath::Exp(-(Progress - 0.1f) * 3.0f);
    }
}
