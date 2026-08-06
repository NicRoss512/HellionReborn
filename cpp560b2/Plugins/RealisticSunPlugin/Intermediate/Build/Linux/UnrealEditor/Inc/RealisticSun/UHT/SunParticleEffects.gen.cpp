// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SunParticleEffects.h"
#include "RealisticSunActor.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

void EmptyLinkFunctionForGeneratedCodeSunParticleEffects() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UClass* Z_Construct_UClass_UObject();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FLinearColor();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector();
NIAGARA_API UClass* Z_Construct_UClass_UNiagaraComponent();
NIAGARA_API UClass* Z_Construct_UClass_UNiagaraSystem_NoRegister();
REALISTICSUN_API UClass* Z_Construct_UClass_USolarParticleDataInterface();
REALISTICSUN_API UClass* Z_Construct_UClass_USolarParticleDataInterface_NoRegister();
REALISTICSUN_API UClass* Z_Construct_UClass_USunParticleEffects();
REALISTICSUN_API UClass* Z_Construct_UClass_USunParticleEffects_NoRegister();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FRealisticProminenceData();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FRealisticSolarFlareData();
UPackage* Z_Construct_UPackage__Script_RealisticSun();
// ********** End Cross Module References **********************************************************

// ********** Begin Class USunParticleEffects Function InitializeSolarEffects **********************
struct Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics
{
	struct SunParticleEffects_eventInitializeSolarEffects_Parms
	{
		float SunRadius;
		float ActivityLevel;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Particles" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Initialize all solar particle systems\n" },
#endif
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Initialize all solar particle systems" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SunRadius;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ActivityLevel;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::NewProp_SunRadius = { "SunRadius", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunParticleEffects_eventInitializeSolarEffects_Parms, SunRadius), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::NewProp_ActivityLevel = { "ActivityLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunParticleEffects_eventInitializeSolarEffects_Parms, ActivityLevel), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::NewProp_SunRadius,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::NewProp_ActivityLevel,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunParticleEffects, nullptr, "InitializeSolarEffects", Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::SunParticleEffects_eventInitializeSolarEffects_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::SunParticleEffects_eventInitializeSolarEffects_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunParticleEffects::execInitializeSolarEffects)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_SunRadius);
	P_GET_PROPERTY(FFloatProperty,Z_Param_ActivityLevel);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->InitializeSolarEffects(Z_Param_SunRadius,Z_Param_ActivityLevel);
	P_NATIVE_END;
}
// ********** End Class USunParticleEffects Function InitializeSolarEffects ************************

// ********** Begin Class USunParticleEffects Function SetSolarWindIntensity ***********************
struct Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics
{
	struct SunParticleEffects_eventSetSolarWindIntensity_Parms
	{
		float Intensity;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Particles" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Update solar wind intensity\n" },
#endif
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Update solar wind intensity" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Intensity;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::NewProp_Intensity = { "Intensity", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunParticleEffects_eventSetSolarWindIntensity_Parms, Intensity), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::NewProp_Intensity,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunParticleEffects, nullptr, "SetSolarWindIntensity", Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::SunParticleEffects_eventSetSolarWindIntensity_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::SunParticleEffects_eventSetSolarWindIntensity_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunParticleEffects::execSetSolarWindIntensity)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Intensity);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetSolarWindIntensity(Z_Param_Intensity);
	P_NATIVE_END;
}
// ********** End Class USunParticleEffects Function SetSolarWindIntensity *************************

// ********** Begin Class USunParticleEffects Function TriggerFlareEffect **************************
struct Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics
{
	struct SunParticleEffects_eventTriggerFlareEffect_Parms
	{
		FRealisticSolarFlareData FlareData;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Particles" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Trigger flare particle burst\n" },
#endif
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Trigger flare particle burst" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FlareData_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_FlareData;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::NewProp_FlareData = { "FlareData", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunParticleEffects_eventTriggerFlareEffect_Parms, FlareData), Z_Construct_UScriptStruct_FRealisticSolarFlareData, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FlareData_MetaData), NewProp_FlareData_MetaData) }; // 2243150412
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::NewProp_FlareData,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunParticleEffects, nullptr, "TriggerFlareEffect", Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::SunParticleEffects_eventTriggerFlareEffect_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04420401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::SunParticleEffects_eventTriggerFlareEffect_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunParticleEffects::execTriggerFlareEffect)
{
	P_GET_STRUCT_REF(FRealisticSolarFlareData,Z_Param_Out_FlareData);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->TriggerFlareEffect(Z_Param_Out_FlareData);
	P_NATIVE_END;
}
// ********** End Class USunParticleEffects Function TriggerFlareEffect ****************************

