#include "SunCorona.h"

float FSunCoronaHelper::ComputeKCoronaFalloff(float NormalizedDistance)
{
    // K-корона: электронное рассеяние, убывает как ~r^(-2.5)
    if (NormalizedDistance <= 1.0f) return 1.0f;
    return 1.0f / FMath::Pow(NormalizedDistance, 2.5f);
}

float FSunCoronaHelper::ComputeFCoronaFalloff(float NormalizedDistance)
{
    // F-корона: пылевое рассеяние, убывает как ~r^(-1.5)
    if (NormalizedDistance <= 1.0f) return 0.3f;
    return 0.3f / FMath::Pow(NormalizedDistance, 1.5f);
}

int32 FSunCoronaHelper::GetStreamerCountForActivity(float ActivityLevel)
{
    // При минимуме — 2-4 стримера (дипольная структура)
    // При максимуме — 8-16 стримеров (сложная магнитная топология)
    return FMath::RoundToInt(FMath::Lerp(2.0f, 16.0f, ActivityLevel));
}
