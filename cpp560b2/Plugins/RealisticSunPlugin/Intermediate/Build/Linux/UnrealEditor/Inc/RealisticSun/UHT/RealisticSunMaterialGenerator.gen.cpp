// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "RealisticSunMaterialGenerator.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

void EmptyLinkFunctionForGeneratedCodeRealisticSunMaterialGenerator() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UClass* Z_Construct_UClass_UObject();
COREUOBJECT_API UClass* Z_Construct_UClass_UObject_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_UMaterialInterface_NoRegister();
REALISTICSUN_API UClass* Z_Construct_UClass_URealisticSunMaterialGenerator();
REALISTICSUN_API UClass* Z_Construct_UClass_URealisticSunMaterialGenerator_NoRegister();
REALISTICSUN_API UClass* Z_Construct_UClass_USunMaterialInstanceFactory();
REALISTICSUN_API UClass* Z_Construct_UClass_USunMaterialInstanceFactory_NoRegister();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FSunMaterialConfig();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FSunShaderCode();
UPackage* Z_Construct_UPackage__Script_RealisticSun();
// ********** End Cross Module References **********************************************************

// ********** Begin ScriptStruct FSunShaderCode ****************************************************
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FSunShaderCode;
class UScriptStruct* FSunShaderCode::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_FSunShaderCode.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_FSunShaderCode.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FSunShaderCode, (UObject*)Z_Construct_UPackage__Script_RealisticSun(), TEXT("SunShaderCode"));
	}
	return Z_Registration_Info_UScriptStruct_FSunShaderCode.OuterSingleton;
}
struct Z_Construct_UScriptStruct_FSunShaderCode_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * HLSL code containers for each shader component\n * These are extracted from the .usf files for use in Custom nodes\n */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "HLSL code containers for each shader component\nThese are extracted from the .usf files for use in Custom nodes" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_NoiseFunctions_MetaData[] = {
		{ "Category", "SunShaderCode" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_GranulationCode_MetaData[] = {
		{ "Category", "SunShaderCode" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SunspotCode_MetaData[] = {
		{ "Category", "SunShaderCode" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FaculaeCode_MetaData[] = {
		{ "Category", "SunShaderCode" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CoronaCode_MetaData[] = {
		{ "Category", "SunShaderCode" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ChromosphereCode_MetaData[] = {
		{ "Category", "SunShaderCode" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProminenceCode_MetaData[] = {
		{ "Category", "SunShaderCode" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OpticalEffectsCode_MetaData[] = {
		{ "Category", "SunShaderCode" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BlackbodyCode_MetaData[] = {
		{ "Category", "SunShaderCode" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_NoiseFunctions;
	static const UECodeGen_Private::FStrPropertyParams NewProp_GranulationCode;
	static const UECodeGen_Private::FStrPropertyParams NewProp_SunspotCode;
	static const UECodeGen_Private::FStrPropertyParams NewProp_FaculaeCode;
	static const UECodeGen_Private::FStrPropertyParams NewProp_CoronaCode;
	static const UECodeGen_Private::FStrPropertyParams NewProp_ChromosphereCode;
	static const UECodeGen_Private::FStrPropertyParams NewProp_ProminenceCode;
	static const UECodeGen_Private::FStrPropertyParams NewProp_OpticalEffectsCode;
	static const UECodeGen_Private::FStrPropertyParams NewProp_BlackbodyCode;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FSunShaderCode>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_NoiseFunctions = { "NoiseFunctions", nullptr, (EPropertyFlags)0x0010000000020001, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderCode, NoiseFunctions), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_NoiseFunctions_MetaData), NewProp_NoiseFunctions_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_GranulationCode = { "GranulationCode", nullptr, (EPropertyFlags)0x0010000000020001, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderCode, GranulationCode), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_GranulationCode_MetaData), NewProp_GranulationCode_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_SunspotCode = { "SunspotCode", nullptr, (EPropertyFlags)0x0010000000020001, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderCode, SunspotCode), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SunspotCode_MetaData), NewProp_SunspotCode_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_FaculaeCode = { "FaculaeCode", nullptr, (EPropertyFlags)0x0010000000020001, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderCode, FaculaeCode), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FaculaeCode_MetaData), NewProp_FaculaeCode_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_CoronaCode = { "CoronaCode", nullptr, (EPropertyFlags)0x0010000000020001, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderCode, CoronaCode), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CoronaCode_MetaData), NewProp_CoronaCode_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_ChromosphereCode = { "ChromosphereCode", nullptr, (EPropertyFlags)0x0010000000020001, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderCode, ChromosphereCode), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ChromosphereCode_MetaData), NewProp_ChromosphereCode_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_ProminenceCode = { "ProminenceCode", nullptr, (EPropertyFlags)0x0010000000020001, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderCode, ProminenceCode), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProminenceCode_MetaData), NewProp_ProminenceCode_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_OpticalEffectsCode = { "OpticalEffectsCode", nullptr, (EPropertyFlags)0x0010000000020001, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderCode, OpticalEffectsCode), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OpticalEffectsCode_MetaData), NewProp_OpticalEffectsCode_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_BlackbodyCode = { "BlackbodyCode", nullptr, (EPropertyFlags)0x0010000000020001, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderCode, BlackbodyCode), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BlackbodyCode_MetaData), NewProp_BlackbodyCode_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FSunShaderCode_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_NoiseFunctions,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_GranulationCode,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_SunspotCode,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_FaculaeCode,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_CoronaCode,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_ChromosphereCode,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_ProminenceCode,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_OpticalEffectsCode,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewProp_BlackbodyCode,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunShaderCode_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FSunShaderCode_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
	nullptr,
	&NewStructOps,
	"SunShaderCode",
	Z_Construct_UScriptStruct_FSunShaderCode_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunShaderCode_Statics::PropPointers),
	sizeof(FSunShaderCode),
	alignof(FSunShaderCode),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunShaderCode_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FSunShaderCode_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FSunShaderCode()
{
	if (!Z_Registration_Info_UScriptStruct_FSunShaderCode.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FSunShaderCode.InnerSingleton, Z_Construct_UScriptStruct_FSunShaderCode_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_FSunShaderCode.InnerSingleton;
}
// ********** End ScriptStruct FSunShaderCode ******************************************************

// ********** Begin ScriptStruct FSunMaterialConfig ************************************************
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FSunMaterialConfig;
class UScriptStruct* FSunMaterialConfig::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_FSunMaterialConfig.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_FSunMaterialConfig.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FSunMaterialConfig, (UObject*)Z_Construct_UPackage__Script_RealisticSun(), TEXT("SunMaterialConfig"));
	}
	return Z_Registration_Info_UScriptStruct_FSunMaterialConfig.OuterSingleton;
}
struct Z_Construct_UScriptStruct_FSunMaterialConfig_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Material generation configuration for Linux Vulkan target\n */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Material generation configuration for Linux Vulkan target" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ShaderTarget_MetaData[] = {
		{ "Category", "SunMaterialConfig" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Shader compilation target\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Shader compilation target" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bVulkanOptimizations_MetaData[] = {
		{ "Category", "SunMaterialConfig" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Enable Vulkan-specific optimizations\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enable Vulkan-specific optimizations" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bUseHalfPrecision_MetaData[] = {
		{ "Category", "SunMaterialConfig" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Use half precision where possible\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Use half precision where possible" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bConservativeDepth_MetaData[] = {
		{ "Category", "SunMaterialConfig" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Enable conservative depth output\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enable conservative depth output" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OutputPath_MetaData[] = {
		{ "Category", "SunMaterialConfig" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Material output path\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Material output path" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bGenerateDebugComments_MetaData[] = {
		{ "Category", "SunMaterialConfig" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Generate debug comments in shader code\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate debug comments in shader code" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_ShaderTarget;
	static void NewProp_bVulkanOptimizations_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bVulkanOptimizations;
	static void NewProp_bUseHalfPrecision_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bUseHalfPrecision;
	static void NewProp_bConservativeDepth_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bConservativeDepth;
	static const UECodeGen_Private::FStrPropertyParams NewProp_OutputPath;
	static void NewProp_bGenerateDebugComments_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bGenerateDebugComments;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FSunMaterialConfig>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_ShaderTarget = { "ShaderTarget", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunMaterialConfig, ShaderTarget), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ShaderTarget_MetaData), NewProp_ShaderTarget_MetaData) };
void Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bVulkanOptimizations_SetBit(void* Obj)
{
	((FSunMaterialConfig*)Obj)->bVulkanOptimizations = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bVulkanOptimizations = { "bVulkanOptimizations", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FSunMaterialConfig), &Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bVulkanOptimizations_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bVulkanOptimizations_MetaData), NewProp_bVulkanOptimizations_MetaData) };
void Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bUseHalfPrecision_SetBit(void* Obj)
{
	((FSunMaterialConfig*)Obj)->bUseHalfPrecision = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bUseHalfPrecision = { "bUseHalfPrecision", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FSunMaterialConfig), &Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bUseHalfPrecision_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bUseHalfPrecision_MetaData), NewProp_bUseHalfPrecision_MetaData) };
void Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bConservativeDepth_SetBit(void* Obj)
{
	((FSunMaterialConfig*)Obj)->bConservativeDepth = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bConservativeDepth = { "bConservativeDepth", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FSunMaterialConfig), &Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bConservativeDepth_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bConservativeDepth_MetaData), NewProp_bConservativeDepth_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_OutputPath = { "OutputPath", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunMaterialConfig, OutputPath), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OutputPath_MetaData), NewProp_OutputPath_MetaData) };
void Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bGenerateDebugComments_SetBit(void* Obj)
{
	((FSunMaterialConfig*)Obj)->bGenerateDebugComments = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bGenerateDebugComments = { "bGenerateDebugComments", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(FSunMaterialConfig), &Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bGenerateDebugComments_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bGenerateDebugComments_MetaData), NewProp_bGenerateDebugComments_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_ShaderTarget,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bVulkanOptimizations,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bUseHalfPrecision,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bConservativeDepth,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_OutputPath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewProp_bGenerateDebugComments,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
	nullptr,
	&NewStructOps,
	"SunMaterialConfig",
	Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::PropPointers),
	sizeof(FSunMaterialConfig),
	alignof(FSunMaterialConfig),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FSunMaterialConfig()
{
	if (!Z_Registration_Info_UScriptStruct_FSunMaterialConfig.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FSunMaterialConfig.InnerSingleton, Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_FSunMaterialConfig.InnerSingleton;
}
// ********** End ScriptStruct FSunMaterialConfig **************************************************

// ********** Begin Class URealisticSunMaterialGenerator Function GenerateAllMaterials *************
struct Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics
{
	struct RealisticSunMaterialGenerator_eventGenerateAllMaterials_Parms
	{
		FSunMaterialConfig Config;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "CallInEditor", "true" },
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Generate all sun materials at once */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate all sun materials at once" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Config_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_Config;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::NewProp_Config = { "Config", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventGenerateAllMaterials_Parms, Config), Z_Construct_UScriptStruct_FSunMaterialConfig, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Config_MetaData), NewProp_Config_MetaData) }; // 2015100578
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::NewProp_Config,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URealisticSunMaterialGenerator, nullptr, "GenerateAllMaterials", Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::PropPointers), sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::RealisticSunMaterialGenerator_eventGenerateAllMaterials_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::Function_MetaDataParams), Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::RealisticSunMaterialGenerator_eventGenerateAllMaterials_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URealisticSunMaterialGenerator::execGenerateAllMaterials)
{
	P_GET_STRUCT_REF(FSunMaterialConfig,Z_Param_Out_Config);
	P_FINISH;
	P_NATIVE_BEGIN;
	URealisticSunMaterialGenerator::GenerateAllMaterials(Z_Param_Out_Config);
	P_NATIVE_END;
}
// ********** End Class URealisticSunMaterialGenerator Function GenerateAllMaterials ***************

// ********** Begin Class URealisticSunMaterialGenerator Function GenerateChromosphereMaterial *****
struct Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics
{
	struct RealisticSunMaterialGenerator_eventGenerateChromosphereMaterial_Parms
	{
		FString PackagePath;
		bool bVulkanTarget;
		UMaterialInterface* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Generate chromosphere material with spicules, H-alpha emission */" },
#endif
		{ "CPP_Default_bVulkanTarget", "true" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate chromosphere material with spicules, H-alpha emission" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PackagePath_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_PackagePath;
	static void NewProp_bVulkanTarget_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bVulkanTarget;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::NewProp_PackagePath = { "PackagePath", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventGenerateChromosphereMaterial_Parms, PackagePath), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PackagePath_MetaData), NewProp_PackagePath_MetaData) };
void Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::NewProp_bVulkanTarget_SetBit(void* Obj)
{
	((RealisticSunMaterialGenerator_eventGenerateChromosphereMaterial_Parms*)Obj)->bVulkanTarget = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::NewProp_bVulkanTarget = { "bVulkanTarget", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(RealisticSunMaterialGenerator_eventGenerateChromosphereMaterial_Parms), &Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::NewProp_bVulkanTarget_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventGenerateChromosphereMaterial_Parms, ReturnValue), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::NewProp_PackagePath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::NewProp_bVulkanTarget,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URealisticSunMaterialGenerator, nullptr, "GenerateChromosphereMaterial", Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::PropPointers), sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::RealisticSunMaterialGenerator_eventGenerateChromosphereMaterial_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::Function_MetaDataParams), Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::RealisticSunMaterialGenerator_eventGenerateChromosphereMaterial_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URealisticSunMaterialGenerator::execGenerateChromosphereMaterial)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_PackagePath);
	P_GET_UBOOL(Z_Param_bVulkanTarget);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInterface**)Z_Param__Result=URealisticSunMaterialGenerator::GenerateChromosphereMaterial(Z_Param_PackagePath,Z_Param_bVulkanTarget);
	P_NATIVE_END;
}
// ********** End Class URealisticSunMaterialGenerator Function GenerateChromosphereMaterial *******

