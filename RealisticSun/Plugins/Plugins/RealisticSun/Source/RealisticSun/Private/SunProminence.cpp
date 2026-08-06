#include "SunProminence.h"

FSunProminence FSunProminenceHelper::CreateRandom(float MaxHeight)
{
    FSunProminence Prom;
    Prom.LimbAngle = FMath::FRandRange(0.0f, 2.0f * PI);
    Prom.Height = FMath::FRandRange(0.1f, MaxHeight);
    Prom.BaseWidth = FMath::FRandRange(0.03f, 0.15f);
    Prom.Type = FMath::RandRange(0, 2);
    Prom.Temperature = FMath::FRandRange(6000.0f, 10000.0f);
    Prom.AnimationSpeed = FMath::FRandRange(0.3f, 2.0f);
    return Prom;
}

FSunProminence FSunProminenceHelper::CreateLoop(float LimbAngle, float Height, float Width)
{
    FSunProminence Prom;
    Prom.LimbAngle = LimbAngle;
    Prom.Height = Height;
    Prom.BaseWidth = Width;
    Prom.Type = 0; // Loop
    Prom.Temperature = 8000.0f;
    Prom.AnimationSpeed = 0.5f;
    return Prom;
}

FSunProminence FSunProminenceHelper::CreateArch(float LimbAngle, float Height, float Width)
{
    FSunProminence Prom;
    Prom.LimbAngle = LimbAngle;
    Prom.Height = Height;
    Prom.BaseWidth = Width;
    Prom.Type = 1; // Arch
    Prom.Temperature = 7500.0f;
    Prom.AnimationSpeed = 0.3f;
    return Prom;
}

FSunProminence FSunProminenceHelper::CreateErupting(float LimbAngle, float Height, float Width)
{
    FSunProminence Prom;
    Prom.LimbAngle = LimbAngle;
    Prom.Height = Height;
    Prom.BaseWidth = Width;
    Prom.Type = 2; // Erupting
    Prom.Temperature = 10000.0f;
    Prom.AnimationSpeed = 1.5f;
    return Prom;
}
