#pragma once

#include "CoreMinimal.h"
#include "Components/PrimitiveComponent.h"
#include "LineDrawer.generated.h"

USTRUCT()
struct FLineDrawerLine
{
    GENERATED_BODY()
    FVector Start;
    FVector End;
    FColor  Color;
    float   Thickness;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ULineDrawer : public UPrimitiveComponent
{
    GENERATED_BODY()

public:
    ULineDrawer();

    // Добавляет одну линию. Если не в батче — сразу триггерит перестройку рендера.
    UFUNCTION(BlueprintCallable, Category="LineDrawer")
    void AddLine(const FVector& Start, const FVector& End, FColor Color = FColor::White, float Thickness = 2.0f);

    // Очищает линии. Если не в батче — сразу перестройка.
    UFUNCTION(BlueprintCallable, Category="LineDrawer")
    void ClearLines();

    // Начать батч (отложенные обновления рендера)
    void BeginBatch();

    // Завершить батч (одна перестройка рендера)
    void EndBatch();

    // Полная замена буфера линий одним вызовом
    void SetLines(const TArray<FLineDrawerLine>& InLines);

    const TArray<FLineDrawerLine>& GetLines() const { return Lines; }

protected:
    virtual FPrimitiveSceneProxy* CreateSceneProxy() override;
    virtual int32 GetNumMaterials() const override { return 0; }
    virtual FBoxSphereBounds CalcBounds(const FTransform& LocalToWorld) const override;

private:
    TArray<FLineDrawerLine> Lines;
    bool bIsBatching = false;
};