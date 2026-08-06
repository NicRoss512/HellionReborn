#pragma once
#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GravityTestSuite.generated.h"

class ACelestialBodyActor;
class FOctreeNode;

USTRUCT()
struct FPhysicsTestResult
{
    GENERATED_BODY()
    UPROPERTY() FString Name;
    UPROPERTY() bool bPassed = false;
    UPROPERTY() double Value = 0.0;
    UPROPERTY() double Threshold = 0.0;
    UPROPERTY() FString Units;
    UPROPERTY() FString Details;
};

UCLASS()
class UGravityTestSuite : public UObject
{
    GENERATED_BODY()
public:
    // Запустить все тесты, вывести отчёт на экран/в лог
    void RunAll(UWorld* World, double MetersPerUU, double SofteningMeters, double Theta);

private:
    // 1) Сравнение Barnes–Hut vs Direct (Plummer), N случайных тел
    FPhysicsTestResult Test_BH_vs_Direct(UWorld* World, int32 N, double BoxHalfUU, double MetersPerUU, double Eps, double Theta);

    // 2) Сохранение энергии в 2-х телах (круговая орбита, Plummer), RK4
    FPhysicsTestResult Test_EnergyConservation_TwoBody(double m1, double m2, double r0_m, double eps_m, double simTime_s, double dt_s);

    // 3) Импульс для 3 тел
    FPhysicsTestResult Test_MomentumConservation_ThreeBody(double eps_m, double simTime_s, double dt_s);

    // helpers
    static FVector DirectForcePlummer_NperUU(const FVector& posUU,
                                             const ACelestialBodyActor* Target,
                                             const TArray<ACelestialBodyActor*>& Bodies,
                                             double MetersPerUU,
                                             double Eps_m);

    static void PrintLine(const FString& S, FColor C = FColor::Cyan);
};
