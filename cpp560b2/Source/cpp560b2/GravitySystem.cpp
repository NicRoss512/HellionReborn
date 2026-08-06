#include "GravitySystem.h"
#include "DrawDebugHelpers.h"

AGravitySystem::AGravitySystem()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AGravitySystem::BeginPlay()
{
    Super::BeginPlay();
    UE_LOG(LogTemp, Log, TEXT("GravitySystem started"));
}

void AGravitySystem::AddBody(ACelestialBodyActor* Body)
{
    Bodies.Add(Body);
}

void AGravitySystem::Tick(float DeltaTime)
{
    SimulateStep(DeltaTime * TimeScale);

    static float OrbitDrawTimer = 0.0f;
    OrbitDrawTimer += DeltaTime;
    if (OrbitDrawTimer >= 0.1f) // Обновление отрисовки орбит
    {
        DrawAllOrbits();
        OrbitDrawTimer = 0.0f;
    }
}

void AGravitySystem::SimulateStep(float DeltaTime)
{
    // Обновление вращения по времени симуляции
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (Body) { Body->UpdateRotationBySimTime(SimulationTime); }
    }

    // дать телам обновить внешний аксель (тяга и т.п.)
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (Body) { Body->PreSimulate(DeltaTime, MetersPerUU); }
    }

    SimulationTime += DeltaTime;

    // Сохраняем начальное состояние
    TMap<ACelestialBodyActor*, FVector> OrigPos, OrigVel;
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (!Body) continue;
        OrigPos.Add(Body, Body->GetActorLocation());
        OrigVel.Add(Body, Body->Velocity);
    }

    // Векторы для RK4
    TMap<ACelestialBodyActor*, FVector> k1_v, k1_a, k2_v, k2_a, k3_v, k3_a, k4_v, k4_a;

    auto BuildAndCompute = [&]()
    {
        BuildBarnesHutTree();
        ComputeGravityBarnesHut();
        DeleteBarnesHutTree();
    };

    // k1: состояния = оригинальные
    // (Актёры уже содержат OrigPos/OrigVel)
    BuildAndCompute();
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (!Body) continue;
        k1_v.Add(Body, OrigVel[Body]);
        k1_a.Add(Body, Body->Acceleration);
    }

    // k2: состояние на середине шага с k1
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (!Body) continue;
        Body->SetActorLocation(OrigPos[Body] + k1_v[Body] * (DeltaTime * 0.5f));
        Body->Velocity = OrigVel[Body] + k1_a[Body] * (DeltaTime * 0.5f);
    }
    BuildAndCompute();
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (!Body) continue;
        k2_v.Add(Body, Body->Velocity);
        k2_a.Add(Body, Body->Acceleration);
    }

    // k3: состояние на середине шага с k2
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (!Body) continue;
        Body->SetActorLocation(OrigPos[Body] + k2_v[Body] * (DeltaTime * 0.5f));
        Body->Velocity = OrigVel[Body] + k2_a[Body] * (DeltaTime * 0.5f);
    }
    BuildAndCompute();
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (!Body) continue;
        k3_v.Add(Body, Body->Velocity);
        k3_a.Add(Body, Body->Acceleration);
    }

    // k4: состояние на конце шага с k3
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (!Body) continue;
        Body->SetActorLocation(OrigPos[Body] + k3_v[Body] * DeltaTime);
        Body->Velocity = OrigVel[Body] + k3_a[Body] * DeltaTime;
    }
    BuildAndCompute();
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (!Body) continue;
        k4_v.Add(Body, Body->Velocity);
        k4_a.Add(Body, Body->Acceleration);
    }

    // Итоговое обновление (вернём реальные актёры в финальное состояние)
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (!Body) continue;

        const FVector NewPos =
            OrigPos[Body] + (DeltaTime / 6.0f) * (k1_v[Body] + 2.0f * k2_v[Body] + 2.0f * k3_v[Body] + k4_v[Body]);

        const FVector NewVel =
            OrigVel[Body] + (DeltaTime / 6.0f) * (k1_a[Body] + 2.0f * k2_a[Body] + 2.0f * k3_a[Body] + k4_a[Body]);

        Body->SetActorLocation(NewPos);
        Body->Velocity = NewVel;
    }

    // Исторические точки
    for (ACelestialBodyActor* Body : Bodies)
    {
        if (Body) { Body->AddTrajectoryPoint(Body->GetActorLocation()); }
    }

    HandleCollisions();
}

