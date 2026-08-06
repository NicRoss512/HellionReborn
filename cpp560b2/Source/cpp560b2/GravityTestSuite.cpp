#include "GravityTestSuite.h"
#include "BarnesHutOctree.h"
#include "CelestialBodyActor.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"

static constexpr double Ggrav = 6.67430e-11;

void UGravityTestSuite::PrintLine(const FString &S, FColor C)
{
    UE_LOG(LogTemp, Log, TEXT("%s"), *S);
    if (GEngine)
        GEngine->AddOnScreenDebugMessage(-1, 8.0f, C, S);
}

FVector UGravityTestSuite::DirectForcePlummer_NperUU(const FVector &posUU,
                                                     const ACelestialBodyActor *Target,
                                                     const TArray<ACelestialBodyActor *> &Bodies,
                                                     double MetersPerUU,
                                                     double Eps_m)
{
    FVector F_sum = FVector::ZeroVector;
    const double mt = Target->BodyData.Mass;
    for (auto *B : Bodies)
    {
        if (!B || B == Target)
            continue;
        const FVector drUU = B->GetActorLocation() - posUU;
        const FVector dr_m = drUU * MetersPerUU;
        const double d2 = static_cast<double>(dr_m.SizeSquared());
        const double inv = 1.0 / FMath::Sqrt(d2 + Eps_m * Eps_m);
        const double inv3 = inv * inv * inv;
        const double coeff = Ggrav * mt * B->BodyData.Mass * inv3;
        const FVector F_N = dr_m * coeff;
        F_sum += F_N / MetersPerUU;
    }
    return F_sum;
}

FPhysicsTestResult UGravityTestSuite::Test_BH_vs_Direct(UWorld *World, int32 N, double BoxHalfUU, double MetersPerUU, double Eps, double Theta)
{
    FPhysicsTestResult R;
    R.Name = TEXT("BH vs Direct (Plummer)");
    TArray<ACelestialBodyActor *> Bodies;
    Bodies.Reserve(N);

    // Спавним тестовые тела (не добавляем в GravitySystem — просто акторы)
    FActorSpawnParameters P;
    P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    for (int32 i = 0; i < N; ++i)
    {
        ACelestialBodyActor *B = World->SpawnActor<ACelestialBodyActor>(FVector::ZeroVector, FRotator::ZeroRotator, P);
        if (!B)
            continue;
        B->BodyData.Mass = FMath::FRandRange(1e15, 1e20);
        const FVector pos(FMath::FRandRange(-BoxHalfUU, BoxHalfUU),
                          FMath::FRandRange(-BoxHalfUU, BoxHalfUU),
                          FMath::FRandRange(-BoxHalfUU, BoxHalfUU));
        B->SetActorLocation(pos);
        B->SetActorHiddenInGame(true);
        B->SetActorEnableCollision(false);
        Bodies.Add(B);
    }

    // Строим дерево
    FVector Min(FLT_MAX), Max(-FLT_MAX);
    for (auto *B : Bodies)
    {
        const FVector Ppos = B->GetActorLocation();
        Min.X = FMath::Min(Min.X, Ppos.X);
        Min.Y = FMath::Min(Min.Y, Ppos.Y);
        Min.Z = FMath::Min(Min.Z, Ppos.Z);
        Max.X = FMath::Max(Max.X, Ppos.X);
        Max.Y = FMath::Max(Max.Y, Ppos.Y);
        Max.Z = FMath::Max(Max.Z, Ppos.Z);
    }
    FVector Center = (Min + Max) * 0.5;
    double HalfSize = 0.5 * static_cast<double>((Max - Min).GetMax());
    HalfSize = FMath::Max(HalfSize, 1.0);
    HalfSize *= 1.1;
    FOctreeNode *Root = new FOctreeNode(Center, HalfSize, 0, 18, 8, 1e-6);
    for (auto *B : Bodies)
        Root->Insert(B);
    Root->ComputeMassDistribution();

    // Сравниваем силы
    double maxRelErr = 0.0;
    for (auto *T : Bodies)
    {
        FVector F_bh = FVector::ZeroVector;
        Root->ComputeForce(T, Theta, MetersPerUU, Eps, F_bh);

        const FVector F_dir = DirectForcePlummer_NperUU(T->GetActorLocation(), T, Bodies, MetersPerUU, Eps);

        const double num = (F_bh - F_dir).Size();
        const double den = FMath::Max(F_dir.Size(), 1e-12);
        const double rel = num / den;
        maxRelErr = FMath::Max(maxRelErr, rel);
    }

    // Уборка
    delete Root;
    for (auto *B : Bodies)
    {
        if (IsValid(B))
            B->Destroy();
    }

    R.Value = maxRelErr;
    R.Threshold = 0.03; // 3% при Theta~0.5 обычно достижимо
    R.Units = TEXT("rel.err");
    R.bPassed = (maxRelErr <= R.Threshold);
    R.Details = FString::Printf(TEXT("max relative error = %.4f (tol=%.4f), N=%d"), maxRelErr, R.Threshold, N);
    return R;
}

