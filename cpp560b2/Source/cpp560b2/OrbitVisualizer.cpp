#include "OrbitVisualizer.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"

AOrbitVisualizer::AOrbitVisualizer()
{
    PrimaryActorTick.bCanEverTick = false;

    Spline = CreateDefaultSubobject<USplineComponent>(TEXT("OrbitSpline"));
    RootComponent = Spline;
    Spline->SetClosedLoop(true);

    // Загрузка дефолтных ассетов
    LineMaterial = Cast<UMaterialInterface>(StaticLoadObject(UMaterialInterface::StaticClass(), nullptr, TEXT("/Engine/EngineMaterials/DefaultMaterial.DefaultMaterial")));
    LineMesh = Cast<UStaticMesh>(StaticLoadObject(UStaticMesh::StaticClass(), nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder")));
    ArrowMesh = Cast<UStaticMesh>(StaticLoadObject(UStaticMesh::StaticClass(), nullptr, TEXT("/Engine/BasicShapes/Cone.Cone")));
    ArrowMaterial = LineMaterial;
}

void AOrbitVisualizer::SetOrbitPoints(const TArray<FVector>& InPoints)
{
    OrbitPoints = InPoints;
    BuildSpline();
    BuildArrows();
}

void AOrbitVisualizer::SetLineMaterial(UMaterialInterface* InLineMat)
{
    if (InLineMat)
        LineMaterial = InLineMat;
}

void AOrbitVisualizer::SetLineMesh(UStaticMesh* InLineMesh)
{
    if (InLineMesh)
        LineMesh = InLineMesh;
}

void AOrbitVisualizer::SetArrowMesh(UStaticMesh* InArrowMesh, UMaterialInterface* InArrowMat)
{
    if (InArrowMesh)
        ArrowMesh = InArrowMesh;
    if (InArrowMat)
        ArrowMaterial = InArrowMat;
}

void AOrbitVisualizer::ClearOrbit()
{
    Spline->ClearSplinePoints();
    for (auto* Mesh : SplineMeshes)
        if (Mesh) Mesh->DestroyComponent();
    SplineMeshes.Empty();

    for (auto* Arrow : ArrowMeshes)
        if (Arrow) Arrow->DestroyComponent();
    ArrowMeshes.Empty();
}

void AOrbitVisualizer::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    BuildSpline();
    BuildArrows();
}

void AOrbitVisualizer::BuildSpline()
{
    // Удалить старые меши
    for (auto* Mesh : SplineMeshes)
        if (Mesh) Mesh->DestroyComponent();
    SplineMeshes.Empty();

    if (OrbitPoints.Num() < 2) return;

    Spline->ClearSplinePoints(false);
    for (const FVector& P : OrbitPoints)
        Spline->AddSplinePoint(P, ESplineCoordinateSpace::World, false);
    Spline->SetClosedLoop(true, false);
    Spline->UpdateSpline();

    // Для каждой пары точек создаём SplineMeshComponent
    for (int32 i = 0; i < OrbitPoints.Num(); ++i)
    {
        int32 NextIdx = (i + 1) % OrbitPoints.Num();
        USplineMeshComponent* Mesh = NewObject<USplineMeshComponent>(this);
        Mesh->RegisterComponent();
        Mesh->SetMobility(EComponentMobility::Movable);

        if (LineMesh)
            Mesh->SetStaticMesh(LineMesh);
        if (LineMaterial)
            Mesh->SetMaterial(0, LineMaterial);

        FVector StartPos, StartTangent, EndPos, EndTangent;
        Spline->GetLocationAndTangentAtSplinePoint(i, StartPos, StartTangent, ESplineCoordinateSpace::World);
        Spline->GetLocationAndTangentAtSplinePoint(NextIdx, EndPos, EndTangent, ESplineCoordinateSpace::World);

        Mesh->SetStartAndEnd(StartPos, StartTangent, EndPos, EndTangent);

        // Толщина линии (подберите под ваш масштаб)
        float LineWidth = 0.01f; // Радиус цилиндра = 50 UU, 0.01 = 1 UU
        Mesh->SetStartScale(FVector2D(LineWidth, LineWidth));
        Mesh->SetEndScale(FVector2D(LineWidth, LineWidth));

        Mesh->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepWorldTransform);
        SplineMeshes.Add(Mesh);
    }
}

void AOrbitVisualizer::BuildArrows()
{
    // Удалить старые стрелки
    for (auto* Arrow : ArrowMeshes)
        if (Arrow) Arrow->DestroyComponent();
    ArrowMeshes.Empty();

    if (!ArrowMesh) return;
    if (OrbitPoints.Num() < 2) return;

    int32 N = OrbitPoints.Num();
    TArray<int32> ArrowIndices = {0, N / 3, 2 * N / 3};

    for (int32 idx : ArrowIndices)
    {
        int32 nextIdx = (idx + 1) % N;
        FVector Start = OrbitPoints[idx];
        FVector End = OrbitPoints[nextIdx];
        FVector Dir = (End - Start).GetSafeNormal();

        UStaticMeshComponent* Arrow = NewObject<UStaticMeshComponent>(this);
        Arrow->RegisterComponent();
        Arrow->SetStaticMesh(ArrowMesh);
        if (ArrowMaterial)
            Arrow->SetMaterial(0, ArrowMaterial);
        Arrow->SetWorldLocation(Start);
        Arrow->SetWorldRotation(Dir.Rotation());
        Arrow->SetWorldScale3D(FVector(0.1f)); // Подберите размер стрелки
        Arrow->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepWorldTransform);
        ArrowMeshes.Add(Arrow);
    }
}