// ********** Begin Class USunParticleEffects Function UpdateParticleEffects ***********************
struct Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics
{
	struct SunParticleEffects_eventUpdateParticleEffects_Parms
	{
		float DeltaTime;
		FRealisticSolarFlareData FlareData;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Particles" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Update particle effects based on current state\n" },
#endif
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Update particle effects based on current state" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FlareData_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DeltaTime;
	static const UECodeGen_Private::FStructPropertyParams NewProp_FlareData;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::NewProp_DeltaTime = { "DeltaTime", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunParticleEffects_eventUpdateParticleEffects_Parms, DeltaTime), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::NewProp_FlareData = { "FlareData", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunParticleEffects_eventUpdateParticleEffects_Parms, FlareData), Z_Construct_UScriptStruct_FRealisticSolarFlareData, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FlareData_MetaData), NewProp_FlareData_MetaData) }; // 2243150412
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::NewProp_DeltaTime,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::NewProp_FlareData,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunParticleEffects, nullptr, "UpdateParticleEffects", Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::SunParticleEffects_eventUpdateParticleEffects_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04420401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::SunParticleEffects_eventUpdateParticleEffects_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunParticleEffects::execUpdateParticleEffects)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_DeltaTime);
	P_GET_STRUCT_REF(FRealisticSolarFlareData,Z_Param_Out_FlareData);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->UpdateParticleEffects(Z_Param_DeltaTime,Z_Param_Out_FlareData);
	P_NATIVE_END;
}
// ********** End Class USunParticleEffects Function UpdateParticleEffects *************************

// ********** Begin Class USunParticleEffects Function UpdateProminencePositions *******************
struct Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics
{
	struct SunParticleEffects_eventUpdateProminencePositions_Parms
	{
		TArray<FRealisticProminenceData> Prominences;
		float SunRadius;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Particles" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Set prominence positions\n" },
#endif
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Set prominence positions" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Prominences_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_Prominences_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Prominences;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SunRadius;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::NewProp_Prominences_Inner = { "Prominences", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FRealisticProminenceData, METADATA_PARAMS(0, nullptr) }; // 4223718033
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::NewProp_Prominences = { "Prominences", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunParticleEffects_eventUpdateProminencePositions_Parms, Prominences), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Prominences_MetaData), NewProp_Prominences_MetaData) }; // 4223718033
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::NewProp_SunRadius = { "SunRadius", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunParticleEffects_eventUpdateProminencePositions_Parms, SunRadius), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::NewProp_Prominences_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::NewProp_Prominences,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::NewProp_SunRadius,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunParticleEffects, nullptr, "UpdateProminencePositions", Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::SunParticleEffects_eventUpdateProminencePositions_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04420401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::SunParticleEffects_eventUpdateProminencePositions_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunParticleEffects::execUpdateProminencePositions)
{
	P_GET_TARRAY_REF(FRealisticProminenceData,Z_Param_Out_Prominences);
	P_GET_PROPERTY(FFloatProperty,Z_Param_SunRadius);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->UpdateProminencePositions(Z_Param_Out_Prominences,Z_Param_SunRadius);
	P_NATIVE_END;
}
// ********** End Class USunParticleEffects Function UpdateProminencePositions *********************

// ********** Begin Class USunParticleEffects ******************************************************
void USunParticleEffects::StaticRegisterNativesUSunParticleEffects()
{
	UClass* Class = USunParticleEffects::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "InitializeSolarEffects", &USunParticleEffects::execInitializeSolarEffects },
		{ "SetSolarWindIntensity", &USunParticleEffects::execSetSolarWindIntensity },
		{ "TriggerFlareEffect", &USunParticleEffects::execTriggerFlareEffect },
		{ "UpdateParticleEffects", &USunParticleEffects::execUpdateParticleEffects },
		{ "UpdateProminencePositions", &USunParticleEffects::execUpdateProminencePositions },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USunParticleEffects;
