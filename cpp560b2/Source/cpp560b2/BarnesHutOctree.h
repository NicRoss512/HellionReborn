#pragma once
#include "CoreMinimal.h"
class ACelestialBodyActor;

class FOctreeNode
{
public:
    FOctreeNode(const FVector& InCenter,
                double InHalfSize,
                int InDepth = 0,
                int InMaxDepth = 18,
                int InLeafCapacity = 8,
                double InMinHalfSizeUU = 1e-6);

    ~FOctreeNode();

    void Insert(ACelestialBodyActor* InBody);
    void ComputeMassDistribution();

    // OutForce возвращается в "Ньютонах, делённых на MetersPerUU",
    // чтобы после деления на массу получить ускорение в UU/sec^2.
    void ComputeForce(ACelestialBodyActor* Target,
                      double Theta,
                      double MetersPerUU,
                      double SofteningLengthMeters,
                      FVector& OutForce);

private:
    FVector Center;             // FVector (double в UE5)
    double  HalfSize;           // UU
    double  Mass;               // kg
    FVector MassCenter;         // UU

    // Вместо одного Body — список тел в листе
    TArray<ACelestialBodyActor*> Bodies;

    FOctreeNode* Children[8];

    // Параметры построения
    int    Depth;
    int    MaxDepth;
    int    LeafCapacity;
    double MinHalfSizeUU;

    int  GetChildIndex(const FVector& Pos) const;
    void CreateChildren();
    bool IsLeaf() const { return Children[0] == nullptr; }
    bool ContainsPoint(const FVector& P) const
    {
        const double dx = FMath::Abs(P.X - Center.X);
        const double dy = FMath::Abs(P.Y - Center.Y);
        const double dz = FMath::Abs(P.Z - Center.Z);
        return (dx <= HalfSize && dy <= HalfSize && dz <= HalfSize);
    }
};