// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Materials/MaterialInterface.h"
#include "RealisticSunShaderParser.generated.h"

/**
 * Shader function definition extracted from .usf file
 */
USTRUCT(BlueprintType)
struct FSunShaderFunctionDefinition
{
    GENERATED_BODY()

    // Function name
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    FString FunctionName;

    // Full HLSL code
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    FString HLSLCode;

    // Input parameter names
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TArray<FString> InputNames;

    // Input parameter types (float, float2, float3, etc.)
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TArray<FString> InputTypes;

    // Output type
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    FString OutputType = TEXT("float3");

    // Dependencies (other functions this function calls)
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TArray<FString> Dependencies;
};

/**
 * Uniform parameter extracted from shader
 */
USTRUCT(BlueprintType)
struct FSunShaderUniformParameter
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    FString ParameterName;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    FString ParameterType; // float, float2, float3, float4, int

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    FString DefaultValue;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    FString Category;
};

/**
 * Parsed shader file data
 */
USTRUCT(BlueprintType)
struct FSunParsedShaderFile
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    FString ShaderName;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    FString FilePath;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TArray<FSunShaderFunctionDefinition> Functions;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TArray<FSunShaderUniformParameter> Uniforms;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    FString MainFunctionCode;
};

/**
 * Shader parser and HLSL extractor for Realistic Sun materials
 * Handles .usf file parsing for Linux Vulkan UE5.6 compatibility
 */
UCLASS(BlueprintType)
class REALISTICSUN_API URealisticSunShaderParser : public UObject
{
    GENERATED_BODY()

public:
    // Parse all shader files in the Shaders directory
    UFUNCTION(BlueprintCallable, Category = "Sun Shaders")
    static TArray<FSunParsedShaderFile> ParseAllShaders(const FString& ShaderDirectory);

    // Parse a single .usf file
    UFUNCTION(BlueprintCallable, Category = "Sun Shaders")
    static FSunParsedShaderFile ParseShaderFile(const FString& FilePath);

    // Extract functions from HLSL code
    static TArray<FSunShaderFunctionDefinition> ExtractFunctions(const FString& HLSLCode);

    // Extract uniform parameters from HLSL code
    static TArray<FSunShaderUniformParameter> ExtractUniforms(const FString& HLSLCode);

    // Convert shader code to UE5 material custom node format
    static FString ConvertToCustomNodeHLSL(const FString& OriginalCode, bool bIsVulkan = true);

    // Get all required helper functions for a main function
    static FString GetRequiredFunctionsCode(const FString& FunctionName, const TArray<FSunShaderFunctionDefinition>& AllFunctions);

    // Strip UE-specific includes that don't work in custom nodes
    static FString StripUEIncludes(const FString& HLSLCode);

    // Convert HLSL types to UE material parameter types
    static FString HLSLTypeToUEType(const FString& HLSLType);

    // Get default value for a uniform based on its type and name
    static FString GetDefaultValueForUniform(const FString& ParamName, const FString& ParamType);

    // Validate shader code for Vulkan compatibility
    static bool ValidateVulkanCompatibility(const FString& HLSLCode, TArray<FString>& OutErrors);

    // Preprocess shader code for Linux Vulkan
    static FString PreprocessForVulkan(const FString& HLSLCode);

private:
    // Regex patterns for parsing
    static const FString FunctionPattern;
    static const FString UniformPattern;
    static const FString IncludePattern;

    // Helper to extract function signature
    static bool ParseFunctionSignature(const FString& Line, FString& OutReturnType, FString& OutName, TArray<FString>& OutParams);

    // Helper to find matching closing brace
    static int32 FindMatchingBrace(const FString& Code, int32 StartIndex);

    // Check if a function is a helper/utility function
    static bool IsHelperFunction(const FString& FunctionName);

    // Reserved keywords that need special handling in Vulkan
    static const TSet<FString> VulkanReservedKeywords;
};
