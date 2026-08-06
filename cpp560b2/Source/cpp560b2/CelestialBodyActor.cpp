#include "CelestialBodyActor.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "GravitySystem.h"

ACelestialBodyActor::ACelestialBodyActor()
{
    PrimaryActorTick.bCanEverTick = false;
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;

    OrbitDrawer = CreateDefaultSubobject<ULineDrawer>(TEXT("OrbitDrawer"));
    OrbitDrawer->SetupAttachment(RootComponent);
    OrbitDrawer->SetMobility(EComponentMobility::Movable);
    OrbitDrawer->SetHiddenInGame(false);
    OrbitDrawer->SetVisibility(true, true);
    SetActorHiddenInGame(false);
    SetActorEnableCollision(false);
/*
    if (OrbitDrawer)
    {
        OrbitDrawer->AddLine(FVector(0,0,0), FVector(10000,0,0), FColor::Red, 2000.0f);
        //UE_LOG(LogTemp, Warning, TEXT("OrbitDrawer AddLine ACelestialBodyActor"));
    }
    if (OrbitDrawer && !OrbitDrawer->IsRegistered())
    {
    OrbitDrawer->RegisterComponent();
    //UE_LOG(LogTemp, Warning, TEXT("OrbitDrawer registered in BeginPlay"));
    }
*/

}

void ACelestialBodyActor::SetInitialState(const FVector& InPosition, const FVector& InVelocity)
{
    SetActorLocation(InPosition);
    Velocity = InVelocity;
}

void ACelestialBodyActor::UpdateOrbitPosition(double SimulationTime, float MetersPerUU)
{
    if (!ParentBody || BodyData.SemiMajorAxis <= 0.0)
        return;
    FVector Pos, Vel;
    ComputeOrbitPositionAndVelocity(SimulationTime, MetersPerUU, Pos, Vel);
    SetActorLocation(ParentBody->GetActorLocation() + Pos / MetersPerUU);
}

void ACelestialBodyActor::DrawOrbit(UWorld* World, float MetersPerUU, float TimeScale)
{
    if (!ParentBody || BodyData.SemiMajorAxis <= 0.0)
        return;

    TArray<FVector> Points;
    double Period = 2 * PI * FMath::Sqrt(FMath::Pow(BodyData.SemiMajorAxis, 3) / (6.67430e-11 * (ParentBody->BodyData.Mass + BodyData.Mass)));
    int32 NumPoints = (BodyData.Eccentricity < 0.99) ? 360 : 36;
    double dt = (BodyData.Eccentricity < 0.99) ? Period / NumPoints : 5 * 60.0;
    double MaxTime = (BodyData.Eccentricity < 0.99) ? Period : 3 * 3600.0;
    for (double t = 0; t < MaxTime; t += dt)
    {
        FVector Pos, Vel;
        ComputeOrbitPositionAndVelocity(t, MetersPerUU, Pos, Vel);
        Points.Add(ParentBody->GetActorLocation() + Pos / MetersPerUU);
    }
    for (int32 i = 1; i < Points.Num(); ++i)
    {
        //OrbitDrawer->AddLine(Points[i - 1],Points[i],FColor(255,0,0), 1.0f);
        DrawDebugLine(World, Points[i - 1], Points[i], FColor::Red, false, 0.5f, 0, 1000000.0f);
    }
}

