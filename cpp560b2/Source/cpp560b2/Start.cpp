#include "Start.h"
#include "RealisticSunMaterialGenerator.h"
#include "RealisticSunModule.h"
#include "RealisticSunActor.h"     
#include "JsonLoader.h"
#include "SpawnObject.h"
#include "GravitySystem.h"
#include "RocketActor.h"
#include "NavCam_bp.h"
#include "HellionActor.h"
#include "MaterialBuilderPanel.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/Paths.h"

AStart::AStart()
{
    PrimaryActorTick.bCanEverTick = true;
    GravitySystem = nullptr;
}

void AStart::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (APlayerController *PC = GetWorld()->GetFirstPlayerController())
    {
        if (PC->WasInputKeyJustPressed(EKeys::T))
        {
            if (!TestSuite)
                TestSuite = NewObject<UGravityTestSuite>(this);
            if (TestSuite && GravitySystem)
            {
                TestSuite->RunAll(GetWorld(),
                                  (double)GravitySystem->MetersPerUU,
                                  (double)GravitySystem->SofteningLengthMeters,
                                  (double)GravitySystem->BarnesHutTheta);
            }
        }

        if (APlayerController *PC = GetWorld()->GetFirstPlayerController())
        {
            if (PC->WasInputKeyJustPressed(EKeys::M))
            {
                if (bUsingNavCam)
                    SwitchToRocket();
                else
                    SwitchToNavCam();
            }
        }
    }
}

void AStart::BeginPlay()
{
    Super::BeginPlay();


    FSunMaterialConfig Config;
    Config.OutputPath = TEXT("/Game/Materials/Sun/");
    Config.bVulkanOptimizations = true;
    URealisticSunMaterialGenerator::GenerateAllMaterials(Config);

/*
    ARealisticSunActor* Sun = GetWorld()->SpawnActor<ARealisticSunActor>(
    ARealisticSunActor::StaticClass(),
    FVector(0, 0, 0),
    FRotator::ZeroRotator
    );
    Sun->SunRadius = 50000.0f;           // Радиус в мировых единицах
    Sun->SurfaceTemperature = 5778.0f;    // Кельвины
*/
    
    if (!LoadCelestialBodies())
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load celestial bodies from JSON!"));
        return;
    }

    // Спавним систему гравитации
    GravitySystem = GetWorld()->SpawnActor<AGravitySystem>();
    if (!GravitySystem)
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to spawn GravitySystem!"));
        return;
    }
    GravitySystem->MetersPerUU = MetersPerUU;

    // Спавним тела и строим иерархию
    SpawnCelestialBodies();

    // Устанавливаем начальные позиции
    SetupInitialPositions();

    // --- ТЕСТОВАЯ РАКЕТА НА ОРБИТЕ BETHYR ---
    ACelestialBodyActor *Bethyr = nullptr;
    for (auto &Pair : GuidToActor)
    {
        if (Pair.Value && Pair.Value->BodyData.Name == "Bethyr")
        {
            Bethyr = Pair.Value;
            break;
        }
    }

    if (Bethyr)
    {
        FCelestialBodyData RocketData;
        RocketData.GUID = 100001;
        RocketData.Name = TEXT("TestRocket");
        RocketData.ParentGUID = 14; // Bethyr
        RocketData.Mass = 2.0e5;    // 200 т
        RocketData.Radius = 2.0;    // 2 м (для коллизий)
        RocketData.RotationPeriod = 0.0;
        RocketData.Eccentricity = 0.0;
        const double Altitude = 5.0e6; // м
        RocketData.SemiMajorAxis = Bethyr->BodyData.Radius + Altitude;
        RocketData.Inclination = 10.0; // грaд
        RocketData.ArgumentOfPeriapsis = 0.0;
        RocketData.LongitudeOfAscendingNode = 0.0;

        RocketRef = FSpawnObject::SpawnRocket(GetWorld(), RocketData, MetersPerUU, VisualScale, Bethyr, true);
        if (RocketRef)
        {
            GravitySystem->AddBody(RocketRef);
            RocketRef->SetInitialStateByOrbit(0.0, MetersPerUU);
            RocketRef->bControlsEnabled = true;

            UE_LOG(LogTemp, Log, TEXT("Rocket spawned around Bethyr at SMA=%.3f km"), RocketData.SemiMajorAxis / 1000.0);
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Bethyr not found — rocket not spawned."));
    }

    if (bRunTestsOnStart)
    {
        TestSuite = NewObject<UGravityTestSuite>(this);
        if (TestSuite && GravitySystem)
        {
            TestSuite->RunAll(GetWorld(),
                              (double)GravitySystem->MetersPerUU,
                              (double)GravitySystem->SofteningLengthMeters,
                              (double)GravitySystem->BarnesHutTheta);
        }
    }

    UE_LOG(LogTemp, Log, TEXT("System initialized with %d celestial bodies"), GuidToActor.Num());

    // ── Админ-панель настроек (MaterialBuilderPanel.h): F1 — показать/скрыть,
    //    зажатый ALT — отдать управление указателю для ползунков. ──
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        if (UMaterialBuilderPanel* Panel = CreateWidget<UMaterialBuilderPanel>(PC))
        {
            Panel->AddToViewport();
            UE_LOG(LogTemp, Log, TEXT("Admin panel: F1 — open (pointer control) / close (game control)"));
        }
    }
}

