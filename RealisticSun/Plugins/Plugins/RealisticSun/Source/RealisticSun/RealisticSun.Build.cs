using UnrealBuildTool;
using System.IO;

public class RealisticSun : ModuleRules
{
    public RealisticSun(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        // Shader directory mapping
        string ShaderDir = Path.Combine(ModuleDirectory, "..", "..", "Shaders");

        PublicIncludePaths.AddRange(new string[] {
            Path.Combine(ModuleDirectory, "Public")
        });

        PrivateIncludePaths.AddRange(new string[] {
            Path.Combine(ModuleDirectory, "Private")
        });

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "RenderCore",
            "RHI",
            "Renderer",
            "Projects",
            "Niagara",
            "NiagaraCore"
        });

        PrivateDependencyModuleNames.AddRange(new string[] {
            "Slate",
            "SlateCore",
            "UMG",
            "MaterialShaderQualitySettings",
            "Landscape",
            "PhysicsCore",
            "DeveloperSettings",
            "ProceduralMeshComponent"
        });

        // Allow shader compilation
        if (Target.bBuildEditor)
        {
            PrivateDependencyModuleNames.Add("UnrealEd");
        }
    }
}
