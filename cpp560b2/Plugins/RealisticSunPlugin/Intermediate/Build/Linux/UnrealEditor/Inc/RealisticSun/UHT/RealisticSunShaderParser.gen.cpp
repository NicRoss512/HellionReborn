// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "RealisticSunShaderParser.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

void EmptyLinkFunctionForGeneratedCodeRealisticSunShaderParser() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UClass* Z_Construct_UClass_UObject();
REALISTICSUN_API UClass* Z_Construct_UClass_URealisticSunShaderParser();
REALISTICSUN_API UClass* Z_Construct_UClass_URealisticSunShaderParser_NoRegister();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FSunParsedShaderFile();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FSunShaderFunctionDefinition();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FSunShaderUniformParameter();
UPackage* Z_Construct_UPackage__Script_RealisticSun();
// ********** End Cross Module References **********************************************************

// ********** Begin ScriptStruct FSunShaderFunctionDefinition **************************************
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FSunShaderFunctionDefinition;
class UScriptStruct* FSunShaderFunctionDefinition::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_FSunShaderFunctionDefinition.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_FSunShaderFunctionDefinition.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FSunShaderFunctionDefinition, (UObject*)Z_Construct_UPackage__Script_RealisticSun(), TEXT("SunShaderFunctionDefinition"));
	}
	return Z_Registration_Info_UScriptStruct_FSunShaderFunctionDefinition.OuterSingleton;
}
struct Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Shader function definition extracted from .usf file\n */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Shader function definition extracted from .usf file" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FunctionName_MetaData[] = {
		{ "Category", "SunShaderFunctionDefinition" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Function name\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Function name" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_HLSLCode_MetaData[] = {
		{ "Category", "SunShaderFunctionDefinition" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Full HLSL code\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Full HLSL code" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_InputNames_MetaData[] = {
		{ "Category", "SunShaderFunctionDefinition" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Input parameter names\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Input parameter names" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_InputTypes_MetaData[] = {
		{ "Category", "SunShaderFunctionDefinition" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Input parameter types (float, float2, float3, etc.)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Input parameter types (float, float2, float3, etc.)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OutputType_MetaData[] = {
		{ "Category", "SunShaderFunctionDefinition" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Output type\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Output type" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Dependencies_MetaData[] = {
		{ "Category", "SunShaderFunctionDefinition" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Dependencies (other functions this function calls)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Dependencies (other functions this function calls)" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_FunctionName;
	static const UECodeGen_Private::FStrPropertyParams NewProp_HLSLCode;
	static const UECodeGen_Private::FStrPropertyParams NewProp_InputNames_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_InputNames;
	static const UECodeGen_Private::FStrPropertyParams NewProp_InputTypes_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_InputTypes;
	static const UECodeGen_Private::FStrPropertyParams NewProp_OutputType;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Dependencies_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Dependencies;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FSunShaderFunctionDefinition>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_FunctionName = { "FunctionName", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderFunctionDefinition, FunctionName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FunctionName_MetaData), NewProp_FunctionName_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_HLSLCode = { "HLSLCode", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderFunctionDefinition, HLSLCode), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_HLSLCode_MetaData), NewProp_HLSLCode_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_InputNames_Inner = { "InputNames", nullptr, (EPropertyFlags)0x0000000000020000, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_InputNames = { "InputNames", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderFunctionDefinition, InputNames), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_InputNames_MetaData), NewProp_InputNames_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_InputTypes_Inner = { "InputTypes", nullptr, (EPropertyFlags)0x0000000000020000, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_InputTypes = { "InputTypes", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderFunctionDefinition, InputTypes), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_InputTypes_MetaData), NewProp_InputTypes_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_OutputType = { "OutputType", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderFunctionDefinition, OutputType), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OutputType_MetaData), NewProp_OutputType_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_Dependencies_Inner = { "Dependencies", nullptr, (EPropertyFlags)0x0000000000020000, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_Dependencies = { "Dependencies", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderFunctionDefinition, Dependencies), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Dependencies_MetaData), NewProp_Dependencies_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_FunctionName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_HLSLCode,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_InputNames_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_InputNames,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_InputTypes_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_InputTypes,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_OutputType,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_Dependencies_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewProp_Dependencies,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
	nullptr,
	&NewStructOps,
	"SunShaderFunctionDefinition",
	Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::PropPointers),
	sizeof(FSunShaderFunctionDefinition),
	alignof(FSunShaderFunctionDefinition),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FSunShaderFunctionDefinition()
{
	if (!Z_Registration_Info_UScriptStruct_FSunShaderFunctionDefinition.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FSunShaderFunctionDefinition.InnerSingleton, Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_FSunShaderFunctionDefinition.InnerSingleton;
}
// ********** End ScriptStruct FSunShaderFunctionDefinition ****************************************

// ********** Begin ScriptStruct FSunShaderUniformParameter ****************************************
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FSunShaderUniformParameter;
class UScriptStruct* FSunShaderUniformParameter::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_FSunShaderUniformParameter.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_FSunShaderUniformParameter.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FSunShaderUniformParameter, (UObject*)Z_Construct_UPackage__Script_RealisticSun(), TEXT("SunShaderUniformParameter"));
	}
	return Z_Registration_Info_UScriptStruct_FSunShaderUniformParameter.OuterSingleton;
}
struct Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Uniform parameter extracted from shader\n */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Uniform parameter extracted from shader" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ParameterName_MetaData[] = {
		{ "Category", "SunShaderUniformParameter" },
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ParameterType_MetaData[] = {
		{ "Category", "SunShaderUniformParameter" },
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DefaultValue_MetaData[] = {
		{ "Category", "SunShaderUniformParameter" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// float, float2, float3, float4, int\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "float, float2, float3, float4, int" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Category_MetaData[] = {
		{ "Category", "SunShaderUniformParameter" },
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_ParameterName;
	static const UECodeGen_Private::FStrPropertyParams NewProp_ParameterType;
	static const UECodeGen_Private::FStrPropertyParams NewProp_DefaultValue;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Category;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FSunShaderUniformParameter>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::NewProp_ParameterName = { "ParameterName", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderUniformParameter, ParameterName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ParameterName_MetaData), NewProp_ParameterName_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::NewProp_ParameterType = { "ParameterType", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderUniformParameter, ParameterType), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ParameterType_MetaData), NewProp_ParameterType_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::NewProp_DefaultValue = { "DefaultValue", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderUniformParameter, DefaultValue), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DefaultValue_MetaData), NewProp_DefaultValue_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::NewProp_Category = { "Category", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunShaderUniformParameter, Category), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Category_MetaData), NewProp_Category_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::NewProp_ParameterName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::NewProp_ParameterType,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::NewProp_DefaultValue,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::NewProp_Category,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
	nullptr,
	&NewStructOps,
	"SunShaderUniformParameter",
	Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::PropPointers),
	sizeof(FSunShaderUniformParameter),
	alignof(FSunShaderUniformParameter),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FSunShaderUniformParameter()
{
	if (!Z_Registration_Info_UScriptStruct_FSunShaderUniformParameter.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FSunShaderUniformParameter.InnerSingleton, Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_FSunShaderUniformParameter.InnerSingleton;
}
// ********** End ScriptStruct FSunShaderUniformParameter ******************************************

// ********** Begin ScriptStruct FSunParsedShaderFile **********************************************
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FSunParsedShaderFile;
class UScriptStruct* FSunParsedShaderFile::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_FSunParsedShaderFile.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_FSunParsedShaderFile.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FSunParsedShaderFile, (UObject*)Z_Construct_UPackage__Script_RealisticSun(), TEXT("SunParsedShaderFile"));
	}
	return Z_Registration_Info_UScriptStruct_FSunParsedShaderFile.OuterSingleton;
}
struct Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Parsed shader file data\n */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Parsed shader file data" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ShaderName_MetaData[] = {
		{ "Category", "SunParsedShaderFile" },
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FilePath_MetaData[] = {
		{ "Category", "SunParsedShaderFile" },
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Functions_MetaData[] = {
		{ "Category", "SunParsedShaderFile" },
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Uniforms_MetaData[] = {
		{ "Category", "SunParsedShaderFile" },
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MainFunctionCode_MetaData[] = {
		{ "Category", "SunParsedShaderFile" },
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_ShaderName;
	static const UECodeGen_Private::FStrPropertyParams NewProp_FilePath;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Functions_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Functions;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Uniforms_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Uniforms;
	static const UECodeGen_Private::FStrPropertyParams NewProp_MainFunctionCode;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FSunParsedShaderFile>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_ShaderName = { "ShaderName", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunParsedShaderFile, ShaderName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ShaderName_MetaData), NewProp_ShaderName_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_FilePath = { "FilePath", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunParsedShaderFile, FilePath), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FilePath_MetaData), NewProp_FilePath_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_Functions_Inner = { "Functions", nullptr, (EPropertyFlags)0x0000000000020000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FSunShaderFunctionDefinition, METADATA_PARAMS(0, nullptr) }; // 1577610633
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_Functions = { "Functions", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunParsedShaderFile, Functions), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Functions_MetaData), NewProp_Functions_MetaData) }; // 1577610633
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_Uniforms_Inner = { "Uniforms", nullptr, (EPropertyFlags)0x0000000000020000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FSunShaderUniformParameter, METADATA_PARAMS(0, nullptr) }; // 27061834
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_Uniforms = { "Uniforms", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunParsedShaderFile, Uniforms), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Uniforms_MetaData), NewProp_Uniforms_MetaData) }; // 27061834
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_MainFunctionCode = { "MainFunctionCode", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FSunParsedShaderFile, MainFunctionCode), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MainFunctionCode_MetaData), NewProp_MainFunctionCode_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_ShaderName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_FilePath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_Functions_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_Functions,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_Uniforms_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_Uniforms,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewProp_MainFunctionCode,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
	nullptr,
	&NewStructOps,
	"SunParsedShaderFile",
	Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::PropPointers),
	sizeof(FSunParsedShaderFile),
	alignof(FSunParsedShaderFile),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FSunParsedShaderFile()
{
	if (!Z_Registration_Info_UScriptStruct_FSunParsedShaderFile.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FSunParsedShaderFile.InnerSingleton, Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_FSunParsedShaderFile.InnerSingleton;
}
// ********** End ScriptStruct FSunParsedShaderFile ************************************************

// ********** Begin Class URealisticSunShaderParser Function ParseAllShaders ***********************
struct Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics
{
	struct RealisticSunShaderParser_eventParseAllShaders_Parms
	{
		FString ShaderDirectory;
		TArray<FSunParsedShaderFile> ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Shaders" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Parse all shader files in the Shaders directory\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Parse all shader files in the Shaders directory" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ShaderDirectory_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_ShaderDirectory;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::NewProp_ShaderDirectory = { "ShaderDirectory", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunShaderParser_eventParseAllShaders_Parms, ShaderDirectory), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ShaderDirectory_MetaData), NewProp_ShaderDirectory_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::NewProp_ReturnValue_Inner = { "ReturnValue", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FSunParsedShaderFile, METADATA_PARAMS(0, nullptr) }; // 2952404872
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunShaderParser_eventParseAllShaders_Parms, ReturnValue), EArrayPropertyFlags::None, METADATA_PARAMS(0, nullptr) }; // 2952404872
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::NewProp_ShaderDirectory,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::NewProp_ReturnValue_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URealisticSunShaderParser, nullptr, "ParseAllShaders", Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::PropPointers), sizeof(Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::RealisticSunShaderParser_eventParseAllShaders_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::Function_MetaDataParams), Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::RealisticSunShaderParser_eventParseAllShaders_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URealisticSunShaderParser::execParseAllShaders)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_ShaderDirectory);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(TArray<FSunParsedShaderFile>*)Z_Param__Result=URealisticSunShaderParser::ParseAllShaders(Z_Param_ShaderDirectory);
	P_NATIVE_END;
}
// ********** End Class URealisticSunShaderParser Function ParseAllShaders *************************

