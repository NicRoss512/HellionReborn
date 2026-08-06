// =============================================================================
// SunDebugCommands.cpp — Консольные команды для отладки материалов Солнца
// =============================================================================

#include "SunDebugCommands.h"
#include "SunActor.h"
#include "SunMaterialManager.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"

TArray<FAutoConsoleCommand*> FSunDebugCommands::RegisteredCommands;

void FSunDebugCommands::RegisterCommands()
{
    // Sun.Debug <mode> — Set sun material debug mode (0-8)
    RegisteredCommands.Add(new FAutoConsoleCommand(
        TEXT("Sun.Debug"),
        TEXT("Set sun material debug mode (0=Normal, 1=Granulation, 2=Sunspots, 3=LimbDark, 4=Blackbody, 5=UV, 6=Normals, 7=CoronaStreamers, 8=CoronaLoops)"),
        FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
        {
            if (Args.Num() > 0)
            {
                int32 Mode = FCString::Atoi(*Args[0]);
                for (TActorIterator<ARealisticSunActor> It(GWorld); It; ++It)
                {
                    USunMaterialManager* MatMgr = It->FindComponentByClass<USunMaterialManager>();
                    if (MatMgr)
                    {
                        MatMgr->SetDebugVisualization(Mode);
                    }
                }
                UE_LOG(LogTemp, Log, TEXT("Sun debug mode set to %d"), Mode);
            }
        })
    ));

    // Sun.Temperature <kelvin> — Set sun temperature
    RegisteredCommands.Add(new FAutoConsoleCommand(
        TEXT("Sun.Temperature"),
        TEXT("Set sun temperature in Kelvin (2000-50000)"),
        FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
        {
            if (Args.Num() > 0)
            {
                float Temp = FCString::Atof(*Args[0]);
                for (TActorIterator<ARealisticSunActor> It(GWorld); It; ++It)
                {
                    USunMaterialManager* MatMgr = It->FindComponentByClass<USunMaterialManager>();
                    if (MatMgr)
                    {
                        MatMgr->SetTemperature(Temp);
                    }
                }
                UE_LOG(LogTemp, Log, TEXT("Sun temperature set to %.0f K"), Temp);
            }
        })
    ));

    // Sun.Activity <0-1> — Set solar activity
    RegisteredCommands.Add(new FAutoConsoleCommand(
        TEXT("Sun.Activity"),
        TEXT("Set solar activity level (0.0 - 1.0)"),
        FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
        {
            if (Args.Num() > 0)
            {
                float Activity = FCString::Atof(*Args[0]);
                for (TActorIterator<ARealisticSunActor> It(GWorld); It; ++It)
                {
                    USunMaterialManager* MatMgr = It->FindComponentByClass<USunMaterialManager>();
                    if (MatMgr)
                    {
                        MatMgr->SetSolarActivity(Activity);
                    }
                }
                UE_LOG(LogTemp, Log, TEXT("Sun activity set to %.2f"), Activity);
            }
        })
    ));

    // Sun.Flare — Trigger a solar flare
    RegisteredCommands.Add(new FAutoConsoleCommand(
        TEXT("Sun.Flare"),
        TEXT("Trigger a solar flare at random position"),
        FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
        {
            for (TActorIterator<ARealisticSunActor> It(GWorld); It; ++It)
            {
                USunMaterialManager* MatMgr = It->FindComponentByClass<USunMaterialManager>();
                if (MatMgr)
                {
                    FVector2D Pos(FMath::FRand(), 0.3f + FMath::FRand() * 0.4f);
                    float Intensity = 80.0f;
                    if (Args.Num() > 0) Intensity = FCString::Atof(*Args[0]);
                    MatMgr->TriggerFlare(Pos, Intensity, 5.0f);
                }
            }
            UE_LOG(LogTemp, Log, TEXT("Solar flare triggered"));
        })
    ));

    // Sun.CME — Trigger a CME
    RegisteredCommands.Add(new FAutoConsoleCommand(
        TEXT("Sun.CME"),
        TEXT("Trigger a Coronal Mass Ejection"),
        FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
        {
            for (TActorIterator<ARealisticSunActor> It(GWorld); It; ++It)
            {
                USunMaterialManager* MatMgr = It->FindComponentByClass<USunMaterialManager>();
                if (MatMgr)
                {
                    FVector Dir = FVector(1, 0, 0);
                    if (Args.Num() >= 3)
                    {
                        Dir.X = FCString::Atof(*Args[0]);
                        Dir.Y = FCString::Atof(*Args[1]);
                        Dir.Z = FCString::Atof(*Args[2]);
                    }
                    MatMgr->TriggerCME(Dir, 1.0f, 0.5f);
                }
            }
            UE_LOG(LogTemp, Log, TEXT("CME triggered"));
        })
    ));

    // Sun.Preset <name> — Apply preset
    RegisteredCommands.Add(new FAutoConsoleCommand(
        TEXT("Sun.Preset"),
        TEXT("Apply sun preset (CalmSun, ActiveSun, SolarMaximum, RedDwarf, BlueGiant, RedGiant)"),
        FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
        {
            if (Args.Num() > 0)
            {
                ESunPreset Preset = ESunPreset::CalmSun;
                FString Name = Args[0].ToLower();
                if (Name == "active" || Name == "activesun") Preset = ESunPreset::ActiveSun;
                else if (Name == "max" || Name == "solarmaximum") Preset = ESunPreset::SolarMaximum;
                else if (Name == "reddwarf") Preset = ESunPreset::RedDwarf;
                else if (Name == "bluegiant") Preset = ESunPreset::BlueGiant;
                else if (Name == "redgiant") Preset = ESunPreset::RedGiant;

                for (TActorIterator<ARealisticSunActor> It(GWorld); It; ++It)
                {
                    USunMaterialManager* MatMgr = It->FindComponentByClass<USunMaterialManager>();
                    if (MatMgr)
                    {
                        MatMgr->ApplyPreset(Preset);
                    }
                }
                UE_LOG(LogTemp, Log, TEXT("Sun preset applied: %s"), *Args[0]);
            }
        })
    ));
}

void FSunDebugCommands::UnregisterCommands()
{
    for (FAutoConsoleCommand* Cmd : RegisteredCommands)
    {
        delete Cmd;
    }
    RegisteredCommands.Empty();
}
