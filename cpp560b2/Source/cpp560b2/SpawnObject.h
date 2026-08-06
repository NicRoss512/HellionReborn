#pragma once

#include "CoreMinimal.h"
#include "CelestialBodyData.h"
#include "CelestialBodyActor.h"
class ARocketActor;

class CPP560B2_API FSpawnObject
{
public:
    static ACelestialBodyActor* SpawnCelestialBody(UWorld* World, const FCelestialBodyData& Data, float MetersPerUU, float VisualScale = 1.0f);

    //спавн ракеты/обломков
    static ARocketActor* SpawnRocket(UWorld* World,
                                     const FCelestialBodyData& Data,
                                     float MetersPerUU,
                                     float VisualScale,
                                     ACelestialBodyActor* ParentBody,
                                     bool bPlayerControlled);
};