void ACelestialBodyActor::DrawCurrentOrbit(UWorld* World, float MetersPerUU)
{
    if (!ParentBody)
        return;

    // Положение и скорость относительно родителя (в метрах)
    FVector RelPos = (GetActorLocation() - ParentBody->GetActorLocation()) * MetersPerUU;
    FVector RelVel = (Velocity - ParentBody->Velocity) * MetersPerUU; //Velocity * MetersPerUU;

    double a, e, i, omega, Omega, nu;
    ComputeCurrentOrbitElements(RelPos, RelVel, ParentBody->BodyData.Mass, a, e, i, omega, Omega, nu);

    if (a <= 0.0 || e >= 1.0) return; // Только эллиптические орбиты

    TArray<FVector> Points;
    int32 NumPoints = (e < 0.99) ? 360 : 36;
    for (int32 idx = 0; idx < NumPoints; ++idx)
    {
        double theta = 2.0 * PI * idx / NumPoints;
        double r = a * (1 - e * e) / (1 + e * FMath::Cos(theta));
        double x_orb = r * FMath::Cos(theta);
        double y_orb = r * FMath::Sin(theta);

        FVector Pos;
        Pos.X = x_orb * (FMath::Cos(Omega) * FMath::Cos(omega) - FMath::Sin(Omega) * FMath::Sin(omega) * FMath::Cos(i))
            - y_orb * (FMath::Cos(Omega) * FMath::Sin(omega) + FMath::Sin(Omega) * FMath::Cos(omega) * FMath::Cos(i));
        Pos.Y = x_orb * (FMath::Sin(Omega) * FMath::Cos(omega) + FMath::Cos(Omega) * FMath::Sin(omega) * FMath::Cos(i))
            - y_orb * (FMath::Sin(Omega) * FMath::Sin(omega) - FMath::Cos(Omega) * FMath::Cos(omega) * FMath::Cos(i));
        Pos.Z = x_orb * (FMath::Sin(omega) * FMath::Sin(i)) + y_orb * (FMath::Cos(omega) * FMath::Sin(i));

        Points.Add(ParentBody->GetActorLocation() + Pos / MetersPerUU);
    }

    for (int32 i = 1; i < Points.Num(); ++i)
    {
        DrawDebugLine(World, Points[i - 1], Points[i], FColor::Magenta, false, 0.5f, 0, 10.0f);
    }
}
void ACelestialBodyActor::ComputeCurrentOrbitElements(
    const FVector& RelPos, const FVector& RelVel, double ParentMass,
    double& OutA, double& OutE, double& OutI, double& OutOmega, double& OutBigOmega, double& OutTrueAnomaly
) const
{
    FVector r = RelPos;
    FVector v = RelVel;
    double mu = 6.67430e-11 * (ParentMass + BodyData.Mass);

    double r_len = r.Size();
    double v_len = v.Size();

    FVector h = FVector::CrossProduct(r, v);
    double h_len = h.Size();

    FVector e_vec = (FVector::CrossProduct(v, h) / mu) - (r / r_len);
    double e = e_vec.Size();

    double energy = v_len * v_len / 2.0 - mu / r_len;
    double a = -mu / (2.0 * energy);

    double i = FMath::Acos(FMath::Clamp(h.Z / h_len, -1.0, 1.0));

    FVector K(0, 0, 1);
    FVector n = FVector::CrossProduct(K, h);
    double n_len = n.Size();

    double Omega = 0.0;
    if (n_len > 1e-8)
    {
        Omega = FMath::Acos(FMath::Clamp(n.X / n_len, -1.0, 1.0));
        if (n.Y < 0) Omega = 2 * PI - Omega;
    }

    double omega = 0.0;
    if (n_len > 1e-8 && e > 1e-8)
    {
        omega = FMath::Acos(FMath::Clamp(FVector::DotProduct(n, e_vec) / (n_len * e), -1.0, 1.0));
        if (e_vec.Z < 0) omega = 2 * PI - omega;
    }

    double nu = 0.0;
    if (e > 1e-8)
    {
        nu = FMath::Acos(FMath::Clamp(FVector::DotProduct(e_vec, r) / (e * r_len), -1.0, 1.0));
        if (FVector::DotProduct(r, v) < 0) nu = 2 * PI - nu;
    }

    OutA = a;
    OutE = e;
    OutI = i;
    OutOmega = omega;
    OutBigOmega = Omega;
    OutTrueAnomaly = nu;
/*
    if (BodyData.Name == "Enigma")
    {
        UE_LOG(LogTemp, Warning, TEXT("Enigma: a = %.6g, e = %.6g, mass = %.6g"), a, e, BodyData.Mass);
    }
*/
}

