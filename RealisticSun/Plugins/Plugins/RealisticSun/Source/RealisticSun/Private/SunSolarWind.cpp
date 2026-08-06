#include "SunSolarWind.h"

float FSunSolarWindHelper::GetWindSpeedAtDistance(float DistanceAU, float BaseSpeed)
{
    // Солнечный ветер ускоряется до ~1 AU, затем стабилизируется
    if (DistanceAU < 0.1f)
    {
        return BaseSpeed * DistanceAU / 0.1f; // Ускорение вблизи солнца
    }
    return BaseSpeed; // Постоянная скорость после ~0.1 AU
}

float FSunSolarWindHelper::GetWindDensityAtDistance(float DistanceAU, float BaseDensity)
{
    // Плотность убывает как 1/r² (закон обратных квадратов)
    if (DistanceAU <= 0.0f) return BaseDensity;
    return BaseDensity / (DistanceAU * DistanceAU);
}

FSolarWindParameters FSunSolarWindHelper::CreateDefault()
{
    FSolarWindParameters Params;
    Params.bEnabled = true;
    Params.ParticleCount = 10000;
    Params.Speed = 450.0f;
    Params.Density = 7.0f;
    Params.MaxDistance = 30.0f;
    return Params;
}

FSolarWindParameters FSunSolarWindHelper::CreateFastStream()
{
    FSolarWindParameters Params;
    Params.bEnabled = true;
    Params.ParticleCount = 8000;
    Params.Speed = 750.0f;     // Быстрый поток из корональных дыр
    Params.Density = 3.0f;     // Менее плотный
    Params.MaxDistance = 50.0f;
    return Params;
}

FSolarWindParameters FSunSolarWindHelper::CreateSlowStream()
{
    FSolarWindParameters Params;
    Params.bEnabled = true;
    Params.ParticleCount = 15000;
    Params.Speed = 300.0f;     // Медленный поток из стримеров
    Params.Density = 12.0f;    // Более плотный
    Params.MaxDistance = 20.0f;
    return Params;
}
