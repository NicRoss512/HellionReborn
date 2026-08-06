#include "BarnesHutOctree.h"
#include "CelestialBodyActor.h"
#include <cmath>

FOctreeNode::FOctreeNode(const FVector& InCenter, double InHalfSize, int InDepth, int InMaxDepth, int InLeafCapacity, double InMinHalfSizeUU)
    : Center(InCenter)
    , HalfSize(InHalfSize)
    , Mass(0.0)
    , MassCenter(FVector::ZeroVector)
    , Depth(InDepth)
    , MaxDepth(InMaxDepth)
    , LeafCapacity(InLeafCapacity)
    , MinHalfSizeUU(InMinHalfSizeUU)
{
    for (int i=0;i<8;++i) Children[i]=nullptr;
}

FOctreeNode::~FOctreeNode()
{
    for (int i = 0; i < 8; ++i)
    {
        if (Children[i]) { delete Children[i]; Children[i] = nullptr; }
    }
}

int FOctreeNode::GetChildIndex(const FVector& Pos) const
{
    int Idx = 0;
    if (Pos.X > Center.X) Idx |= 1;
    if (Pos.Y > Center.Y) Idx |= 2;
    if (Pos.Z > Center.Z) Idx |= 4;
    return Idx;
}

void FOctreeNode::CreateChildren()
{
    for (int i = 0; i < 8; ++i)
    {
        const FVector Offset(
            (i & 1) ? 0.5 : -0.5,
            (i & 2) ? 0.5 : -0.5,
            (i & 4) ? 0.5 : -0.5
        );
        const FVector ChildCenter = Center + Offset * HalfSize;
        Children[i] = new FOctreeNode(ChildCenter, HalfSize * 0.5, Depth + 1, MaxDepth, LeafCapacity, MinHalfSizeUU);
    }
}

void FOctreeNode::Insert(ACelestialBodyActor* InBody)
{
    if (!InBody) return;

    // Если лист — попытаться положить сюда
    if (IsLeaf())
    {
        Bodies.Add(InBody);

        const bool bCanSubdivide =
            (Bodies.Num() > LeafCapacity) &&
            (Depth < MaxDepth) &&
            (HalfSize > MinHalfSizeUU);

        if (bCanSubdivide)
        {
            CreateChildren();
            // Разнести тела по детям
            for (ACelestialBodyActor* B : Bodies)
            {
                const int Idx = GetChildIndex(B->GetActorLocation());
                Children[Idx]->Insert(B);
            }
            Bodies.Empty();
        }
        return;
    }

    // Внутренний узел — вниз
    const int Idx = GetChildIndex(InBody->GetActorLocation());
    Children[Idx]->Insert(InBody);
}

void FOctreeNode::ComputeMassDistribution()
{
    Mass = 0.0;
    MassCenter = FVector::ZeroVector;

    if (IsLeaf())
    {
        for (ACelestialBodyActor* B : Bodies)
        {
            const double m = B->BodyData.Mass;
            Mass += m;
            MassCenter += B->GetActorLocation() * m;
        }
        if (Mass > 0.0) MassCenter /= Mass;
        return;
    }

    for (int i=0;i<8;++i)
    {
        if (Children[i])
        {
            Children[i]->ComputeMassDistribution();
            Mass += Children[i]->Mass;
            MassCenter += Children[i]->MassCenter * Children[i]->Mass;
        }
    }
    if (Mass > 0.0) MassCenter /= Mass;
}

void FOctreeNode::ComputeForce(ACelestialBodyActor* Target,
                               double Theta,
                               double MetersPerUU,
                               double SofteningLengthMeters,
                               FVector& OutForce)
{
    if (!Target || Mass <= 0.0) return;

    // Вектор от Target к центру масс узла (в UU и метрах)
    const FVector rUU = MassCenter - Target->GetActorLocation();
    const FVector r_m = rUU * MetersPerUU;
    const double  r2  = static_cast<double>(r_m.SizeSquared());
    const double  eps2 = SofteningLengthMeters * SofteningLengthMeters;

    const double distSoft = FMath::Sqrt(r2 + eps2);
    const double nodeSize_m = (2.0 * HalfSize) * MetersPerUU;

    // Если узел содержит Target — никогда не приближать, раскрываем вниз
    const bool bContainsTarget = ContainsPoint(Target->GetActorLocation());

    // Лист: суммировать попарно
    if (IsLeaf())
    {
        constexpr double G = 6.67430e-11;
        for (ACelestialBodyActor* B : Bodies)
        {
            if (B == Target) continue;
            const FVector drUU = B->GetActorLocation() - Target->GetActorLocation();
            const FVector dr_m = drUU * MetersPerUU;
            const double  d2   = static_cast<double>(dr_m.SizeSquared());
            const double  inv  = 1.0 / FMath::Sqrt(d2 + eps2);
            const double  inv3 = inv * inv * inv;
            const double  coeff = G * Target->BodyData.Mass * B->BodyData.Mass * inv3;
            const FVector F_N = dr_m * coeff; // Ньютон
            OutForce += F_N / MetersPerUU;    // "Ньютон / MetersPerUU"
        }
        return;
    }

    // Критерий Барнс–Хата
    if (!bContainsTarget && (nodeSize_m / distSoft) < Theta)
    {
        // Приближаем целым узлом (Plummer)
        constexpr double G = 6.67430e-11;
        const double inv  = 1.0 / distSoft;
        const double inv3 = inv * inv * inv;
        const double coeff = G * Target->BodyData.Mass * Mass * inv3;
        const FVector F_N = r_m * coeff;
        OutForce += F_N / MetersPerUU;
        return;
    }

    // Иначе — раскрываем дальше
    for (int i=0;i<8;++i)
        if (Children[i]) Children[i]->ComputeForce(Target, Theta, MetersPerUU, SofteningLengthMeters, OutForce);
}