UClass* USunParticleEffects::GetPrivateStaticClass()
{
	using TClass = USunParticleEffects;
	if (!Z_Registration_Info_UClass_USunParticleEffects.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("SunParticleEffects"),
			Z_Registration_Info_UClass_USunParticleEffects.InnerSingleton,
			StaticRegisterNativesUSunParticleEffects,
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
	return Z_Registration_Info_UClass_USunParticleEffects.InnerSingleton;
}
UClass* Z_Construct_UClass_USunParticleEffects_NoRegister()
{
	return USunParticleEffects::GetPrivateStaticClass();
}
struct Z_Construct_UClass_USunParticleEffects_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "ClassGroupNames", "Sun" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Niagara-based solar particle effects\n * Handles solar wind, flare particles, and prominence plasma\n */" },
#endif
		{ "HideCategories", "Object Physics Collision Mobility VirtualTexture" },
		{ "IncludePath", "SunParticleEffects.h" },
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Niagara-based solar particle effects\nHandles solar wind, flare particles, and prominence plasma" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SolarWindSystem_MetaData[] = {
		{ "Category", "Assets" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Niagara system assets\n" },
#endif
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Niagara system assets" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FlareSystem_MetaData[] = {
		{ "Category", "Assets" },
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProminenceSystem_MetaData[] = {
		{ "Category", "Assets" },
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CoronaParticleSystem_MetaData[] = {
		{ "Category", "Assets" },
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_SolarWindSystem;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_FlareSystem;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ProminenceSystem;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_CoronaParticleSystem;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USunParticleEffects_InitializeSolarEffects, "InitializeSolarEffects" }, // 3530231825
		{ &Z_Construct_UFunction_USunParticleEffects_SetSolarWindIntensity, "SetSolarWindIntensity" }, // 3748979153
		{ &Z_Construct_UFunction_USunParticleEffects_TriggerFlareEffect, "TriggerFlareEffect" }, // 1209337987
		{ &Z_Construct_UFunction_USunParticleEffects_UpdateParticleEffects, "UpdateParticleEffects" }, // 1242547235
		{ &Z_Construct_UFunction_USunParticleEffects_UpdateProminencePositions, "UpdateProminencePositions" }, // 2206284248
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USunParticleEffects>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_USunParticleEffects_Statics::NewProp_SolarWindSystem = { "SolarWindSystem", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(USunParticleEffects, SolarWindSystem), Z_Construct_UClass_UNiagaraSystem_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SolarWindSystem_MetaData), NewProp_SolarWindSystem_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_USunParticleEffects_Statics::NewProp_FlareSystem = { "FlareSystem", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(USunParticleEffects, FlareSystem), Z_Construct_UClass_UNiagaraSystem_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FlareSystem_MetaData), NewProp_FlareSystem_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_USunParticleEffects_Statics::NewProp_ProminenceSystem = { "ProminenceSystem", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(USunParticleEffects, ProminenceSystem), Z_Construct_UClass_UNiagaraSystem_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProminenceSystem_MetaData), NewProp_ProminenceSystem_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_USunParticleEffects_Statics::NewProp_CoronaParticleSystem = { "CoronaParticleSystem", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(USunParticleEffects, CoronaParticleSystem), Z_Construct_UClass_UNiagaraSystem_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CoronaParticleSystem_MetaData), NewProp_CoronaParticleSystem_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_USunParticleEffects_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunParticleEffects_Statics::NewProp_SolarWindSystem,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunParticleEffects_Statics::NewProp_FlareSystem,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunParticleEffects_Statics::NewProp_ProminenceSystem,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunParticleEffects_Statics::NewProp_CoronaParticleSystem,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_USunParticleEffects_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_USunParticleEffects_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UNiagaraComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_USunParticleEffects_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_USunParticleEffects_Statics::ClassParams = {
	&USunParticleEffects::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_USunParticleEffects_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_USunParticleEffects_Statics::PropPointers),
	0,
	0x00B010A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_USunParticleEffects_Statics::Class_MetaDataParams), Z_Construct_UClass_USunParticleEffects_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_USunParticleEffects()
{
	if (!Z_Registration_Info_UClass_USunParticleEffects.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USunParticleEffects.OuterSingleton, Z_Construct_UClass_USunParticleEffects_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_USunParticleEffects.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR(USunParticleEffects);
USunParticleEffects::~USunParticleEffects() {}
// ********** End Class USunParticleEffects ********************************************************

// ********** Begin Class USolarParticleDataInterface Function CalculateParticleLifetime ***********
struct Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics
{
	struct SolarParticleDataInterface_eventCalculateParticleLifetime_Parms
	{
		float Distance;
		float Speed;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Solar Wind" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Calculate particle lifetime based on distance from sun\n" },
#endif
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate particle lifetime based on distance from sun" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Distance;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Speed;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::NewProp_Distance = { "Distance", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventCalculateParticleLifetime_Parms, Distance), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::NewProp_Speed = { "Speed", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventCalculateParticleLifetime_Parms, Speed), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventCalculateParticleLifetime_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::NewProp_Distance,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::NewProp_Speed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USolarParticleDataInterface, nullptr, "CalculateParticleLifetime", Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::PropPointers), sizeof(Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::SolarParticleDataInterface_eventCalculateParticleLifetime_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::Function_MetaDataParams), Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::SolarParticleDataInterface_eventCalculateParticleLifetime_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USolarParticleDataInterface::execCalculateParticleLifetime)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Distance);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Speed);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USolarParticleDataInterface::CalculateParticleLifetime(Z_Param_Distance,Z_Param_Speed);
	P_NATIVE_END;
}
// ********** End Class USolarParticleDataInterface Function CalculateParticleLifetime *************

// ********** Begin Class USolarParticleDataInterface Function GenerateFlareVelocity ***************
struct Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics
{
	struct SolarParticleDataInterface_eventGenerateFlareVelocity_Parms
	{
		float IntensityClass;
		float Latitude;
		float Longitude;
		int32 Seed;
		FVector ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Flares" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Generate flare particle initial velocity\n" },
#endif
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate flare particle initial velocity" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_IntensityClass;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Latitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Longitude;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Seed;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::NewProp_IntensityClass = { "IntensityClass", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateFlareVelocity_Parms, IntensityClass), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::NewProp_Latitude = { "Latitude", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateFlareVelocity_Parms, Latitude), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::NewProp_Longitude = { "Longitude", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateFlareVelocity_Parms, Longitude), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::NewProp_Seed = { "Seed", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateFlareVelocity_Parms, Seed), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateFlareVelocity_Parms, ReturnValue), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::NewProp_IntensityClass,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::NewProp_Latitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::NewProp_Longitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::NewProp_Seed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USolarParticleDataInterface, nullptr, "GenerateFlareVelocity", Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::PropPointers), sizeof(Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::SolarParticleDataInterface_eventGenerateFlareVelocity_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14822401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::Function_MetaDataParams), Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::SolarParticleDataInterface_eventGenerateFlareVelocity_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USolarParticleDataInterface::execGenerateFlareVelocity)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_IntensityClass);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Latitude);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Longitude);
	P_GET_PROPERTY(FIntProperty,Z_Param_Seed);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FVector*)Z_Param__Result=USolarParticleDataInterface::GenerateFlareVelocity(Z_Param_IntensityClass,Z_Param_Latitude,Z_Param_Longitude,Z_Param_Seed);
	P_NATIVE_END;
}
// ********** End Class USolarParticleDataInterface Function GenerateFlareVelocity *****************

// ********** Begin Class USolarParticleDataInterface Function GenerateProminenceFlow **************
struct Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics
{
	struct SolarParticleDataInterface_eventGenerateProminenceFlow_Parms
	{
		float BaseLatitude;
		float BaseLongitude;
		float Time;
		int32 Seed;
		FVector ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Prominences" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Generate prominence plasma flow direction\n" },
#endif
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate prominence plasma flow direction" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BaseLatitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BaseLongitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Time;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Seed;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::NewProp_BaseLatitude = { "BaseLatitude", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateProminenceFlow_Parms, BaseLatitude), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::NewProp_BaseLongitude = { "BaseLongitude", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateProminenceFlow_Parms, BaseLongitude), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::NewProp_Time = { "Time", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateProminenceFlow_Parms, Time), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::NewProp_Seed = { "Seed", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateProminenceFlow_Parms, Seed), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateProminenceFlow_Parms, ReturnValue), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::NewProp_BaseLatitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::NewProp_BaseLongitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::NewProp_Time,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::NewProp_Seed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USolarParticleDataInterface, nullptr, "GenerateProminenceFlow", Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::PropPointers), sizeof(Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::SolarParticleDataInterface_eventGenerateProminenceFlow_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14822401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::Function_MetaDataParams), Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::SolarParticleDataInterface_eventGenerateProminenceFlow_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USolarParticleDataInterface::execGenerateProminenceFlow)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_BaseLatitude);
	P_GET_PROPERTY(FFloatProperty,Z_Param_BaseLongitude);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Time);
	P_GET_PROPERTY(FIntProperty,Z_Param_Seed);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FVector*)Z_Param__Result=USolarParticleDataInterface::GenerateProminenceFlow(Z_Param_BaseLatitude,Z_Param_BaseLongitude,Z_Param_Time,Z_Param_Seed);
	P_NATIVE_END;
}
// ********** End Class USolarParticleDataInterface Function GenerateProminenceFlow ****************

// ********** Begin Class USolarParticleDataInterface Function GenerateSolarWindVelocity ***********
struct Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics
{
	struct SolarParticleDataInterface_eventGenerateSolarWindVelocity_Parms
	{
		float BaseSpeed;
		float Spread;
		int32 Seed;
		FVector ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Solar Wind" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Generate random solar wind velocity\n" },
#endif
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate random solar wind velocity" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BaseSpeed;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Spread;
	static const UECodeGen_Private::FIntPropertyParams NewProp_Seed;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::NewProp_BaseSpeed = { "BaseSpeed", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateSolarWindVelocity_Parms, BaseSpeed), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::NewProp_Spread = { "Spread", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateSolarWindVelocity_Parms, Spread), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::NewProp_Seed = { "Seed", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateSolarWindVelocity_Parms, Seed), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventGenerateSolarWindVelocity_Parms, ReturnValue), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::NewProp_BaseSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::NewProp_Spread,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::NewProp_Seed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USolarParticleDataInterface, nullptr, "GenerateSolarWindVelocity", Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::PropPointers), sizeof(Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::SolarParticleDataInterface_eventGenerateSolarWindVelocity_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14822401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::Function_MetaDataParams), Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::SolarParticleDataInterface_eventGenerateSolarWindVelocity_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USolarParticleDataInterface::execGenerateSolarWindVelocity)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_BaseSpeed);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Spread);
	P_GET_PROPERTY(FIntProperty,Z_Param_Seed);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FVector*)Z_Param__Result=USolarParticleDataInterface::GenerateSolarWindVelocity(Z_Param_BaseSpeed,Z_Param_Spread,Z_Param_Seed);
	P_NATIVE_END;
}
// ********** End Class USolarParticleDataInterface Function GenerateSolarWindVelocity *************