// ********** Begin Class URealisticSunMaterialGenerator Function GenerateCoronaMaterial ***********
struct Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics
{
	struct RealisticSunMaterialGenerator_eventGenerateCoronaMaterial_Parms
	{
		FString PackagePath;
		bool bVulkanTarget;
		UMaterialInterface* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Generate corona material with K/F/E corona, streamers, holes */" },
#endif
		{ "CPP_Default_bVulkanTarget", "true" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate corona material with K/F/E corona, streamers, holes" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PackagePath_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_PackagePath;
	static void NewProp_bVulkanTarget_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bVulkanTarget;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::NewProp_PackagePath = { "PackagePath", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventGenerateCoronaMaterial_Parms, PackagePath), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PackagePath_MetaData), NewProp_PackagePath_MetaData) };
void Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::NewProp_bVulkanTarget_SetBit(void* Obj)
{
	((RealisticSunMaterialGenerator_eventGenerateCoronaMaterial_Parms*)Obj)->bVulkanTarget = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::NewProp_bVulkanTarget = { "bVulkanTarget", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(RealisticSunMaterialGenerator_eventGenerateCoronaMaterial_Parms), &Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::NewProp_bVulkanTarget_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventGenerateCoronaMaterial_Parms, ReturnValue), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::NewProp_PackagePath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::NewProp_bVulkanTarget,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URealisticSunMaterialGenerator, nullptr, "GenerateCoronaMaterial", Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::PropPointers), sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::RealisticSunMaterialGenerator_eventGenerateCoronaMaterial_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::Function_MetaDataParams), Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::RealisticSunMaterialGenerator_eventGenerateCoronaMaterial_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URealisticSunMaterialGenerator::execGenerateCoronaMaterial)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_PackagePath);
	P_GET_UBOOL(Z_Param_bVulkanTarget);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInterface**)Z_Param__Result=URealisticSunMaterialGenerator::GenerateCoronaMaterial(Z_Param_PackagePath,Z_Param_bVulkanTarget);
	P_NATIVE_END;
}
// ********** End Class URealisticSunMaterialGenerator Function GenerateCoronaMaterial *************