FPhysicsTestResult UGravityTestSuite::Test_EnergyConservation_TwoBody(double m1, double m2, double r0, double eps, double simTime, double dt)
{
    FPhysicsTestResult R;
    R.Name = TEXT("Energy conservation (2-body RK4, Plummer)");

    // Центр масс в (0,0,0), расстояние r0 по оси X
    FVector r1(-r0 * m2 / (m1 + m2), 0, 0);
    FVector r2(r0 * m1 / (m1 + m2), 0, 0);

    // Круговая орбита: угловая скорость
    const double w = FMath::Sqrt(Ggrav * (m1 + m2) / FMath::Pow(r0, 3));
    FVector v1(0, -w * r1.X, 0); // перпендикулярно, по оси Y
    FVector v2(0, -w * r2.X, 0);

    auto accel = [&](const FVector &ra, const FVector &rb, double mb) -> FVector
    {
        const FVector dr = rb - ra;
        const double d2 = static_cast<double>(dr.SizeSquared());
        const double inv = 1.0 / FMath::Sqrt(d2 + eps * eps);
        const double inv3 = inv * inv * inv;
        return dr * (Ggrav * mb * inv3); // м/с^2
    };

    auto energy = [&](const FVector &r1, const FVector &v1, const FVector &r2, const FVector &v2) -> double
    {
        const double K = 0.5 * m1 * static_cast<double>(v1.SizeSquared()) + 0.5 * m2 * static_cast<double>(v2.SizeSquared());
        const double d = FMath::Sqrt(static_cast<double>((r2 - r1).SizeSquared()) + eps * eps);
        const double U = -Ggrav * m1 * m2 / d;
        return K + U;
    };

    const double E0 = energy(r1, v1, r2, v2);
    double t = 0.0;
    while (t < simTime)
    {
        // RK4
        FVector k1v1 = v1;
        FVector k1a1 = accel(r1, r2, m2);
        FVector k1v2 = v2;
        FVector k1a2 = accel(r2, r1, m1);

        FVector r1_2 = r1 + k1v1 * (dt * 0.5);
        FVector v1_2 = v1 + k1a1 * (dt * 0.5);
        FVector r2_2 = r2 + k1v2 * (dt * 0.5);
        FVector v2_2 = v2 + k1a2 * (dt * 0.5);

        FVector k2v1 = v1_2;
        FVector k2a1 = accel(r1_2, r2_2, m2);
        FVector k2v2 = v2_2;
        FVector k2a2 = accel(r2_2, r1_2, m1);

        FVector r1_3 = r1 + k2v1 * (dt * 0.5);
        FVector v1_3 = v1 + k2a1 * (dt * 0.5);
        FVector r2_3 = r2 + k2v2 * (dt * 0.5);
        FVector v2_3 = v2 + k2a2 * (dt * 0.5);

        FVector k3v1 = v1_3;
        FVector k3a1 = accel(r1_3, r2_3, m2);
        FVector k3v2 = v2_3;
        FVector k3a2 = accel(r2_3, r1_3, m1);

        FVector r1_4 = r1 + k3v1 * dt;
        FVector v1_4 = v1 + k3a1 * dt;
        FVector r2_4 = r2 + k3v2 * dt;
        FVector v2_4 = v2 + k3a2 * dt;

        FVector k4v1 = v1_4;
        FVector k4a1 = accel(r1_4, r2_4, m2);
        FVector k4v2 = v2_4;
        FVector k4a2 = accel(r2_4, r1_4, m1);

        r1 = r1 + (dt / 6.0) * (k1v1 + 2.0 * k2v1 + 2.0 * k3v1 + k4v1);
        v1 = v1 + (dt / 6.0) * (k1a1 + 2.0 * k2a1 + 2.0 * k3a1 + k4a1);

        r2 = r2 + (dt / 6.0) * (k1v2 + 2.0 * k2v2 + 2.0 * k3v2 + k4v2);
        v2 = v2 + (dt / 6.0) * (k1a2 + 2.0 * k2a2 + 2.0 * k3a2 + k4a2);

        t += dt;
    }

    const double E1 = energy(r1, v1, r2, v2);
    const double rel = FMath::Abs(E1 - E0) / FMath::Max(FMath::Abs(E0), 1e-20);

    R.Value = rel;
    R.Threshold = 1e-4; // 0.01% за 1 период — для RK4 реалистично
    R.Units = TEXT("rel.err");
    R.bPassed = (rel <= R.Threshold);
    R.Details = FString::Printf(TEXT("Energy drift = %.3e (tol=%.1e)"), rel, R.Threshold);
    return R;
}