void ACelestialBodyActor::DrawCurrentOrbitDynamic(UWorld* World, float MetersPerUU, const TArray<ACelestialBodyActor*>& AllBodies)
{
    ACelestialBodyActor* GravBody = FindDominantGravityBody(AllBodies, MetersPerUU);
    if (!GravBody) return;

    FVector RelPos = (GetActorLocation() - GravBody->GetActorLocation()) * MetersPerUU;
    FVector RelVel = (Velocity - GravBody->Velocity) * MetersPerUU;

    double a, e, i, omega, Omega, nu;
    ComputeCurrentOrbitElements(RelPos, RelVel, GravBody->BodyData.Mass, a, e, i, omega, Omega, nu);
/*
    if (BodyData.Name == "Burner")
    {
        UE_LOG(LogTemp, Warning, TEXT("Enigma: a = %.6g, e = %.6g"), a, e);
    }
*/
    TArray<FVector> Points;
    int32 NumPoints = 360;

    // Лямбда для перевода из орбитальных координат в мировые
    auto OrbitalToWorld = [&](double x_orb, double y_orb) -> FVector
    {
        FVector Pos;
        Pos.X = x_orb * (FMath::Cos(Omega) * FMath::Cos(omega) - FMath::Sin(Omega) * FMath::Sin(omega) * FMath::Cos(i))
            - y_orb * (FMath::Cos(Omega) * FMath::Sin(omega) + FMath::Sin(Omega) * FMath::Cos(omega) * FMath::Cos(i));
        Pos.Y = x_orb * (FMath::Sin(Omega) * FMath::Cos(omega) + FMath::Cos(Omega) * FMath::Sin(omega) * FMath::Cos(i))
            - y_orb * (FMath::Sin(Omega) * FMath::Sin(omega) - FMath::Cos(Omega) * FMath::Cos(omega) * FMath::Cos(i));
        Pos.Z = x_orb * (FMath::Sin(omega) * FMath::Sin(i)) + y_orb * (FMath::Cos(omega) * FMath::Sin(i));
        return GravBody->GetActorLocation() + Pos / MetersPerUU;
    };

    if (a > 0.0 && e < 1.0) // Эллипс
    {
        for (int32 idx = 0; idx <= NumPoints; ++idx)
        {
            double theta = 2.0 * PI * idx / NumPoints;
            double r = a * (1 - e * e) / (1 + e * FMath::Cos(theta));
            double x_orb = r * FMath::Cos(theta);
            double y_orb = r * FMath::Sin(theta);
            Points.Add(OrbitalToWorld(x_orb, y_orb));
        }
    }
    //else if (a < 0.0 && e > 1.0) // Гипербола — рисуем предсказанную траекторию
    else if (e > 1.0) // Гипербола — интеграция по главному телу
    {
    // Начальная позиция и скорость относительно главного гравитатора
        FVector Pos = GetActorLocation();
        FVector Vel = Velocity;
    //ACelestialBodyActor* GravBody = FindDominantGravityBody(AllBodies, MetersPerUU);
        if (GravBody)
            Vel = Velocity - GravBody->Velocity;

        int32 NumSteps = 1440; // 24 часа
        float TimeStep = 60.0f;
        Points.Add(Pos);

        for (int32 Step = 0; Step < NumSteps; ++Step)
        {
        //FVector Accel = FVector::ZeroVector;
        //for (ACelestialBodyActor* Other : AllBodies)
        //{
            //if (!Other || Other == this) continue;
            FVector Dir = (GravBody->GetActorLocation() - Pos) * MetersPerUU; // м
            double DistSqr = Dir.SizeSquared();
            if (DistSqr < 1e-6) break;
            double G = 6.67430e-11;
            double Mass = GravBody->BodyData.Mass;
            double Force = G * Mass / DistSqr;
            FVector Accel = Dir.GetSafeNormal() * Force / MetersPerUU; // UU/sec^2
        //}
            Vel += Accel * TimeStep;
            Pos += Vel * TimeStep;

        // Учет движения главного гравитатора
        //if (GravBody)
        //    Pos += GravBody->Velocity * TimeStep;

            Points.Add(Pos);

        // Можно ограничить длину траектории
        //if ((Pos - GravBody->GetActorLocation()).Size() > 1e8) break;
        }
    }
    /*
    else if (a < 0.0 && e > 1.0) // Гипербола
    {
        // Ограничим theta, чтобы не уходить в бесконечность
        double theta_limit = 2.0; // радиан (~115°)
        double r_max = FMath::Abs(a) * 10.0; // ограничение на r

        for (int32 idx = 0; idx < NumPoints; ++idx)
        {
            double theta = FMath::Lerp(-theta_limit, theta_limit, double(idx) / (NumPoints - 1));
            double denom = 1 + e * FMath::Cos(theta);
            if (FMath::Abs(denom) < 1e-6) continue; // избегаем деления на 0

            double r = a * (e * e - 1) / denom;
            if (r < 0 || FMath::Abs(r) > r_max) continue;

            double x_orb = r * FMath::Cos(theta);
            double y_orb = r * FMath::Sin(theta);
            Points.Add(OrbitalToWorld(x_orb, y_orb));
        UE_LOG(LogTemp, Warning, TEXT("2222222222 a = %.6g, e = %.6g"), a, e);
        }
        UE_LOG(LogTemp, Warning, TEXT("name = %s a = %.6g, e = %.6g"),*BodyData.Name , a, e);
    }
        */
    /*
    else if (a < 0.0 && e > 1.0) // Гипербола
    {
        double theta_max = FMath::Acos(-1.0 / e);
        theta_max = FMath::Min(theta_max, PI - 0.01);

        for (int32 idx = 0; idx < NumPoints; ++idx)
        {
            double theta = FMath::Lerp(-theta_max, theta_max, double(idx) / (NumPoints - 1));
            double r = a * (e * e - 1) / (1 + e * FMath::Cos(theta));
            if (r < 0) continue;
            double x_orb = r * FMath::Cos(theta);
            double y_orb = r * FMath::Sin(theta);
            Points.Add(OrbitalToWorld(x_orb, y_orb));
        }
    }
    */
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("!!!!!!!!!!!!: a = %.6g, e = %.6g"), a, e);
        return;
    }
