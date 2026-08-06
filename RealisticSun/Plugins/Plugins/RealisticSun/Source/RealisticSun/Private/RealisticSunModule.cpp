#include "RealisticSunModule.h"
#include "Interfaces/IPluginManager.h"
#include "Misc/Paths.h"
#include "ShaderCore.h"

#define LOCTEXT_NAMESPACE "FRealisticSunModule"

void FRealisticSunModule::StartupModule()
{
    UE_LOG(LogTemp, Log, TEXT("[RealisticSun] Module starting up..."));
    RegisterShaderDirectory();
    UE_LOG(LogTemp, Log, TEXT("[RealisticSun] Module started successfully."));
}

void FRealisticSunModule::ShutdownModule()
{
    UE_LOG(LogTemp, Log, TEXT("[RealisticSun] Module shutting down."));
    // Reset shader directory mapping
    ResetAllShaderSourceDirectoryMappings();
}

FRealisticSunModule& FRealisticSunModule::Get()
{
    return FModuleManager::LoadModuleChecked<FRealisticSunModule>("RealisticSun");
}

bool FRealisticSunModule::IsAvailable()
{
    return FModuleManager::Get().IsModuleLoaded("RealisticSun");
}

void FRealisticSunModule::RegisterShaderDirectory()
{
    // Регистрируем директорию шейдеров плагина
    FString PluginBaseDir = IPluginManager::Get().FindPlugin(TEXT("RealisticSun"))->GetBaseDir();
    ShaderDirectory = FPaths::Combine(PluginBaseDir, TEXT("Shaders"));

    // Маппинг /Plugin/RealisticSun -> физический путь
    AddShaderSourceDirectoryMapping(
        TEXT("/Plugin/RealisticSun"),
        ShaderDirectory
    );

    UE_LOG(LogTemp, Log, TEXT("[RealisticSun] Shader directory registered: %s"), *ShaderDirectory);
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FRealisticSunModule, RealisticSun)