// ********** Begin Class URealisticSunMaterialGenerator Function GenerateOpticalEffectsMaterial ***
struct Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics
{
	struct RealisticSunMaterialGenerator_eventGenerateOpticalEffectsMaterial_Parms
	{
		FString PackagePath;
		bool bVulkanTarget;
		UMaterialInterface* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Generate post-process material for god rays, lens flare, bloom */" },
#endif
		{ "CPP_Default_bVulkanTarget", "true" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate post-process material for god rays, lens flare, bloom" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PackagePath_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_PackagePath;
	static void NewProp_bVulkanTarget_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bVulkanTarget;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::NewProp_PackagePath = { "PackagePath", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventGenerateOpticalEffectsMaterial_Parms, PackagePath), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PackagePath_MetaData), NewProp_PackagePath_MetaData) };
void Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::NewProp_bVulkanTarget_SetBit(void* Obj)
{
	((RealisticSunMaterialGenerator_eventGenerateOpticalEffectsMaterial_Parms*)Obj)->bVulkanTarget = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::NewProp_bVulkanTarget = { "bVulkanTarget", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(RealisticSunMaterialGenerator_eventGenerateOpticalEffectsMaterial_Parms), &Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::NewProp_bVulkanTarget_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventGenerateOpticalEffectsMaterial_Parms, ReturnValue), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::NewProp_PackagePath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::NewProp_bVulkanTarget,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URealisticSunMaterialGenerator, nullptr, "GenerateOpticalEffectsMaterial", Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::PropPointers), sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::RealisticSunMaterialGenerator_eventGenerateOpticalEffectsMaterial_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::Function_MetaDataParams), Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::RealisticSunMaterialGenerator_eventGenerateOpticalEffectsMaterial_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URealisticSunMaterialGenerator::execGenerateOpticalEffectsMaterial)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_PackagePath);
	P_GET_UBOOL(Z_Param_bVulkanTarget);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInterface**)Z_Param__Result=URealisticSunMaterialGenerator::GenerateOpticalEffectsMaterial(Z_Param_PackagePath,Z_Param_bVulkanTarget);
	P_NATIVE_END;
}
// ********** End Class URealisticSunMaterialGenerator Function GenerateOpticalEffectsMaterial *****

// ********** Begin Class URealisticSunMaterialGenerator Function GenerateProminenceMaterial *******
struct Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics
{
	struct RealisticSunMaterialGenerator_eventGenerateProminenceMaterial_Parms
	{
		FString PackagePath;
		bool bVulkanTarget;
		UMaterialInterface* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Generate prominence material for procedural plasma arcs */" },
#endif
		{ "CPP_Default_bVulkanTarget", "true" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate prominence material for procedural plasma arcs" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PackagePath_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_PackagePath;
	static void NewProp_bVulkanTarget_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bVulkanTarget;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::NewProp_PackagePath = { "PackagePath", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventGenerateProminenceMaterial_Parms, PackagePath), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PackagePath_MetaData), NewProp_PackagePath_MetaData) };
void Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::NewProp_bVulkanTarget_SetBit(void* Obj)
{
	((RealisticSunMaterialGenerator_eventGenerateProminenceMaterial_Parms*)Obj)->bVulkanTarget = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::NewProp_bVulkanTarget = { "bVulkanTarget", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(RealisticSunMaterialGenerator_eventGenerateProminenceMaterial_Parms), &Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::NewProp_bVulkanTarget_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventGenerateProminenceMaterial_Parms, ReturnValue), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::NewProp_PackagePath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::NewProp_bVulkanTarget,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URealisticSunMaterialGenerator, nullptr, "GenerateProminenceMaterial", Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::PropPointers), sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::RealisticSunMaterialGenerator_eventGenerateProminenceMaterial_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::Function_MetaDataParams), Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::RealisticSunMaterialGenerator_eventGenerateProminenceMaterial_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URealisticSunMaterialGenerator::execGenerateProminenceMaterial)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_PackagePath);
	P_GET_UBOOL(Z_Param_bVulkanTarget);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInterface**)Z_Param__Result=URealisticSunMaterialGenerator::GenerateProminenceMaterial(Z_Param_PackagePath,Z_Param_bVulkanTarget);
	P_NATIVE_END;
}
// ********** End Class URealisticSunMaterialGenerator Function GenerateProminenceMaterial *********

// ********** Begin Class URealisticSunMaterialGenerator Function GenerateSurfaceMaterial **********
struct Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics
{
	struct RealisticSunMaterialGenerator_eventGenerateSurfaceMaterial_Parms
	{
		FString PackagePath;
		bool bVulkanTarget;
		UMaterialInterface* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Generate surface material with granulation, sunspots, faculae */" },
#endif
		{ "CPP_Default_bVulkanTarget", "true" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate surface material with granulation, sunspots, faculae" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PackagePath_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_PackagePath;
	static void NewProp_bVulkanTarget_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bVulkanTarget;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::NewProp_PackagePath = { "PackagePath", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventGenerateSurfaceMaterial_Parms, PackagePath), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PackagePath_MetaData), NewProp_PackagePath_MetaData) };
void Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::NewProp_bVulkanTarget_SetBit(void* Obj)
{
	((RealisticSunMaterialGenerator_eventGenerateSurfaceMaterial_Parms*)Obj)->bVulkanTarget = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::NewProp_bVulkanTarget = { "bVulkanTarget", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(RealisticSunMaterialGenerator_eventGenerateSurfaceMaterial_Parms), &Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::NewProp_bVulkanTarget_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventGenerateSurfaceMaterial_Parms, ReturnValue), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::NewProp_PackagePath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::NewProp_bVulkanTarget,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URealisticSunMaterialGenerator, nullptr, "GenerateSurfaceMaterial", Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::PropPointers), sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::RealisticSunMaterialGenerator_eventGenerateSurfaceMaterial_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::Function_MetaDataParams), Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::RealisticSunMaterialGenerator_eventGenerateSurfaceMaterial_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URealisticSunMaterialGenerator::execGenerateSurfaceMaterial)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_PackagePath);
	P_GET_UBOOL(Z_Param_bVulkanTarget);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInterface**)Z_Param__Result=URealisticSunMaterialGenerator::GenerateSurfaceMaterial(Z_Param_PackagePath,Z_Param_bVulkanTarget);
	P_NATIVE_END;
}
// ********** End Class URealisticSunMaterialGenerator Function GenerateSurfaceMaterial ************

// ********** Begin Class URealisticSunMaterialGenerator Function LoadShaderCode *******************
struct Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics
{
	struct RealisticSunMaterialGenerator_eventLoadShaderCode_Parms
	{
		FSunShaderCode ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Shaders" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Get all shader code from .usf files */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Get all shader code from .usf files" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunMaterialGenerator_eventLoadShaderCode_Parms, ReturnValue), Z_Construct_UScriptStruct_FSunShaderCode, METADATA_PARAMS(0, nullptr) }; // 1760162092
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URealisticSunMaterialGenerator, nullptr, "LoadShaderCode", Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::PropPointers), sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::RealisticSunMaterialGenerator_eventLoadShaderCode_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::Function_MetaDataParams), Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::RealisticSunMaterialGenerator_eventLoadShaderCode_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URealisticSunMaterialGenerator::execLoadShaderCode)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FSunShaderCode*)Z_Param__Result=URealisticSunMaterialGenerator::LoadShaderCode();
	P_NATIVE_END;
}
// ********** End Class URealisticSunMaterialGenerator Function LoadShaderCode *********************

// ********** Begin Class URealisticSunMaterialGenerator *******************************************
void URealisticSunMaterialGenerator::StaticRegisterNativesURealisticSunMaterialGenerator()
{
	UClass* Class = URealisticSunMaterialGenerator::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "GenerateAllMaterials", &URealisticSunMaterialGenerator::execGenerateAllMaterials },
		{ "GenerateChromosphereMaterial", &URealisticSunMaterialGenerator::execGenerateChromosphereMaterial },
		{ "GenerateCoronaMaterial", &URealisticSunMaterialGenerator::execGenerateCoronaMaterial },
		{ "GenerateOpticalEffectsMaterial", &URealisticSunMaterialGenerator::execGenerateOpticalEffectsMaterial },
		{ "GenerateProminenceMaterial", &URealisticSunMaterialGenerator::execGenerateProminenceMaterial },
		{ "GenerateSurfaceMaterial", &URealisticSunMaterialGenerator::execGenerateSurfaceMaterial },
		{ "LoadShaderCode", &URealisticSunMaterialGenerator::execLoadShaderCode },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_URealisticSunMaterialGenerator;
