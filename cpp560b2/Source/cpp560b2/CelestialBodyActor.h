// CelestialBodyActor.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CelestialBodyData.h"
#include "OrbitVisualizer.h"
#include "LineDrawer.h"
#include "CelestialBodyActor.generated.h"

class AGravitySystem;

UCLASS()
class CPP560B2_API ACelestialBodyActor : public AActor
{
    GENERATED_BODY()

public:
    ACelestialBodyActor();

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FCelestialBodyData BodyData;

    UPROPERTY(VisibleAnywhere)
    UStaticMeshComponent* MeshComponent;

    UPROPERTY()
    ULineDrawer* OrbitDrawer = nullptr;

    // Симуляционные параметры
    FVector Velocity; // UU/sec
    FVector Acceleration; // UU/sec^2

    // Для иерархии
    ACelestialBodyActor* ParentBody = nullptr;
    TArray<ACelestialBodyActor*> Children;

    // --- Историческая траектория ---
    TArray<FVector> TrajectoryPoints;
    int32 MaxTrajectoryPoints = 1000;

    // Добавить точку в траекторию
    void AddTrajectoryPoint(const FVector& Point);

    // Нарисовать историческую траекторию
    void DrawTrajectory(UWorld* World);

    // --- Теоретическая орбита (по элементам) ---
    void DrawOrbit(UWorld* World, float MetersPerUU, float TimeScale);

    // --- Текущая (осциллирующая) орбита ---
    void DrawCurrentOrbit(UWorld* World, float MetersPerUU);
    // Вспомогательная функция для вычисления орбитальных элементов по текущему положению и скорости
    void ComputeCurrentOrbitElements(
        const FVector& RelPos, const FVector& RelVel, double ParentMass,
        double& OutA, double& OutE, double& OutI, double& OutOmega, double& OutBigOmega, double& OutTrueAnomaly
    ) const;

    // --- Динамическая (осциллирующая) орбита относительно главного гравитатора ---
    void DrawCurrentOrbitDynamic(UWorld* World, float MetersPerUU, const TArray<ACelestialBodyActor*>& AllBodies);
    // Найти тело, оказывающее наибольшую гравитационную силу
    ACelestialBodyActor* FindDominantGravityBody(const TArray<ACelestialBodyActor*>& AllBodies, float MetersPerUU) const;
    // Проверка: находится ли объект внутри сферы Хилла данного тела
    bool IsInsideHillSphere(const ACelestialBodyActor* CentralBody, float MetersPerUU) const;

    // --- Реальное предсказание траектории (Barnes-Hut) ---
    void DrawPredictedTrajectoryBarnesHut(
        UWorld* World,
        float MetersPerUU,
        float TimeStep,
        int32 NumSteps,
        AGravitySystem* GravitySystem
    );

    // --- Реальное предсказание траектории (Эйлер) ---
    void DrawPredictedTrajectory(UWorld* World, float MetersPerUU, float TimeStep, int32 NumSteps, const TArray<ACelestialBodyActor*>& AllBodies);

    UPROPERTY()
    AOrbitVisualizer* OrbitVisualizer = nullptr;

    
    // --- Орбитальные вычисления ---
    // Вычисляет положение и скорость по орбитальным элементам
    void ComputeOrbitPositionAndVelocity(
        double SimulationTime, float MetersPerUU,
        FVector& OutPosition, FVector& OutVelocity
    ) const;

    // --- Управление состоянием ---
    void UpdateOrbitPosition(double SimulationTime, float MetersPerUU);
    void SetInitialState(const FVector& InPosition, const FVector& InVelocity);
    void SetInitialStateByOrbit(double SimulationTime, float MetersPerUU);

    // Синхронизированное вращение по времени симуляции
    void UpdateRotationBySimTime(double SimulationTime);

    // Для удаления при столкновении
    void DestroyBody();

    // Внешнее ускорение (UU/sec^2), суммируется с гравитацией в GravitySystem
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics")
    FVector ExternalAcceleration = FVector::ZeroVector;

    // Хук перед интеграцией: можно обновить ExternalAcceleration/ориентацию и т.п.
    virtual void PreSimulate(float DeltaTime, float MetersPerUU) {}

#if WITH_EDITOR
    // Сброс траектории при ручном перемещении в редакторе
    virtual void PostEditMove(bool bFinished) override;
#endif
};