// ********** Begin Class URealisticSunShaderParser Function ParseShaderFile ***********************
struct Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics
{
	struct RealisticSunShaderParser_eventParseShaderFile_Parms
	{
		FString FilePath;
		FSunParsedShaderFile ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Shaders" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Parse a single .usf file\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Parse a single .usf file" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FilePath_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_FilePath;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::NewProp_FilePath = { "FilePath", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunShaderParser_eventParseShaderFile_Parms, FilePath), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FilePath_MetaData), NewProp_FilePath_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunShaderParser_eventParseShaderFile_Parms, ReturnValue), Z_Construct_UScriptStruct_FSunParsedShaderFile, METADATA_PARAMS(0, nullptr) }; // 2952404872
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::NewProp_FilePath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URealisticSunShaderParser, nullptr, "ParseShaderFile", Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::PropPointers), sizeof(Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::RealisticSunShaderParser_eventParseShaderFile_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::Function_MetaDataParams), Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::RealisticSunShaderParser_eventParseShaderFile_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URealisticSunShaderParser::execParseShaderFile)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_FilePath);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FSunParsedShaderFile*)Z_Param__Result=URealisticSunShaderParser::ParseShaderFile(Z_Param_FilePath);
	P_NATIVE_END;
}
// ********** End Class URealisticSunShaderParser Function ParseShaderFile *************************