FPhysicsTestResult UGravityTestSuite::Test_MomentumConservation_ThreeBody(double eps_m, double simTime_s, double dt_s)
{
    FPhysicsTestResult R;
    R.Name = TEXT("Momentum conservation (3-body, Plummer)");

    struct B
    {
        FVector r;
        FVector v;
        double m;
    };
    TArray<B> bodies;
    bodies.Add({FVector(-1000e3, 0, 0), FVector(0, 500, 0), 5e22});
    bodies.Add({FVector(1000e3, 0, 0), FVector(0, -500, 0), 5e22});
    bodies.Add({FVector(0, 1e6, 0), FVector(-400, 0, 0), 1e22});

    auto Momentum = [&]() -> FVector
    {
        FVector p = FVector::ZeroVector;
        for (const auto &b : bodies)
            p += b.v * b.m;
        return p;
    };

    const FVector p0 = Momentum();

    // Попарные ускорения (обеспечивает равные и противоположные силы)
    auto ComputeA = [&](const TArray<B> &s, TArray<FVector> &outA)
    {
        const int n = s.Num();
        outA.SetNumZeroed(n);
        for (int i = 0; i < n; ++i)
        {
            for (int j = i + 1; j < n; ++j)
            {
                const FVector dr = s[j].r - s[i].r;
                const double d2 = static_cast<double>(dr.SizeSquared());
                const double inv = 1.0 / FMath::Sqrt(d2 + eps_m * eps_m);
                const double inv3 = inv * inv * inv;
                const double c = Ggrav * inv3; // общий множитель
                outA[i] += dr * (c * s[j].m);  // a_i = G * m_j * r / (r^2 + eps^2)^(3/2)
                outA[j] -= dr * (c * s[i].m);  // a_j = -G * m_i * r / (r^2 + eps^2)^(3/2)
            }
        }
    };

    // Симплектический leapfrog (velocity Verlet)
    TArray<FVector> a;
    ComputeA(bodies, a);

    double t = 0.0;
    while (t < simTime_s)
    {
        // v(t + dt/2)
        for (int i = 0; i < bodies.Num(); ++i)
            bodies[i].v += a[i] * (dt_s * 0.5);

        // r(t + dt)
        for (int i = 0; i < bodies.Num(); ++i)
            bodies[i].r += bodies[i].v * dt_s;

        // a(t + dt)
        ComputeA(bodies, a);

        // v(t + dt)
        for (int i = 0; i < bodies.Num(); ++i)
            bodies[i].v += a[i] * (dt_s * 0.5);

        t += dt_s;
    }

    const FVector p1 = Momentum();
    const double drift = (p1 - p0).Size() / FMath::Max(p0.Size(), 1e-12); // относит. дрейф к начальному импульсу

    R.Value = drift;
    R.Threshold = 5e-10; // импульс должен сохраняться практически до округления
    R.Units = TEXT("rel.err");
    R.bPassed = (drift <= R.Threshold);
    R.Details = FString::Printf(TEXT("Momentum drift = %.3e"), drift);
    return R;
}

void UGravityTestSuite::RunAll(UWorld *World, double MetersPerUU, double SofteningMeters, double Theta)
{
    TArray<FPhysicsTestResult> Results;

    Results.Add(Test_BH_vs_Direct(World, 50, /*HalfUU*/ 1e6, MetersPerUU, SofteningMeters, Theta));
    const double r0 = 7.0e7; // 70 000 км
    const double m1 = 5.0e24, m2 = 7.0e22;
    const double w = FMath::Sqrt(Ggrav * (m1 + m2) / FMath::Pow(r0, 3));
    const double T = 2.0 * PI / w;
    Results.Add(Test_EnergyConservation_TwoBody(m1, m2, r0, SofteningMeters, T, T / 4000.0));
    Results.Add(Test_MomentumConservation_ThreeBody(SofteningMeters, 3600.0, 0.5));

    PrintLine(TEXT("==== Gravity Test Suite ===="), FColor::Yellow);
    for (const auto &R : Results)
    {
        const FString s = FString::Printf(TEXT("[%s] %s  value=%.3e %s  tol=%.3e  (%s)"),
                                          R.bPassed ? TEXT("PASS") : TEXT("FAIL"),
                                          *R.Name, R.Value, *R.Units, R.Threshold, *R.Details);
        PrintLine(s, R.bPassed ? FColor::Green : FColor::Red);
    }
}