/*
    if (!IsValid(OrbitVisualizer))
    {
        OrbitVisualizer = World->SpawnActor<AOrbitVisualizer>();
    }
    OrbitVisualizer->SetOrbitPoints(Points);
*/

    //UE_LOG(LogTemp, Warning, TEXT("DrawCurrentOrbitDynamic: Points.Num() = %d"), Points.Num());
    
    if (!OrbitDrawer)
    {
        UE_LOG(LogTemp, Error, TEXT("OrbitDrawer is nullptr!"));
        return;
    }

    OrbitDrawer->BeginBatch();
    OrbitDrawer->ClearLines();
    for (int32 iPt = 1; iPt < Points.Num(); ++iPt)
    {
        OrbitDrawer->AddLine(Points[iPt - 1], Points[iPt], FColor(0,255,255), 1.0f);
        //UE_LOG(LogTemp, Warning, TEXT("AddLine: [%s] -> [%s]"),*Points[i - 1].ToString(),*Points[i].ToString());
    }
    OrbitDrawer->EndBatch();
/*    
    for (int32 i = 1; i < Points.Num(); ++i)
    {
        DrawDebugLine(World, Points[i - 1], Points[i], FColor(0,255,255), false, 0.5f, 0, 5.0f);
    }
*/
}
ACelestialBodyActor* ACelestialBodyActor::FindDominantGravityBody(const TArray<ACelestialBodyActor*>& AllBodies, float MetersPerUU) const
{
    // --- Явно задать для Eridil и Bethyr ---
    if (BodyData.Name == "Eridil" || BodyData.Name == "Bethyr")
    {
        for (ACelestialBodyActor* Other : AllBodies)
        {
            if (!Other) continue;
            if (Other->BodyData.Name == "Hellion")
                return Other;
        }
    }

    // 1. Сначала ищем, есть ли тело, внутри сферы Хилла которого мы находимся
    for (ACelestialBodyActor* Other : AllBodies)
    {
        if (!Other || Other == this) continue;
        if (IsInsideHillSphere(Other, MetersPerUU))
            return Other;
    }

    // 2. Если ни в чьей сфере Хилла не находимся — ищем по максимальной силе
    ACelestialBodyActor* Dominant = nullptr;
    double MaxForce = 0.0;

    FVector MyPos = GetActorLocation();

    for (ACelestialBodyActor* Other : AllBodies)
    {
        if (!Other || Other == this) continue;
        FVector Dir = (Other->GetActorLocation() - MyPos) * MetersPerUU; // в метрах
        double DistSqr = Dir.SizeSquared();
        if (DistSqr < 1e-6) continue;
        double G = 6.67430e-11;
        double Force = G * BodyData.Mass * Other->BodyData.Mass / DistSqr;
        if (Force > MaxForce)
        {
            MaxForce = Force;
            Dominant = Other;
        }
    }
    return Dominant;
}
// Проверка: находится ли объект внутри сферы Хилла данного тела
bool ACelestialBodyActor::IsInsideHillSphere(const ACelestialBodyActor* CentralBody, float MetersPerUU) const
{
    if (!CentralBody || !CentralBody->ParentBody) return false;

    // Не позволять спутникам быть главным гравитатором для планет
    const double mass_ratio = 200.0; // Только если масса центрального тела больше
    if (CentralBody->BodyData.Mass < BodyData.Mass * mass_ratio) return false;

    double a = (CentralBody->GetActorLocation() - CentralBody->ParentBody->GetActorLocation()).Size() * MetersPerUU;
    double m = CentralBody->BodyData.Mass;
    double M = CentralBody->ParentBody->BodyData.Mass;

    if (M <= 0.0) return false;

    double rHill = a * FMath::Pow(m / (3.0 * M), 1.0 / 3.0);

    // Если это звезда — увеличиваем сферу влияния
    const double star_hill_multiplier = 3.0;
    if (CentralBody->ParentBody->ParentBody == nullptr)
        rHill *= star_hill_multiplier;

    double r = (GetActorLocation() - CentralBody->GetActorLocation()).Size() * MetersPerUU;

    return r < rHill;
}

