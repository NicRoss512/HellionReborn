// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.IO;

public class RealisticSun : ModuleRules
{
    public RealisticSun(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        // ============== Public Dependencies ==============
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "RenderCore",
            "RHI",
            "Projects",
            "AssetRegistry",
            "UnrealEd"
        });

        // ============== Private Dependencies ==============
        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "Niagara",
            "NiagaraCore",
            "ProceduralMeshComponent",
            "AssetRegistry"
        });

        // ============== Platform-Specific Settings ==============
        
        if (Target.Platform == UnrealTargetPlatform.Linux)
        {
            AddEngineThirdPartyPrivateStaticDependencies(Target, "Vulkan");
            PublicDefinitions.Add("SUN_VULKAN_PLATFORM=1");
            PrivateDefinitions.Add("SHADER_MODEL_VULKAN_SM5=1");
        }

        if (Target.Platform == UnrealTargetPlatform.Win64)
        {
            PrivateDependencyModuleNames.Add("D3D11");
            PrivateDependencyModuleNames.Add("D3D12");
        }

        // ============== Editor-Only Dependencies ==============
        if (Target.bBuildEditor)
        {
            PrivateDependencyModuleNames.AddRange(new string[]
            {
//                "UnrealEd",
                "MaterialEditor",
                "EditorStyle",
                "LevelEditor",
                "AssetTools",
                "ContentBrowser"
            });
        }

        // ============== Include Paths ==============
        PrivateIncludePaths.AddRange(new string[]
        {
            Path.Combine(ModuleDirectory, "Private"),
            Path.Combine(ModuleDirectory, "Public")
        });

        // ============== Shader Directories (UE5.6 API) ==============
        //ShaderDirectories.Add(Path.Combine(ModuleDirectory, "../../Shaders"));
        Path.Combine(ModuleDirectory, "../../Shaders");

        // ============== Preprocessor Definitions ==============
        PublicDefinitions.Add("REALISTIC_SUN_VERSION_MAJOR=1");
        PublicDefinitions.Add("REALISTIC_SUN_VERSION_MINOR=0");
        PublicDefinitions.Add("REALISTIC_SUN_VERSION_PATCH=0");
        
        PublicDefinitions.Add("SUN_ENABLE_GRANULATION=1");
        PublicDefinitions.Add("SUN_ENABLE_SUNSPOTS=1");
        PublicDefinitions.Add("SUN_ENABLE_CORONA=1");
        PublicDefinitions.Add("SUN_ENABLE_CHROMOSPHERE=1");
        PublicDefinitions.Add("SUN_ENABLE_PROMINENCES=1");
        PublicDefinitions.Add("SUN_ENABLE_OPTICAL_EFFECTS=1");
        PublicDefinitions.Add("SUN_MAX_SUNSPOTS=8");
        PublicDefinitions.Add("SUN_MAX_PROMINENCES=4");
    }
}