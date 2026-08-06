#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "OrbitVisualizer.generated.h"

UCLASS()
class AOrbitVisualizer : public AActor
{
    GENERATED_BODY()

public:
    AOrbitVisualizer();

    // Задать точки орбиты (в мировых координатах)
    void SetOrbitPoints(const TArray<FVector>& InPoints);

    // Установить материал и меш линии
    void SetLineMaterial(UMaterialInterface* InLineMat);
    void SetLineMesh(UStaticMesh* InLineMesh);

    // Установить меш и материал стрелки
    void SetArrowMesh(UStaticMesh* InArrowMesh, UMaterialInterface* InArrowMat);

    // Очистить визуализацию
    void ClearOrbit();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

    UPROPERTY()
    USplineComponent* Spline;

    UPROPERTY()
    TArray<USplineMeshComponent*> SplineMeshes;

    UPROPERTY()
    TArray<UStaticMeshComponent*> ArrowMeshes;

    UPROPERTY()
    UMaterialInterface* LineMaterial;

    UPROPERTY()
    UStaticMesh* LineMesh;

    UPROPERTY()
    UStaticMesh* ArrowMesh;

    UPROPERTY()
    UMaterialInterface* ArrowMaterial;

    TArray<FVector> OrbitPoints;

    void BuildSpline();
    void BuildArrows();
};