void ACelestialBodyActor::DrawPredictedTrajectoryBarnesHut(
    UWorld* World,
    float MetersPerUU,
    float TimeStep,
    int32 NumSteps,
    AGravitySystem* GravitySystem
)
{
    UE_LOG(LogTemp, Warning, TEXT("DrawPredictedTrajectoryBarnesHut %s"), *BodyData.Name);
    if (!GravitySystem || !GravitySystem->RootNode)
        return;

    FVector Pos = GetActorLocation();
    FVector Vel = Velocity;

    TArray<FVector> Points;
    Points.Add(Pos);

    for (int32 Step = 0; Step < NumSteps; ++Step)
    {
        // Считаем ускорение через Barnes-Hut
        FVector Force = FVector::ZeroVector;
        GravitySystem->RootNode->ComputeForce(
            this,
            GravitySystem->BarnesHutTheta,
            GravitySystem->MetersPerUU,
            GravitySystem->SofteningLengthMeters,
            Force
        );

        FVector Accel = Force / BodyData.Mass; // UU/sec^2

        // Эйлеровский шаг (можно заменить на RK4)
        Vel += Accel * TimeStep;
        Pos += Vel * TimeStep;

        Points.Add(Pos);
    }

    for (int32 i = 1; i < Points.Num(); ++i)
    {
        //DrawDebugLine(World, Points[i - 1], Points[i], FColor::Green, false, 0.5f, 0, 5.0f);
        //DrawDebugPoint(World, Pos, 20.0f, FColor::Red, false, 10.0f);
        DrawDebugLine(World, Points[i - 1], Points[i], FColor::Green, false, 10.0f, 0, 10.0f);
    }
}

