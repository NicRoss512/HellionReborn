// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class cpp560b2 : ModuleRules
{
	public cpp560b2(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", "CoreUObject", "Engine", "InputCore", 
			"EnhancedInput", "Json", "JsonUtilities",
			"RenderCore", "RHI", "Renderer"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {
                "RealisticSun"
                });

		// JSON-пресеты тел лежат в Content как не-ассетные файлы: UE не стейджит их
		// по умолчанию, и в Shipping-сборке LoadCelestialBodies падает → чёрный экран.
		// NonUFS = копируются рядом с Content в StagedBuilds (проверено вручную).
		RuntimeDependencies.Add("$(ProjectDir)/Content/SolarSystem_h.json", StagedFileType.NonUFS);
		RuntimeDependencies.Add("$(ProjectDir)/Content/SolarSystem_hcb.json", StagedFileType.NonUFS);
		RuntimeDependencies.Add("$(ProjectDir)/Content/SolarSystem_ss.json", StagedFileType.NonUFS);

		// Slate/UMG: админ-панель настроек (MaterialBuilderPanel)
		PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore", "UMG" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
