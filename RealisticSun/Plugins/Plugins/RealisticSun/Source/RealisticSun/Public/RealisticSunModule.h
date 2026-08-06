#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FRealisticSunModule : public IModuleInterface
{
public:
    /** IModuleInterface */
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;

    /** Получить экземпляр модуля */
    static FRealisticSunModule& Get();
    static bool IsAvailable();

private:
    /** Handle для каталога шейдеров */
    FString ShaderDirectory;
    void RegisterShaderDirectory();
};