void ACelestialBodyActor::DrawPredictedTrajectory(UWorld* World, float MetersPerUU, float TimeStep, int32 NumSteps, const TArray<ACelestialBodyActor*>& AllBodies)
{
    //UE_LOG(LogTemp, Warning, TEXT("DrawPredictedTrajectory %s"), *BodyData.Name);
    // Сохраняем начальное положение и скорость
    FVector Pos = GetActorLocation();
    FVector Vel = Velocity;

    TArray<FVector> Points;
    Points.Add(Pos);

    for (int32 Step = 0; Step < NumSteps; ++Step)
    {
        // Считаем ускорение от всех других тел (ньютоновская гравитация)
        FVector Accel = FVector::ZeroVector;
        for (ACelestialBodyActor* Other : AllBodies)
        {
            if (!Other || Other == this) continue;
            FVector Dir = (Other->GetActorLocation() - Pos) * MetersPerUU; // в метрах
            double DistSqr = Dir.SizeSquared();
            if (DistSqr < 1e-6) continue;
            double G = 6.67430e-11;
            double Mass = Other->BodyData.Mass;
            double Force = G * Mass / DistSqr;
            Accel += Dir.GetSafeNormal() * Force / MetersPerUU; // обратно в UU/sec^2
        }

        // Интегрируем (Эйлер, для предсказания достаточно)
        Vel += Accel * TimeStep;
        Pos += Vel * TimeStep;

        Points.Add(Pos);
    }

    // Рисуем линию
    for (int32 i = 1; i < Points.Num(); ++i)
    {
        DrawDebugLine(World, Points[i - 1], Points[i], FColor::Red, false, 0.5f, 0, 5.0f);
    }
}

void ACelestialBodyActor::SetInitialStateByOrbit(double SimulationTime, float MetersPerUU)
{
    if (!ParentBody || BodyData.SemiMajorAxis <= 0.0)
        return;
    FVector Pos, Vel;
    ComputeOrbitPositionAndVelocity(SimulationTime, MetersPerUU, Pos, Vel);
    SetActorLocation(ParentBody->GetActorLocation() + Pos / MetersPerUU);
    Velocity = Vel / MetersPerUU;
    if (ParentBody)
    {
        Velocity += ParentBody->Velocity;
    }
}