bool AStart::LoadCelestialBodies()
{
    FString FullPath = FPaths::Combine(FPaths::ProjectContentDir(), JsonFileName);

    UJsonLoader *Loader = NewObject<UJsonLoader>();
    if (!Loader->LoadJSONData(FullPath, CelestialBodies))
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load JSON data from %s"), *FullPath);
        return false;
    }
    return true;
}

void AStart::SpawnCelestialBodies()
{
    GuidToActor.Empty();

    for (const FCelestialBodyData &Data : CelestialBodies)
    {
        ACelestialBodyActor *Body = nullptr;

        // SpawnCelestialBody сам определяет тип актора (AHellionActor для Hellion)
        Body = FSpawnObject::SpawnCelestialBody(GetWorld(), Data, MetersPerUU, VisualScale);

        if (Body)
        {
            // Для Hellion вызываем SetupVisual для инициализации реалистичных материалов
            if (Data.Name == "Hellion")
            {
                AHellionActor* Hellion = Cast<AHellionActor>(Body);
                if (Hellion)
                {
                    Hellion->SetupVisual(Data.Radius, Data.RotationPeriod, MetersPerUU, VisualScale);
                    UE_LOG(LogTemp, Log, TEXT("Configured Hellion with RealisticSunPlugin materials"));
                }
            }

            GravitySystem->AddBody(Body);
            GuidToActor.Add(Data.GUID, Body);

            UE_LOG(LogTemp, Warning, TEXT("Spawned: %s, mass = %.6g"), *Body->BodyData.Name, Body->BodyData.Mass);
        }
    }

    // Устанавливаем иерархию (родитель/дети)
    for (auto &Pair : GuidToActor)
    {
        int32 ParentGUID = Pair.Value->BodyData.ParentGUID;
        if (ParentGUID != -1 && GuidToActor.Contains(ParentGUID))
        {
            Pair.Value->ParentBody = GuidToActor[ParentGUID];
            GuidToActor[ParentGUID]->Children.Add(Pair.Value);
        }
    }
}

void AStart::SetupInitialPositions()
{
    TArray<ACelestialBodyActor *> Queue;

    // Инициализируем корни
    for (auto &Pair : GuidToActor)
    {
        ACelestialBodyActor *Body = Pair.Value;
        if (!Body->ParentBody)
        {
            Body->SetActorLocation(FVector::ZeroVector);
            Body->Velocity = FVector::ZeroVector;
            Queue.Add(Body);
        }
    }

    // BFS по иерархии: дети получают состояние по элементам орбиты
    while (Queue.Num() > 0)
    {
        ACelestialBodyActor *Parent = Queue[0];
        Queue.RemoveAt(0);

        for (ACelestialBodyActor *Child : Parent->Children)
        {
            if (!Child)
                continue;
            Child->SetInitialStateByOrbit(0.0, MetersPerUU);
            Queue.Add(Child);
        }
    }
}

void AStart::SwitchToRocket()
{
    bUsingNavCam = false;
    if (!RocketRef)
        return;

    if (APlayerController *PC = GetWorld()->GetFirstPlayerController())
    {
        // Вернуть вид на ракету
        PC->SetViewTarget(RocketRef);
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());
    }

    // Отключим активную навигацию у NavCam
    if (NavCamRef)
    {
        NavCamRef->SetNavActive(false);
    }

    // Разрешим управление ракетой
    if (RocketRef)
    {
        RocketRef->bControlsEnabled = true;
    }
}

void AStart::SwitchToNavCam()
{
    if (!RocketRef)
        return;

    // Ленивая инициализация NavCam
    if (!NavCamRef)
    {
        FActorSpawnParameters Params;
        NavCamRef = GetWorld()->SpawnActor<ANavCam_bp>(ANavCam_bp::StaticClass(), RocketRef->GetActorLocation(), RocketRef->GetActorRotation(), Params);
        if (NavCamRef)
        {
            NavCamRef->SetMetersPerUU(MetersPerUU);
        }
    }

    if (!NavCamRef)
        return;

    bUsingNavCam = true;

    if (APlayerController *PC = GetWorld()->GetFirstPlayerController())
    {
        // Посадить контроллер на NavCam и переключить камеру
        PC->Possess(NavCamRef);
        PC->SetViewTarget(NavCamRef);
    }

    // Включить нав-режим у NavCam
    NavCamRef->SetNavActive(true);

    // Отключить управление ракетой
    if (RocketRef)
    {
        RocketRef->bControlsEnabled = false;
    }
}