UClass* URealisticSunMaterialGenerator::GetPrivateStaticClass()
{
	using TClass = URealisticSunMaterialGenerator;
	if (!Z_Registration_Info_UClass_URealisticSunMaterialGenerator.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("RealisticSunMaterialGenerator"),
			Z_Registration_Info_UClass_URealisticSunMaterialGenerator.InnerSingleton,
			StaticRegisterNativesURealisticSunMaterialGenerator,
			sizeof(TClass),
			alignof(TClass),
			TClass::StaticClassFlags,
			TClass::StaticClassCastFlags(),
			TClass::StaticConfigName(),
			(UClass::ClassConstructorType)InternalConstructor<TClass>,
			(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
			UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
			&TClass::Super::StaticClass,
			&TClass::WithinClass::StaticClass
		);
	}
	return Z_Registration_Info_UClass_URealisticSunMaterialGenerator.InnerSingleton;
}
UClass* Z_Construct_UClass_URealisticSunMaterialGenerator_NoRegister()
{
	return URealisticSunMaterialGenerator::GetPrivateStaticClass();
}
struct Z_Construct_UClass_URealisticSunMaterialGenerator_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Automatic material generator for Realistic Sun System\n * Creates complete material graphs programmatically in C++\n * \n * Target: Linux Vulkan UE5.6\n */" },
#endif
		{ "IncludePath", "RealisticSunMaterialGenerator.h" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Automatic material generator for Realistic Sun System\nCreates complete material graphs programmatically in C++\n\nTarget: Linux Vulkan UE5.6" },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateAllMaterials, "GenerateAllMaterials" }, // 3042098644
		{ &Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateChromosphereMaterial, "GenerateChromosphereMaterial" }, // 985328173
		{ &Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateCoronaMaterial, "GenerateCoronaMaterial" }, // 2880111753
		{ &Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateOpticalEffectsMaterial, "GenerateOpticalEffectsMaterial" }, // 3633153574
		{ &Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateProminenceMaterial, "GenerateProminenceMaterial" }, // 2608050635
		{ &Z_Construct_UFunction_URealisticSunMaterialGenerator_GenerateSurfaceMaterial, "GenerateSurfaceMaterial" }, // 3771044115
		{ &Z_Construct_UFunction_URealisticSunMaterialGenerator_LoadShaderCode, "LoadShaderCode" }, // 1344053661
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<URealisticSunMaterialGenerator>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_URealisticSunMaterialGenerator_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UObject,
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_URealisticSunMaterialGenerator_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_URealisticSunMaterialGenerator_Statics::ClassParams = {
	&URealisticSunMaterialGenerator::StaticClass,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	0,
	0,
	0x001000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_URealisticSunMaterialGenerator_Statics::Class_MetaDataParams), Z_Construct_UClass_URealisticSunMaterialGenerator_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_URealisticSunMaterialGenerator()
{
	if (!Z_Registration_Info_UClass_URealisticSunMaterialGenerator.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_URealisticSunMaterialGenerator.OuterSingleton, Z_Construct_UClass_URealisticSunMaterialGenerator_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_URealisticSunMaterialGenerator.OuterSingleton;
}
URealisticSunMaterialGenerator::URealisticSunMaterialGenerator(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(URealisticSunMaterialGenerator);
URealisticSunMaterialGenerator::~URealisticSunMaterialGenerator() {}
// ********** End Class URealisticSunMaterialGenerator *********************************************

// ********** Begin Class USunMaterialInstanceFactory Function CreateChromosphereMaterialInstance **
struct Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics
{
	struct SunMaterialInstanceFactory_eventCreateChromosphereMaterialInstance_Parms
	{
		UObject* WorldContext;
		UMaterialInterface* ParentMaterial;
		float Intensity;
		float Temperature;
		UMaterialInstanceDynamic* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Create a chromosphere material instance */" },
#endif
		{ "CPP_Default_Intensity", "0.500000" },
		{ "CPP_Default_Temperature", "10000.000000" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Create a chromosphere material instance" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContext;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ParentMaterial;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Intensity;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Temperature;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::NewProp_WorldContext = { "WorldContext", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateChromosphereMaterialInstance_Parms, WorldContext), Z_Construct_UClass_UObject_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::NewProp_ParentMaterial = { "ParentMaterial", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateChromosphereMaterialInstance_Parms, ParentMaterial), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::NewProp_Intensity = { "Intensity", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateChromosphereMaterialInstance_Parms, Intensity), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::NewProp_Temperature = { "Temperature", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateChromosphereMaterialInstance_Parms, Temperature), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateChromosphereMaterialInstance_Parms, ReturnValue), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::NewProp_WorldContext,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::NewProp_ParentMaterial,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::NewProp_Intensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::NewProp_Temperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialInstanceFactory, nullptr, "CreateChromosphereMaterialInstance", Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::SunMaterialInstanceFactory_eventCreateChromosphereMaterialInstance_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::SunMaterialInstanceFactory_eventCreateChromosphereMaterialInstance_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialInstanceFactory::execCreateChromosphereMaterialInstance)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContext);
	P_GET_OBJECT(UMaterialInterface,Z_Param_ParentMaterial);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Intensity);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Temperature);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInstanceDynamic**)Z_Param__Result=USunMaterialInstanceFactory::CreateChromosphereMaterialInstance(Z_Param_WorldContext,Z_Param_ParentMaterial,Z_Param_Intensity,Z_Param_Temperature);
	P_NATIVE_END;
}
// ********** End Class USunMaterialInstanceFactory Function CreateChromosphereMaterialInstance ****

// ********** Begin Class USunMaterialInstanceFactory Function CreateCoronaMaterialInstance ********
struct Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics
{
	struct SunMaterialInstanceFactory_eventCreateCoronaMaterialInstance_Parms
	{
		UObject* WorldContext;
		UMaterialInterface* ParentMaterial;
		float CoronaIntensity;
		float CoronaExtent;
		float CoronaTemperature;
		float ActivityLevel;
		UMaterialInstanceDynamic* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Create a corona material instance */" },
#endif
		{ "CPP_Default_ActivityLevel", "0.500000" },
		{ "CPP_Default_CoronaExtent", "2.500000" },
		{ "CPP_Default_CoronaIntensity", "1.000000" },
		{ "CPP_Default_CoronaTemperature", "2000000.000000" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Create a corona material instance" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContext;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ParentMaterial;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CoronaIntensity;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CoronaExtent;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CoronaTemperature;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ActivityLevel;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_WorldContext = { "WorldContext", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateCoronaMaterialInstance_Parms, WorldContext), Z_Construct_UClass_UObject_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_ParentMaterial = { "ParentMaterial", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateCoronaMaterialInstance_Parms, ParentMaterial), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_CoronaIntensity = { "CoronaIntensity", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateCoronaMaterialInstance_Parms, CoronaIntensity), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_CoronaExtent = { "CoronaExtent", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateCoronaMaterialInstance_Parms, CoronaExtent), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_CoronaTemperature = { "CoronaTemperature", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateCoronaMaterialInstance_Parms, CoronaTemperature), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_ActivityLevel = { "ActivityLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateCoronaMaterialInstance_Parms, ActivityLevel), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateCoronaMaterialInstance_Parms, ReturnValue), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_WorldContext,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_ParentMaterial,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_CoronaIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_CoronaExtent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_CoronaTemperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_ActivityLevel,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialInstanceFactory, nullptr, "CreateCoronaMaterialInstance", Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::SunMaterialInstanceFactory_eventCreateCoronaMaterialInstance_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::SunMaterialInstanceFactory_eventCreateCoronaMaterialInstance_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialInstanceFactory::execCreateCoronaMaterialInstance)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContext);
	P_GET_OBJECT(UMaterialInterface,Z_Param_ParentMaterial);
	P_GET_PROPERTY(FFloatProperty,Z_Param_CoronaIntensity);
	P_GET_PROPERTY(FFloatProperty,Z_Param_CoronaExtent);
	P_GET_PROPERTY(FFloatProperty,Z_Param_CoronaTemperature);
	P_GET_PROPERTY(FFloatProperty,Z_Param_ActivityLevel);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInstanceDynamic**)Z_Param__Result=USunMaterialInstanceFactory::CreateCoronaMaterialInstance(Z_Param_WorldContext,Z_Param_ParentMaterial,Z_Param_CoronaIntensity,Z_Param_CoronaExtent,Z_Param_CoronaTemperature,Z_Param_ActivityLevel);
	P_NATIVE_END;
}
// ********** End Class USunMaterialInstanceFactory Function CreateCoronaMaterialInstance **********

