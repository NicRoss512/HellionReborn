#include "SunAPI.h"
#include "EngineUtils.h"
#include "Engine/World.h"

ASunActor* USunAPI::FindSunActor(const UObject* WorldContextObject)
{
    if (!WorldContextObject) return nullptr;

    UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject,
                        EGetWorldErrorMode::ReturnNull);
    if (!World) return nullptr;

    for (TActorIterator<ASunActor> It(World); It; ++It)
    {
        return *It; // Возвращаем первый найденный
    }

    UE_LOG(LogTemp, Warning,
           TEXT("[SunAPI] No ASunActor found in the world. Spawn one first."));
    return nullptr;
}

USunComponent* USunAPI::FindSunComponent(const UObject* WorldContextObject)
{
    ASunActor* Sun = FindSunActor(WorldContextObject);
    return Sun ? Sun->GetSunComponent() : nullptr;
}

void USunAPI::SetTemperature(const UObject* WorldContextObject, float TemperatureK)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->SetSurfaceTemperature(TemperatureK);
    }
}

void USunAPI::SetActivity(const UObject* WorldContextObject, float ActivityLevel)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->SetActivityLevel(ActivityLevel);
        Comp->GenerateSunspotsFromActivity(ActivityLevel);
    }
}

void USunAPI::SetPreset(const UObject* WorldContextObject, ESunSpectralClass SpectralClass)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->SetSpectralClass(SpectralClass);
    }
}

void USunAPI::TriggerFlare(const UObject* WorldContextObject, uint8 FlareClass)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->TriggerRandomFlare(FlareClass);
    }
}

void USunAPI::TriggerCME(const UObject* WorldContextObject,
                          FVector Direction, float Speed)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->TriggerCMEInDirection(Direction, Speed);
    }
}

int32 USunAPI::AddSunspot(const UObject* WorldContextObject, FSunspot Sunspot)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        return Comp->AddSunspot(Sunspot);
    }
    return -1;
}

int32 USunAPI::AddProminence(const UObject* WorldContextObject, FSunProminence Prominence)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        return Comp->AddProminence(Prominence);
    }
    return -1;
}

void USunAPI::SetPaused(const UObject* WorldContextObject, bool bPaused)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->SetPaused(bPaused);
    }
}

void USunAPI::SetTimeScale(const UObject* WorldContextObject, float Scale)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->SetTimeScale(Scale);
    }
}

void USunAPI::SetCoronaIntensity(const UObject* WorldContextObject, float Intensity)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->SetCoronaIntensity(Intensity);
    }
}

void USunAPI::SetCoronaSize(const UObject* WorldContextObject, float Size)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->SetCoronaSize(Size);
    }
}

void USunAPI::SetSolarWind(const UObject* WorldContextObject, bool bEnabled)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->SetSolarWindEnabled(bEnabled);
    }
}

void USunAPI::ResetSun(const UObject* WorldContextObject)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->ResetToDefaults();
    }
}

void USunAPI::SetFullConfiguration(const UObject* WorldContextObject,
                                    const FSunConfiguration& Config)
{
    if (USunComponent* Comp = FindSunComponent(WorldContextObject))
    {
        Comp->SetConfiguration(Config);
    }
}

ASunActor* USunAPI::SpawnSun(const UObject* WorldContextObject,
                              FVector Location, FRotator Rotation,
                              const FSunConfiguration& Config)
{
    UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject,
                        EGetWorldErrorMode::ReturnNull);
    if (!World) return nullptr;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    SpawnParams.Name = TEXT("RealisticSun");

    ASunActor* Sun = World->SpawnActor<ASunActor>(
        ASunActor::StaticClass(), Location, Rotation, SpawnParams);

    if (Sun && Sun->GetSunComponent())
    {
        Sun->GetSunComponent()->SetConfiguration(Config);
    }

    UE_LOG(LogTemp, Log,
           TEXT("[SunAPI] Sun spawned at (%s)"), *Location.ToString());

    return Sun;
}