void AGravitySystem::HandleCollisions()
{
    for (int32 i = 0; i < Bodies.Num(); ++i)
    {
        if (i >= Bodies.Num()) break; // на случай удаления в процессе
        ACelestialBodyActor* A = Bodies[i];
        if (!A) continue;

        bool bRestartOuter = false;

        for (int32 j = i + 1; j < Bodies.Num(); ++j)
        {
            ACelestialBodyActor* B = Bodies[j];
            if (!B) continue;

            const float Dist = FVector::Dist(A->GetActorLocation(), B->GetActorLocation());
            const float MinDist = (A->BodyData.Radius + B->BodyData.Radius) / MetersPerUU;

            if (Dist < MinDist)
            {
                // Слияние
                UE_LOG(LogTemp, Warning, TEXT("Collision: %s (%.6g) + %s (%.6g)"),
                    *A->BodyData.Name, A->BodyData.Mass, *B->BodyData.Name, B->BodyData.Mass);

                ACelestialBodyActor* Winner = (A->BodyData.Mass >= B->BodyData.Mass) ? A : B;
                ACelestialBodyActor* Loser  = (Winner == A) ? B : A;

                const double Mw = Winner->BodyData.Mass;
                const double Ml = Loser->BodyData.Mass;

                // Сохранение импульса
                Winner->Velocity = (Winner->Velocity * Mw + Loser->Velocity * Ml) / (Mw + Ml);
                Winner->BodyData.Mass = Mw + Ml;

                // Обновим радиус, предполагая одинаковую плотность: R = cbrt(R1^3 + R2^3)
                const double Rw = Winner->BodyData.Radius;
                const double Rl = Loser->BodyData.Radius;
                const double NewVolume = Rw*Rw*Rw + Rl*Rl*Rl;
                Winner->BodyData.Radius = FMath::Pow(FMath::Max(NewVolume, 0.0), 1.0/3.0);

                UE_LOG(LogTemp, Warning, TEXT("After merge: %s mass = %.6g radius = %.6g"),
                    *Winner->BodyData.Name, Winner->BodyData.Mass, Winner->BodyData.Radius);

                // Удаляем проигравшего
                Loser->DestroyBody();
                RemoveBodyReferences(Loser);

                // Удалить по индексу, корректно поправив счётчики
                if (Loser == B)
                {
                    Bodies.RemoveAt(j);
                    --j;
                }
                else // Loser == A
                {
                    Bodies.RemoveAt(i);
                    --i; // Пересчитаем текущую позицию i заново
                    bRestartOuter = true;
                    break;
                }
            }
        }

        if (bRestartOuter) continue;
    }
}

void AGravitySystem::RemoveBodyReferences(ACelestialBodyActor* Body)
{
    if (!Body) return;

    if (Body->ParentBody)
    {
        Body->ParentBody->Children.Remove(Body);
    }

    for (ACelestialBodyActor* Child : Body->Children)
    {
        if (Child) { Child->ParentBody = nullptr; }
    }
    Body->Children.Empty();
}

void AGravitySystem::BuildBarnesHutTree()
{
    DeleteBarnesHutTree();
    if (Bodies.Num() == 0) return;

    FVector Min(FLT_MAX), Max(-FLT_MAX);
    for (auto* B : Bodies)
    {
        if (!B) continue;
        const FVector P = B->GetActorLocation();
        Min.X = FMath::Min(Min.X, P.X); Min.Y = FMath::Min(Min.Y, P.Y); Min.Z = FMath::Min(Min.Z, P.Z);
        Max.X = FMath::Max(Max.X, P.X); Max.Y = FMath::Max(Max.Y, P.Y); Max.Z = FMath::Max(Max.Z, P.Z);
    }
    FVector Center = (Min + Max) * 0.5;
    double HalfSize = 0.5 * static_cast<double>((Max - Min).GetMax());
    HalfSize = FMath::Max(HalfSize, 1.0);
    HalfSize *= 1.1;

    // Можно завести UPROPERTY для MaxDepth/LeafCapacity/MinHalfSizeUU
    RootNode = new FOctreeNode(Center, HalfSize, 0, 18, 8, 1e-6);

    for (auto* B : Bodies)
        if (B) RootNode->Insert(B);

    RootNode->ComputeMassDistribution();
}

void AGravitySystem::DeleteBarnesHutTree()
{
    if (RootNode)
    {
        delete RootNode;
        RootNode = nullptr;
    }
}

void AGravitySystem::ComputeGravityBarnesHut()
{
    if (!RootNode) return;

    const double Theta = static_cast<double>(BarnesHutTheta);
    const double MPerUU = static_cast<double>(MetersPerUU);
    const double Eps = static_cast<double>(SofteningLengthMeters);

    for (auto* B : Bodies)
    {
        if (!B) continue;
        FVector Force = FVector::ZeroVector;
        RootNode->ComputeForce(B, Theta, MPerUU, Eps, Force);
        B->Acceleration = Force / B->BodyData.Mass + B->ExternalAcceleration;
    }
}

void AGravitySystem::DrawAllOrbits()
{
    for (auto* B : Bodies)
    {
        if (B && B->ParentBody)
        {
            //B->DrawOrbit(GetWorld(), MetersPerUU, TimeScale); // Теоретическая (Кеплер)
            //B->DrawCurrentOrbit(GetWorld(), MetersPerUU);     // Текущая (осциллирующая)
            B->DrawCurrentOrbitDynamic(GetWorld(), MetersPerUU, Bodies); //Текущая (осциллирующая Dynamic)
            //B->DrawPredictedTrajectoryBarnesHut(GetWorld(), MetersPerUU, 1.0f, 300, this); // Реальная (Barnes-Hut)
            //B->DrawPredictedTrajectory(GetWorld(), MetersPerUU, 10.0f, 300, Bodies); // Реальная (Эйлер)
            //B->DrawTrajectory(GetWorld()); // Историческая траектория (жёлтая)
        }
    }
}