// ********** Begin Class URealisticSunShaderParser ************************************************
void URealisticSunShaderParser::StaticRegisterNativesURealisticSunShaderParser()
{
	UClass* Class = URealisticSunShaderParser::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "ParseAllShaders", &URealisticSunShaderParser::execParseAllShaders },
		{ "ParseShaderFile", &URealisticSunShaderParser::execParseShaderFile },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_URealisticSunShaderParser;
UClass* URealisticSunShaderParser::GetPrivateStaticClass()
{
	using TClass = URealisticSunShaderParser;
	if (!Z_Registration_Info_UClass_URealisticSunShaderParser.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("RealisticSunShaderParser"),
			Z_Registration_Info_UClass_URealisticSunShaderParser.InnerSingleton,
			StaticRegisterNativesURealisticSunShaderParser,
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
	return Z_Registration_Info_UClass_URealisticSunShaderParser.InnerSingleton;
}
UClass* Z_Construct_UClass_URealisticSunShaderParser_NoRegister()
{
	return URealisticSunShaderParser::GetPrivateStaticClass();
}
struct Z_Construct_UClass_URealisticSunShaderParser_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Shader parser and HLSL extractor for Realistic Sun materials\n * Handles .usf file parsing for Linux Vulkan UE5.6 compatibility\n */" },
#endif
		{ "IncludePath", "RealisticSunShaderParser.h" },
		{ "ModuleRelativePath", "Public/RealisticSunShaderParser.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Shader parser and HLSL extractor for Realistic Sun materials\nHandles .usf file parsing for Linux Vulkan UE5.6 compatibility" },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_URealisticSunShaderParser_ParseAllShaders, "ParseAllShaders" }, // 2182442857
		{ &Z_Construct_UFunction_URealisticSunShaderParser_ParseShaderFile, "ParseShaderFile" }, // 3139535046
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<URealisticSunShaderParser>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_URealisticSunShaderParser_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UObject,
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_URealisticSunShaderParser_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_URealisticSunShaderParser_Statics::ClassParams = {
	&URealisticSunShaderParser::StaticClass,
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
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_URealisticSunShaderParser_Statics::Class_MetaDataParams), Z_Construct_UClass_URealisticSunShaderParser_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_URealisticSunShaderParser()
{
	if (!Z_Registration_Info_UClass_URealisticSunShaderParser.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_URealisticSunShaderParser.OuterSingleton, Z_Construct_UClass_URealisticSunShaderParser_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_URealisticSunShaderParser.OuterSingleton;
}
URealisticSunShaderParser::URealisticSunShaderParser(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(URealisticSunShaderParser);
URealisticSunShaderParser::~URealisticSunShaderParser() {}
// ********** End Class URealisticSunShaderParser **************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h__Script_RealisticSun_Statics
{
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ FSunShaderFunctionDefinition::StaticStruct, Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics::NewStructOps, TEXT("SunShaderFunctionDefinition"), &Z_Registration_Info_UScriptStruct_FSunShaderFunctionDefinition, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FSunShaderFunctionDefinition), 1577610633U) },
		{ FSunShaderUniformParameter::StaticStruct, Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics::NewStructOps, TEXT("SunShaderUniformParameter"), &Z_Registration_Info_UScriptStruct_FSunShaderUniformParameter, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FSunShaderUniformParameter), 27061834U) },
		{ FSunParsedShaderFile::StaticStruct, Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics::NewStructOps, TEXT("SunParsedShaderFile"), &Z_Registration_Info_UScriptStruct_FSunParsedShaderFile, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FSunParsedShaderFile), 2952404872U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_URealisticSunShaderParser, URealisticSunShaderParser::StaticClass, TEXT("URealisticSunShaderParser"), &Z_Registration_Info_UClass_URealisticSunShaderParser, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(URealisticSunShaderParser), 2806847684U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h__Script_RealisticSun_63301018(TEXT("/Script/RealisticSun"),
	Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h__Script_RealisticSun_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h__Script_RealisticSun_Statics::ClassInfo),
	Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h__Script_RealisticSun_Statics::ScriptStructInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h__Script_RealisticSun_Statics::ScriptStructInfo),
	nullptr, 0);
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