// ********** Begin Class USunMaterialInstanceFactory Function CreateProminenceMaterialInstance ****
struct Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics
{
	struct SunMaterialInstanceFactory_eventCreateProminenceMaterialInstance_Parms
	{
		UObject* WorldContext;
		UMaterialInterface* ParentMaterial;
		float Temperature;
		float Intensity;
		UMaterialInstanceDynamic* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Create a prominence material instance */" },
#endif
		{ "CPP_Default_Intensity", "1.000000" },
		{ "CPP_Default_Temperature", "10000.000000" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Create a prominence material instance" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContext;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ParentMaterial;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Temperature;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Intensity;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::NewProp_WorldContext = { "WorldContext", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateProminenceMaterialInstance_Parms, WorldContext), Z_Construct_UClass_UObject_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::NewProp_ParentMaterial = { "ParentMaterial", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateProminenceMaterialInstance_Parms, ParentMaterial), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::NewProp_Temperature = { "Temperature", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateProminenceMaterialInstance_Parms, Temperature), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::NewProp_Intensity = { "Intensity", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateProminenceMaterialInstance_Parms, Intensity), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateProminenceMaterialInstance_Parms, ReturnValue), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::NewProp_WorldContext,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::NewProp_ParentMaterial,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::NewProp_Temperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::NewProp_Intensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialInstanceFactory, nullptr, "CreateProminenceMaterialInstance", Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::SunMaterialInstanceFactory_eventCreateProminenceMaterialInstance_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::SunMaterialInstanceFactory_eventCreateProminenceMaterialInstance_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialInstanceFactory::execCreateProminenceMaterialInstance)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContext);
	P_GET_OBJECT(UMaterialInterface,Z_Param_ParentMaterial);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Temperature);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Intensity);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInstanceDynamic**)Z_Param__Result=USunMaterialInstanceFactory::CreateProminenceMaterialInstance(Z_Param_WorldContext,Z_Param_ParentMaterial,Z_Param_Temperature,Z_Param_Intensity);
	P_NATIVE_END;
}
// ********** End Class USunMaterialInstanceFactory Function CreateProminenceMaterialInstance ******

// ********** Begin Class USunMaterialInstanceFactory Function CreateSurfaceMaterialInstance *******
struct Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics
{
	struct SunMaterialInstanceFactory_eventCreateSurfaceMaterialInstance_Parms
	{
		UObject* WorldContext;
		UMaterialInterface* ParentMaterial;
		float SurfaceTemperature;
		float GranulationScale;
		float GranulationContrast;
		float ActivityLevel;
		float FlareIntensity;
		UMaterialInstanceDynamic* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Create a complete surface material instance with all parameters */" },
#endif
		{ "CPP_Default_ActivityLevel", "0.500000" },
		{ "CPP_Default_FlareIntensity", "0.000000" },
		{ "CPP_Default_GranulationContrast", "0.300000" },
		{ "CPP_Default_GranulationScale", "1.000000" },
		{ "CPP_Default_SurfaceTemperature", "5778.000000" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Create a complete surface material instance with all parameters" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContext;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ParentMaterial;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SurfaceTemperature;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_GranulationScale;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_GranulationContrast;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ActivityLevel;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_FlareIntensity;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_WorldContext = { "WorldContext", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateSurfaceMaterialInstance_Parms, WorldContext), Z_Construct_UClass_UObject_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_ParentMaterial = { "ParentMaterial", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateSurfaceMaterialInstance_Parms, ParentMaterial), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_SurfaceTemperature = { "SurfaceTemperature", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateSurfaceMaterialInstance_Parms, SurfaceTemperature), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_GranulationScale = { "GranulationScale", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateSurfaceMaterialInstance_Parms, GranulationScale), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_GranulationContrast = { "GranulationContrast", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateSurfaceMaterialInstance_Parms, GranulationContrast), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_ActivityLevel = { "ActivityLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateSurfaceMaterialInstance_Parms, ActivityLevel), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_FlareIntensity = { "FlareIntensity", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateSurfaceMaterialInstance_Parms, FlareIntensity), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventCreateSurfaceMaterialInstance_Parms, ReturnValue), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_WorldContext,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_ParentMaterial,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_SurfaceTemperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_GranulationScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_GranulationContrast,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_ActivityLevel,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_FlareIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialInstanceFactory, nullptr, "CreateSurfaceMaterialInstance", Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::SunMaterialInstanceFactory_eventCreateSurfaceMaterialInstance_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::SunMaterialInstanceFactory_eventCreateSurfaceMaterialInstance_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialInstanceFactory::execCreateSurfaceMaterialInstance)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContext);
	P_GET_OBJECT(UMaterialInterface,Z_Param_ParentMaterial);
	P_GET_PROPERTY(FFloatProperty,Z_Param_SurfaceTemperature);
	P_GET_PROPERTY(FFloatProperty,Z_Param_GranulationScale);
	P_GET_PROPERTY(FFloatProperty,Z_Param_GranulationContrast);
	P_GET_PROPERTY(FFloatProperty,Z_Param_ActivityLevel);
	P_GET_PROPERTY(FFloatProperty,Z_Param_FlareIntensity);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInstanceDynamic**)Z_Param__Result=USunMaterialInstanceFactory::CreateSurfaceMaterialInstance(Z_Param_WorldContext,Z_Param_ParentMaterial,Z_Param_SurfaceTemperature,Z_Param_GranulationScale,Z_Param_GranulationContrast,Z_Param_ActivityLevel,Z_Param_FlareIntensity);
	P_NATIVE_END;
}
// ********** End Class USunMaterialInstanceFactory Function CreateSurfaceMaterialInstance *********

