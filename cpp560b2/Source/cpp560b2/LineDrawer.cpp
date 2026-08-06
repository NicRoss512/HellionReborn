#include "LineDrawer.h"
#include "PrimitiveViewRelevance.h"
#include "SceneManagement.h"

ULineDrawer::ULineDrawer()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetCollisionEnabled(ECollisionEnabled::NoCollision);
    bHiddenInGame = false;
    SetCastShadow(false);
}

void ULineDrawer::AddLine(const FVector& Start, const FVector& End, FColor Color, float Thickness)
{
    FLineDrawerLine Line{Start, End, Color, Thickness};
    Lines.Add(Line);
    if (!bIsBatching)
    {
        MarkRenderStateDirty();
    }
}

void ULineDrawer::ClearLines()
{
    Lines.Empty();
    if (!bIsBatching)
    {
        MarkRenderStateDirty();
    }
}

void ULineDrawer::BeginBatch()
{
    bIsBatching = true;
}

void ULineDrawer::EndBatch()
{
    bIsBatching = false;
    MarkRenderStateDirty();
}

void ULineDrawer::SetLines(const TArray<FLineDrawerLine>& InLines)
{
    Lines = InLines;
    MarkRenderStateDirty();
}

class FLineDrawerSceneProxy : public FPrimitiveSceneProxy
{
public:
    FLineDrawerSceneProxy(const ULineDrawer* Component)
        : FPrimitiveSceneProxy(Component)
        , LinesCopy(Component->GetLines())
    {}

    virtual void GetDynamicMeshElements(const TArray<const FSceneView*>& Views, const FSceneViewFamily& ViewFamily,
        uint32 VisibilityMap, FMeshElementCollector& Collector) const override
    {
        for (int32 ViewIndex = 0; ViewIndex < Views.Num(); ViewIndex++)
        {
            if (VisibilityMap & (1 << ViewIndex))
            {
                FPrimitiveDrawInterface* PDI = Collector.GetPDI(ViewIndex);
                for (const FLineDrawerLine& Line : LinesCopy)
                {
                    PDI->DrawLine(Line.Start, Line.End, Line.Color, SDPG_World, Line.Thickness, 0.0f, true);
                }
            }
        }
    }

    virtual FPrimitiveViewRelevance GetViewRelevance(const FSceneView* View) const override
    {
        FPrimitiveViewRelevance Result;
        Result.bDrawRelevance = IsShown(View);
        Result.bDynamicRelevance = true;
        Result.bOpaque = false;
        return Result;
    }

    virtual uint32 GetMemoryFootprint(void) const override { return(sizeof(*this) + GetAllocatedSize()); }
    uint32 GetAllocatedSize(void) const { return(FPrimitiveSceneProxy::GetAllocatedSize()); }

    virtual SIZE_T GetTypeHash() const override { return reinterpret_cast<SIZE_T>(this); }

private:
    TArray<FLineDrawerLine> LinesCopy;
};

FPrimitiveSceneProxy* ULineDrawer::CreateSceneProxy()
{
    return new FLineDrawerSceneProxy(this);
}

FBoxSphereBounds ULineDrawer::CalcBounds(const FTransform& LocalToWorld) const
{
    if (Lines.Num() == 0)
    {
        return FBoxSphereBounds(FSphere(FVector::ZeroVector, 1.0f));
    }
    FBox Box(ForceInit);
    for (const FLineDrawerLine& Line : Lines)
    {
        Box += Line.Start;
        Box += Line.End;
    }
    return FBoxSphereBounds(Box);
}