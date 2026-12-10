#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CelestialBodyData.h"
#include "GravitySystem.h"
#include "SpawnObject.h"
#include "GravityTestSuite.h"
#include "Start.generated.h"

class ARocketActor;
class ANavCam_bp;

UCLASS()
class CPP560B2_API AStart : public AActor
{
    GENERATED_BODY()

public:
    AStart();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    // Путь к JSON-файлу (можно задать в редакторе)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
    FString JsonFileName = TEXT("SolarSystem_hcb.json");

    // Масштаб: сколько метров в одном Unreal Unit
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
    float MetersPerUU = 1.0f; // 1000000.0f;

    // Визуальный масштаб радиусов (1.0 = реальный)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
    float VisualScale = 1.0f;

    // Система гравитации
    UPROPERTY()
    AGravitySystem *GravitySystem;

    // Массив данных тел
    UPROPERTY()
    TArray<FCelestialBodyData> CelestialBodies;

    // Карта GUID -> Actor
    TMap<int32, ACelestialBodyActor *> GuidToActor;

    // Загрузка данных из JSON
    bool LoadCelestialBodies();

    // Спавн тел и построение иерархии
    void SpawnCelestialBodies();

    // Установка начальных позиций
    void SetupInitialPositions();

    //
    UPROPERTY()
    ARocketActor *RocketRef = nullptr;

    UPROPERTY()
    ANavCam_bp *NavCamRef = nullptr;

    bool bUsingNavCam = false;

    UPROPERTY(EditAnywhere, Category="Config|Camera")
    TSubclassOf<ANavCam_bp> NavCamClass = nullptr; // назначь BP-класс в эдиторе

    // Переключение камер/управления
    void SwitchToRocket();
    void SwitchToNavCam();

    // TestSuite
    UPROPERTY()
    UGravityTestSuite *TestSuite = nullptr;
    UPROPERTY(EditAnywhere, Category = "Tests")
    bool bRunTestsOnStart = true;
};