// ********** Begin Class USunMaterialInstanceFactory Function UpdateProminenceParameters **********
struct Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics
{
	struct SunMaterialInstanceFactory_eventUpdateProminenceParameters_Parms
	{
		UMaterialInstanceDynamic* Material;
		TArray<float> Latitudes;
		TArray<float> Longitudes;
		TArray<float> Heights;
		TArray<float> Intensities;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Update prominence data in material */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Update prominence data in material" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Latitudes_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Longitudes_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Heights_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Intensities_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Material;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Latitudes_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Latitudes;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Longitudes_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Longitudes;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Heights_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Heights;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Intensities_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Intensities;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Material = { "Material", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventUpdateProminenceParameters_Parms, Material), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Latitudes_Inner = { "Latitudes", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Latitudes = { "Latitudes", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventUpdateProminenceParameters_Parms, Latitudes), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Latitudes_MetaData), NewProp_Latitudes_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Longitudes_Inner = { "Longitudes", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Longitudes = { "Longitudes", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventUpdateProminenceParameters_Parms, Longitudes), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Longitudes_MetaData), NewProp_Longitudes_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Heights_Inner = { "Heights", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Heights = { "Heights", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventUpdateProminenceParameters_Parms, Heights), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Heights_MetaData), NewProp_Heights_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Intensities_Inner = { "Intensities", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Intensities = { "Intensities", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventUpdateProminenceParameters_Parms, Intensities), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Intensities_MetaData), NewProp_Intensities_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Material,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Latitudes_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Latitudes,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Longitudes_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Longitudes,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Heights_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Heights,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Intensities_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::NewProp_Intensities,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialInstanceFactory, nullptr, "UpdateProminenceParameters", Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::SunMaterialInstanceFactory_eventUpdateProminenceParameters_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::SunMaterialInstanceFactory_eventUpdateProminenceParameters_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialInstanceFactory::execUpdateProminenceParameters)
{
	P_GET_OBJECT(UMaterialInstanceDynamic,Z_Param_Material);
	P_GET_TARRAY_REF(float,Z_Param_Out_Latitudes);
	P_GET_TARRAY_REF(float,Z_Param_Out_Longitudes);
	P_GET_TARRAY_REF(float,Z_Param_Out_Heights);
	P_GET_TARRAY_REF(float,Z_Param_Out_Intensities);
	P_FINISH;
	P_NATIVE_BEGIN;
	USunMaterialInstanceFactory::UpdateProminenceParameters(Z_Param_Material,Z_Param_Out_Latitudes,Z_Param_Out_Longitudes,Z_Param_Out_Heights,Z_Param_Out_Intensities);
	P_NATIVE_END;
}
// ********** End Class USunMaterialInstanceFactory Function UpdateProminenceParameters ************

// ********** Begin Class USunMaterialInstanceFactory Function UpdateSunspotParameters *************
struct Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics
{
	struct SunMaterialInstanceFactory_eventUpdateSunspotParameters_Parms
	{
		UMaterialInstanceDynamic* Material;
		TArray<float> Latitudes;
		TArray<float> Longitudes;
		TArray<float> Sizes;
		TArray<float> Twists;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Update sunspot data in material */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Update sunspot data in material" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Latitudes_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Longitudes_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Sizes_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Twists_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Material;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Latitudes_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Latitudes;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Longitudes_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Longitudes;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Sizes_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Sizes;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Twists_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Twists;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Material = { "Material", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventUpdateSunspotParameters_Parms, Material), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Latitudes_Inner = { "Latitudes", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Latitudes = { "Latitudes", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventUpdateSunspotParameters_Parms, Latitudes), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Latitudes_MetaData), NewProp_Latitudes_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Longitudes_Inner = { "Longitudes", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Longitudes = { "Longitudes", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventUpdateSunspotParameters_Parms, Longitudes), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Longitudes_MetaData), NewProp_Longitudes_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Sizes_Inner = { "Sizes", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Sizes = { "Sizes", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventUpdateSunspotParameters_Parms, Sizes), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Sizes_MetaData), NewProp_Sizes_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Twists_Inner = { "Twists", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Twists = { "Twists", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialInstanceFactory_eventUpdateSunspotParameters_Parms, Twists), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Twists_MetaData), NewProp_Twists_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Material,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Latitudes_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Latitudes,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Longitudes_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Longitudes,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Sizes_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Sizes,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Twists_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::NewProp_Twists,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialInstanceFactory, nullptr, "UpdateSunspotParameters", Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::SunMaterialInstanceFactory_eventUpdateSunspotParameters_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::SunMaterialInstanceFactory_eventUpdateSunspotParameters_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialInstanceFactory::execUpdateSunspotParameters)
{
	P_GET_OBJECT(UMaterialInstanceDynamic,Z_Param_Material);
	P_GET_TARRAY_REF(float,Z_Param_Out_Latitudes);
	P_GET_TARRAY_REF(float,Z_Param_Out_Longitudes);
	P_GET_TARRAY_REF(float,Z_Param_Out_Sizes);
	P_GET_TARRAY_REF(float,Z_Param_Out_Twists);
	P_FINISH;
	P_NATIVE_BEGIN;
	USunMaterialInstanceFactory::UpdateSunspotParameters(Z_Param_Material,Z_Param_Out_Latitudes,Z_Param_Out_Longitudes,Z_Param_Out_Sizes,Z_Param_Out_Twists);
	P_NATIVE_END;
}
// ********** End Class USunMaterialInstanceFactory Function UpdateSunspotParameters ***************

// ********** Begin Class USunMaterialInstanceFactory **********************************************
void USunMaterialInstanceFactory::StaticRegisterNativesUSunMaterialInstanceFactory()
{
	UClass* Class = USunMaterialInstanceFactory::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "CreateChromosphereMaterialInstance", &USunMaterialInstanceFactory::execCreateChromosphereMaterialInstance },
		{ "CreateCoronaMaterialInstance", &USunMaterialInstanceFactory::execCreateCoronaMaterialInstance },
		{ "CreateProminenceMaterialInstance", &USunMaterialInstanceFactory::execCreateProminenceMaterialInstance },
		{ "CreateSurfaceMaterialInstance", &USunMaterialInstanceFactory::execCreateSurfaceMaterialInstance },
		{ "UpdateProminenceParameters", &USunMaterialInstanceFactory::execUpdateProminenceParameters },
		{ "UpdateSunspotParameters", &USunMaterialInstanceFactory::execUpdateSunspotParameters },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USunMaterialInstanceFactory;
UClass* USunMaterialInstanceFactory::GetPrivateStaticClass()
{
	using TClass = USunMaterialInstanceFactory;
	if (!Z_Registration_Info_UClass_USunMaterialInstanceFactory.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("SunMaterialInstanceFactory"),
			Z_Registration_Info_UClass_USunMaterialInstanceFactory.InnerSingleton,
			StaticRegisterNativesUSunMaterialInstanceFactory,
			sizeof(TClass),
			alignof(TClass),
			TClass::StaticClassFlags,
			TClass::StaticClassCastFlags(),
			TClass::StaticConfigName(),
			(UClass::ClassConstructorType)InternalConstructor<TClass>,
			(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
			UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
			&TClass::Super::StaticClass,
			&TClass::WithinClass::StaticClass
		);
	}
	return Z_Registration_Info_UClass_USunMaterialInstanceFactory.InnerSingleton;
}
UClass* Z_Construct_UClass_USunMaterialInstanceFactory_NoRegister()
{
	return USunMaterialInstanceFactory::GetPrivateStaticClass();
}
struct Z_Construct_UClass_USunMaterialInstanceFactory_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Runtime material instance factory for dynamic sun parameters\n */" },
#endif
		{ "IncludePath", "RealisticSunMaterialGenerator.h" },
		{ "ModuleRelativePath", "Public/RealisticSunMaterialGenerator.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Runtime material instance factory for dynamic sun parameters" },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USunMaterialInstanceFactory_CreateChromosphereMaterialInstance, "CreateChromosphereMaterialInstance" }, // 2668670788
		{ &Z_Construct_UFunction_USunMaterialInstanceFactory_CreateCoronaMaterialInstance, "CreateCoronaMaterialInstance" }, // 3378783224
		{ &Z_Construct_UFunction_USunMaterialInstanceFactory_CreateProminenceMaterialInstance, "CreateProminenceMaterialInstance" }, // 3505758860
		{ &Z_Construct_UFunction_USunMaterialInstanceFactory_CreateSurfaceMaterialInstance, "CreateSurfaceMaterialInstance" }, // 1186875201
		{ &Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateProminenceParameters, "UpdateProminenceParameters" }, // 418952306
		{ &Z_Construct_UFunction_USunMaterialInstanceFactory_UpdateSunspotParameters, "UpdateSunspotParameters" }, // 3110159661
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USunMaterialInstanceFactory>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_USunMaterialInstanceFactory_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UObject,
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_USunMaterialInstanceFactory_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_USunMaterialInstanceFactory_Statics::ClassParams = {
	&USunMaterialInstanceFactory::StaticClass,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	0,
	0,
	0x001000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_USunMaterialInstanceFactory_Statics::Class_MetaDataParams), Z_Construct_UClass_USunMaterialInstanceFactory_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_USunMaterialInstanceFactory()
{
	if (!Z_Registration_Info_UClass_USunMaterialInstanceFactory.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USunMaterialInstanceFactory.OuterSingleton, Z_Construct_UClass_USunMaterialInstanceFactory_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_USunMaterialInstanceFactory.OuterSingleton;
}
USunMaterialInstanceFactory::USunMaterialInstanceFactory(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(USunMaterialInstanceFactory);
USunMaterialInstanceFactory::~USunMaterialInstanceFactory() {}
// ********** End Class USunMaterialInstanceFactory ************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h__Script_RealisticSun_Statics
{
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ FSunShaderCode::StaticStruct, Z_Construct_UScriptStruct_FSunShaderCode_Statics::NewStructOps, TEXT("SunShaderCode"), &Z_Registration_Info_UScriptStruct_FSunShaderCode, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FSunShaderCode), 1760162092U) },
		{ FSunMaterialConfig::StaticStruct, Z_Construct_UScriptStruct_FSunMaterialConfig_Statics::NewStructOps, TEXT("SunMaterialConfig"), &Z_Registration_Info_UScriptStruct_FSunMaterialConfig, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FSunMaterialConfig), 2015100578U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_URealisticSunMaterialGenerator, URealisticSunMaterialGenerator::StaticClass, TEXT("URealisticSunMaterialGenerator"), &Z_Registration_Info_UClass_URealisticSunMaterialGenerator, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(URealisticSunMaterialGenerator), 823984300U) },
		{ Z_Construct_UClass_USunMaterialInstanceFactory, USunMaterialInstanceFactory::StaticClass, TEXT("USunMaterialInstanceFactory"), &Z_Registration_Info_UClass_USunMaterialInstanceFactory, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USunMaterialInstanceFactory), 1087766656U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h__Script_RealisticSun_1281897454(TEXT("/Script/RealisticSun"),
	Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h__Script_RealisticSun_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h__Script_RealisticSun_Statics::ClassInfo),
	Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h__Script_RealisticSun_Statics::ScriptStructInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h__Script_RealisticSun_Statics::ScriptStructInfo),
	nullptr, 0);
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