// ********** Begin Class USolarParticleDataInterface Function TemperatureToParticleColor **********
struct Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics
{
	struct SolarParticleDataInterface_eventTemperatureToParticleColor_Parms
	{
		float Temperature;
		FLinearColor ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Particles" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Calculate particle color based on temperature\n" },
#endif
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate particle color based on temperature" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Temperature;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::NewProp_Temperature = { "Temperature", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventTemperatureToParticleColor_Parms, Temperature), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SolarParticleDataInterface_eventTemperatureToParticleColor_Parms, ReturnValue), Z_Construct_UScriptStruct_FLinearColor, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::NewProp_Temperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USolarParticleDataInterface, nullptr, "TemperatureToParticleColor", Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::PropPointers), sizeof(Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::SolarParticleDataInterface_eventTemperatureToParticleColor_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14822401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::Function_MetaDataParams), Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::SolarParticleDataInterface_eventTemperatureToParticleColor_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USolarParticleDataInterface::execTemperatureToParticleColor)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Temperature);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FLinearColor*)Z_Param__Result=USolarParticleDataInterface::TemperatureToParticleColor(Z_Param_Temperature);
	P_NATIVE_END;
}
// ********** End Class USolarParticleDataInterface Function TemperatureToParticleColor ************

// ********** Begin Class USolarParticleDataInterface **********************************************
void USolarParticleDataInterface::StaticRegisterNativesUSolarParticleDataInterface()
{
	UClass* Class = USolarParticleDataInterface::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "CalculateParticleLifetime", &USolarParticleDataInterface::execCalculateParticleLifetime },
		{ "GenerateFlareVelocity", &USolarParticleDataInterface::execGenerateFlareVelocity },
		{ "GenerateProminenceFlow", &USolarParticleDataInterface::execGenerateProminenceFlow },
		{ "GenerateSolarWindVelocity", &USolarParticleDataInterface::execGenerateSolarWindVelocity },
		{ "TemperatureToParticleColor", &USolarParticleDataInterface::execTemperatureToParticleColor },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USolarParticleDataInterface;