void ACelestialBodyActor::ComputeOrbitPositionAndVelocity(
    double SimulationTime, float MetersPerUU,
    FVector& OutPosition, FVector& OutVelocity
) const
{
    if (!ParentBody || BodyData.SemiMajorAxis <= 0.0)
    {
        OutPosition = FVector::ZeroVector;
        OutVelocity = FVector::ZeroVector;
        return;
    }
    double a = BodyData.SemiMajorAxis;
    double e = BodyData.Eccentricity;
    double i = FMath::DegreesToRadians(BodyData.Inclination);
    double omega = FMath::DegreesToRadians(BodyData.ArgumentOfPeriapsis);
    double Omega = FMath::DegreesToRadians(BodyData.LongitudeOfAscendingNode);
    double mu = 6.67430e-11 * (ParentBody->BodyData.Mass + BodyData.Mass);
    double n = FMath::Sqrt(mu / FMath::Pow(a, 3));
    double M = n * SimulationTime;
    double E = M;
    for (int iter = 0; iter < 10; ++iter)
        E = E - (E - e * FMath::Sin(E) - M) / (1 - e * FMath::Cos(E));
    double v = 2.0 * FMath::Atan2(FMath::Sqrt(1 + e) * FMath::Sin(E / 2), FMath::Sqrt(1 - e) * FMath::Cos(E / 2));
    double r = a * (1 - e * FMath::Cos(E));
    double x_orb = r * FMath::Cos(v);
    double y_orb = r * FMath::Sin(v);
    double vx_orb = -FMath::Sqrt(mu / (a * (1 - e * e))) * FMath::Sin(E);
    double vy_orb = FMath::Sqrt(mu / (a * (1 - e * e))) * FMath::Sqrt(1 - e * e) * FMath::Cos(E);
    // Переход в мировые координаты (позиция)
    OutPosition.X = x_orb * (FMath::Cos(Omega) * FMath::Cos(omega) - FMath::Sin(Omega) * FMath::Sin(omega) * FMath::Cos(i))
        - y_orb * (FMath::Cos(Omega) * FMath::Sin(omega) + FMath::Sin(Omega) * FMath::Cos(omega) * FMath::Cos(i));
    OutPosition.Y = x_orb * (FMath::Sin(Omega) * FMath::Cos(omega) + FMath::Cos(Omega) * FMath::Sin(omega) * FMath::Cos(i))
        - y_orb * (FMath::Sin(Omega) * FMath::Sin(omega) - FMath::Cos(Omega) * FMath::Cos(omega) * FMath::Cos(i));
    OutPosition.Z = x_orb * (FMath::Sin(omega) * FMath::Sin(i)) + y_orb * (FMath::Cos(omega) * FMath::Sin(i));
    // Переход в мировые координаты (скорость)
    OutVelocity.X = vx_orb * (FMath::Cos(Omega) * FMath::Cos(omega) - FMath::Sin(Omega) * FMath::Sin(omega) * FMath::Cos(i))
        - vy_orb * (FMath::Cos(Omega) * FMath::Sin(omega) + FMath::Sin(Omega) * FMath::Cos(omega) * FMath::Cos(i));
    OutVelocity.Y = vx_orb * (FMath::Sin(Omega) * FMath::Cos(omega) + FMath::Cos(Omega) * FMath::Sin(omega) * FMath::Cos(i))
        - vy_orb * (FMath::Sin(Omega) * FMath::Sin(omega) - FMath::Cos(Omega) * FMath::Cos(omega) * FMath::Cos(i));
    OutVelocity.Z = vx_orb * (FMath::Sin(omega) * FMath::Sin(i)) + vy_orb * (FMath::Cos(omega) * FMath::Sin(i));
}

void ACelestialBodyActor::UpdateRotationBySimTime(double SimulationTime)
{
    if (BodyData.RotationPeriod > 0.0)
    {
        // Сколько прошло "дней" с начала симуляции
        double Days = SimulationTime / BodyData.RotationPeriod;
        // Угол в градусах (можно добавить InitialRotationAngle если нужно)
        float Angle = FMath::Fmod(360.0 * Days, 360.0f);
        MeshComponent->SetRelativeRotation(FRotator(0.0f, Angle, 0.0f));
    }
}

void ACelestialBodyActor::DestroyBody()
{
    if (OrbitVisualizer)
    {
        OrbitVisualizer->Destroy();
        OrbitVisualizer = nullptr;
    }
    Destroy();
}

// --- Историческая траектория ---

void ACelestialBodyActor::AddTrajectoryPoint(const FVector& Point)
{
    TrajectoryPoints.Add(Point);
    if (TrajectoryPoints.Num() > MaxTrajectoryPoints)
    {
        TrajectoryPoints.RemoveAt(0);
    }
}

void ACelestialBodyActor::DrawTrajectory(UWorld* World)
{
    for (int32 i = 1; i < TrajectoryPoints.Num(); ++i)
    {
        DrawDebugLine(World, TrajectoryPoints[i - 1], TrajectoryPoints[i], FColor::Yellow, false, 0.5f, 0, 5.0f);
    }
}

#if WITH_EDITOR
void ACelestialBodyActor::PostEditMove(bool bFinished)
{
    Super::PostEditMove(bFinished);
    if (bFinished)
    {
        TrajectoryPoints.Empty();
        AddTrajectoryPoint(GetActorLocation());
    }
}
#endif