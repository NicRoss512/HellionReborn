// =============================================================================
// SunDebugCommands.h — Консольные команды для отладки Солнца
// =============================================================================

#pragma once

#include "CoreMinimal.h"

/**
 * Регистрация консольных команд для отладки материалов Солнца.
 * Вызовите RegisterCommands() в StartupModule().
 */
class REALISTICSUN_API FSunDebugCommands
{
public:
    static void RegisterCommands();
    static void UnregisterCommands();

private:
    static TArray<FAutoConsoleCommand*> RegisteredCommands;
};