UClass* USolarParticleDataInterface::GetPrivateStaticClass()
{
	using TClass = USolarParticleDataInterface;
	if (!Z_Registration_Info_UClass_USolarParticleDataInterface.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("SolarParticleDataInterface"),
			Z_Registration_Info_UClass_USolarParticleDataInterface.InnerSingleton,
			StaticRegisterNativesUSolarParticleDataInterface,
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
	return Z_Registration_Info_UClass_USolarParticleDataInterface.InnerSingleton;
}
UClass* Z_Construct_UClass_USolarParticleDataInterface_NoRegister()
{
	return USolarParticleDataInterface::GetPrivateStaticClass();
}
struct Z_Construct_UClass_USolarParticleDataInterface_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Data interface for solar particle simulations\n */" },
#endif
		{ "IncludePath", "SunParticleEffects.h" },
		{ "ModuleRelativePath", "Public/SunParticleEffects.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Data interface for solar particle simulations" },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USolarParticleDataInterface_CalculateParticleLifetime, "CalculateParticleLifetime" }, // 3924446567
		{ &Z_Construct_UFunction_USolarParticleDataInterface_GenerateFlareVelocity, "GenerateFlareVelocity" }, // 2135903488
		{ &Z_Construct_UFunction_USolarParticleDataInterface_GenerateProminenceFlow, "GenerateProminenceFlow" }, // 2893778272
		{ &Z_Construct_UFunction_USolarParticleDataInterface_GenerateSolarWindVelocity, "GenerateSolarWindVelocity" }, // 792923382
		{ &Z_Construct_UFunction_USolarParticleDataInterface_TemperatureToParticleColor, "TemperatureToParticleColor" }, // 1639666045
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USolarParticleDataInterface>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_USolarParticleDataInterface_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UObject,
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_USolarParticleDataInterface_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_USolarParticleDataInterface_Statics::ClassParams = {
	&USolarParticleDataInterface::StaticClass,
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
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_USolarParticleDataInterface_Statics::Class_MetaDataParams), Z_Construct_UClass_USolarParticleDataInterface_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_USolarParticleDataInterface()
{
	if (!Z_Registration_Info_UClass_USolarParticleDataInterface.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USolarParticleDataInterface.OuterSingleton, Z_Construct_UClass_USolarParticleDataInterface_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_USolarParticleDataInterface.OuterSingleton;
}
USolarParticleDataInterface::USolarParticleDataInterface(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(USolarParticleDataInterface);
USolarParticleDataInterface::~USolarParticleDataInterface() {}
// ********** End Class USolarParticleDataInterface ************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h__Script_RealisticSun_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USunParticleEffects, USunParticleEffects::StaticClass, TEXT("USunParticleEffects"), &Z_Registration_Info_UClass_USunParticleEffects, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USunParticleEffects), 742413695U) },
		{ Z_Construct_UClass_USolarParticleDataInterface, USolarParticleDataInterface::StaticClass, TEXT("USolarParticleDataInterface"), &Z_Registration_Info_UClass_USolarParticleDataInterface, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USolarParticleDataInterface), 4032274445U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h__Script_RealisticSun_4087739135(TEXT("/Script/RealisticSun"),
	Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h__Script_RealisticSun_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h__Script_RealisticSun_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
