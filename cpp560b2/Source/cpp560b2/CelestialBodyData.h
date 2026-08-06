#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "CelestialBodyData.generated.h"

USTRUCT(BlueprintType)
struct FAsteroidResource
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Type = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Min = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Max = 0.0f;
};

USTRUCT(BlueprintType)
struct FCelestialBodyData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 GUID = -1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Name;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 ParentGUID = -1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    double Mass = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    double Radius = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    double RotationPeriod = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    double Eccentricity = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    double SemiMajorAxis = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    double Inclination = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    double ArgumentOfPeriapsis = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    double LongitudeOfAscendingNode = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString PlanetsPrefabPath;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString MainCameraPrefabPath;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString NavigationPrefabPath;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float AsteroidGasBurstTimeMin = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float AsteroidGasBurstTimeMax = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<FAsteroidResource> AsteroidResources;
};