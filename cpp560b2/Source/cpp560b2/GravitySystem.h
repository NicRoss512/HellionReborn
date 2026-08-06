#pragma once

#include "CoreMinimal.h"
#include "CelestialBodyActor.h"
#include "GameFramework/Actor.h"
#include "BarnesHutOctree.h"
#include "GravitySystem.generated.h"

UCLASS()
class CPP560B2_API AGravitySystem : public AActor
{
    GENERATED_BODY()

public:
    AGravitySystem();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Gravity")
    double MetersPerUU = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Gravity")
    float TimeScale = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Gravity")
    double BarnesHutTheta = 0.5f;

    // Длина «мягкого» ядра (в метрах) для стабилизации сил при близких расстояниях
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Gravity")
    double SofteningLengthMeters = 1000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Gravity")
    TArray<ACelestialBodyActor*> Bodies;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Gravity")
    double SimulationTime = 0.0;

    virtual void Tick(float DeltaTime) override;
    virtual void BeginPlay() override;

    void AddBody(ACelestialBodyActor* Body);

    // Основной шаг симуляции
    void SimulateStep(float DeltaTime);

    // Столкновения
    void HandleCollisions();

    // Барнс-Хат
    void BuildBarnesHutTree();
    void DeleteBarnesHutTree();
    void ComputeGravityBarnesHut();

    // Визуализация орбит и траекторий
    void DrawAllOrbits();

    // Удаляет все ссылки на Body из иерархии
    void RemoveBodyReferences(ACelestialBodyActor* Body);

    // Корень дерева Барнса-Хата (публичный для предсказания траекторий)
    FOctreeNode* RootNode = nullptr;
};