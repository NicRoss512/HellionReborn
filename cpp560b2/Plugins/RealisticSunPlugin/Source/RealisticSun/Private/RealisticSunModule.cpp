#include "RealisticSunModule.h"
#include "Interfaces/IPluginManager.h"
#include "ShaderCore.h"

#define LOCTEXT_NAMESPACE "FRealisticSunModule"

void FRealisticSunModule::StartupModule()
{
    UE_LOG(LogTemp, Warning, TEXT("=== RealisticSun: StartupModule START ==="));
    
    // Выводим все плагины для отладки
    TArray<TSharedRef<IPlugin>> AllPlugins = IPluginManager::Get().GetDiscoveredPlugins();
    for (const auto& P : AllPlugins)
    {
        //UE_LOG(LogTemp, Warning, TEXT("  Plugin: %s"), *P->GetName());
    }
    
    // Пробуем разные варианты имени
    TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("RealisticSunPlugin"));
    if (!Plugin.IsValid())
    {
        Plugin = IPluginManager::Get().FindPlugin(TEXT("RealisticSun"));
    }
    
    if (Plugin.IsValid())
    {
        FString PluginShaderDir = FPaths::Combine(Plugin->GetBaseDir(), TEXT("Shaders"));
        UE_LOG(LogTemp, Warning, TEXT("RealisticSun: Shader dir = %s"), *PluginShaderDir);
        
        if (FPaths::DirectoryExists(PluginShaderDir))
        {
            AddShaderSourceDirectoryMapping(TEXT("/Plugin/RealisticSun"), PluginShaderDir);
            UE_LOG(LogTemp, Warning, TEXT("=== RealisticSun: Shader mapping registered! ==="));
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("RealisticSun: Shader dir does not exist: %s"), *PluginShaderDir);
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("RealisticSun: Plugin not found by either name!"));
    }
}

void FRealisticSunModule::ShutdownModule()
{
    UE_LOG(LogTemp, Warning, TEXT("RealisticSun: ShutdownModule"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FRealisticSunModule, RealisticSun)