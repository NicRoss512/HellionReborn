#include "SunCME.h"

FSunCMEEvent FSunCMEHelper::CreateCME(FVector Direction, float Speed,
                                       float AngularWidth, float Mass)
{
    FSunCMEEvent CME;
    CME.Direction = Direction.GetSafeNormal();
    CME.Speed = Speed;
    CME.AngularWidth = AngularWidth;
    CME.Mass = Mass;
    CME.ParticleCount = FMath::RoundToInt(Mass * 5000.0f);
    return CME;
}

FSunCMEEvent FSunCMEHelper::CreateRandomCME()
{
    FVector RandomDir = FMath::VRand();
    float Speed = FMath::FRandRange(500.0f, 2500.0f);
    float Width = FMath::FRandRange(30.0f, 120.0f);
    float Mass = FMath::FRandRange(0.5f, 5.0f);
    return CreateCME(RandomDir, Speed, Width, Mass);
}

float FSunCMEHelper::ComputeFrontRadius(float ElapsedTime, float Speed)
{
    // Радиус фронта CME в масштабированных единицах
    return ElapsedTime * Speed * 0.01f;
}

bool FSunCMEHelper::IsInCMECone(FVector Point, const FSunCMEEvent& CME)
{
    FVector NormPoint = Point.GetSafeNormal();
    FVector NormDir = CME.Direction.GetSafeNormal();
    float CosAngle = FVector::DotProduct(NormPoint, NormDir);
    float HalfWidthRad = FMath::DegreesToRadians(CME.AngularWidth * 0.5f);
    return CosAngle >= FMath::Cos(HalfWidthRad);
}
