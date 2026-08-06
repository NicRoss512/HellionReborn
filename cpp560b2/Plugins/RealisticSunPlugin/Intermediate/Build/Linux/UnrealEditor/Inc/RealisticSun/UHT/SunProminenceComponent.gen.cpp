// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SunProminenceComponent.h"
#include "RealisticSunActor.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

void EmptyLinkFunctionForGeneratedCodeSunProminenceComponent() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_USceneComponent();
PROCEDURALMESHCOMPONENT_API UClass* Z_Construct_UClass_UProceduralMeshComponent();
REALISTICSUN_API UClass* Z_Construct_UClass_USunProminenceComponent();
REALISTICSUN_API UClass* Z_Construct_UClass_USunProminenceComponent_NoRegister();
REALISTICSUN_API UClass* Z_Construct_UClass_USunProminenceManager();
REALISTICSUN_API UClass* Z_Construct_UClass_USunProminenceManager_NoRegister();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FRealisticProminenceData();
UPackage* Z_Construct_UPackage__Script_RealisticSun();
// ********** End Cross Module References **********************************************************

// ********** Begin Class USunProminenceComponent Function ClearGeometry ***************************
struct Z_Construct_UFunction_USunProminenceComponent_ClearGeometry_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Prominence" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Clear all geometry */" },
#endif
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Clear all geometry" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunProminenceComponent_ClearGeometry_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunProminenceComponent, nullptr, "ClearGeometry", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceComponent_ClearGeometry_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunProminenceComponent_ClearGeometry_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_USunProminenceComponent_ClearGeometry()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunProminenceComponent_ClearGeometry_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunProminenceComponent::execClearGeometry)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ClearGeometry();
	P_NATIVE_END;
}
// ********** End Class USunProminenceComponent Function ClearGeometry *****************************

// ********** Begin Class USunProminenceComponent Function GenerateGeometry ************************
struct Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics
{
	struct SunProminenceComponent_eventGenerateGeometry_Parms
	{
		FRealisticProminenceData Data;
		float SunRadius;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Prominence" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n         * Generate prominence geometry from data\n         * @param Data Prominence parameters\n         * @param SunRadius Radius of the sun in world units\n         */" },
#endif
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate prominence geometry from data\n@param Data Prominence parameters\n@param SunRadius Radius of the sun in world units" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Data_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_Data;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SunRadius;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::NewProp_Data = { "Data", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunProminenceComponent_eventGenerateGeometry_Parms, Data), Z_Construct_UScriptStruct_FRealisticProminenceData, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Data_MetaData), NewProp_Data_MetaData) }; // 4223718033
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::NewProp_SunRadius = { "SunRadius", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunProminenceComponent_eventGenerateGeometry_Parms, SunRadius), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::NewProp_Data,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::NewProp_SunRadius,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunProminenceComponent, nullptr, "GenerateGeometry", Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::SunProminenceComponent_eventGenerateGeometry_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04420401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::SunProminenceComponent_eventGenerateGeometry_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunProminenceComponent::execGenerateGeometry)
{
	P_GET_STRUCT_REF(FRealisticProminenceData,Z_Param_Out_Data);
	P_GET_PROPERTY(FFloatProperty,Z_Param_SunRadius);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->GenerateGeometry(Z_Param_Out_Data,Z_Param_SunRadius);
	P_NATIVE_END;
}
// ********** End Class USunProminenceComponent Function GenerateGeometry **************************

// ********** Begin Class USunProminenceComponent Function UpdateAnimation *************************
struct Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics
{
	struct SunProminenceComponent_eventUpdateAnimation_Parms
	{
		float DeltaTime;
		float Time;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Prominence" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n         * Update prominence animation\n         * @param DeltaTime Frame delta time\n         * @param Time Current game time\n         */" },
#endif
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Update prominence animation\n@param DeltaTime Frame delta time\n@param Time Current game time" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DeltaTime;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Time;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::NewProp_DeltaTime = { "DeltaTime", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunProminenceComponent_eventUpdateAnimation_Parms, DeltaTime), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::NewProp_Time = { "Time", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunProminenceComponent_eventUpdateAnimation_Parms, Time), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::NewProp_DeltaTime,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::NewProp_Time,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunProminenceComponent, nullptr, "UpdateAnimation", Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::SunProminenceComponent_eventUpdateAnimation_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::SunProminenceComponent_eventUpdateAnimation_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunProminenceComponent::execUpdateAnimation)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_DeltaTime);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Time);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->UpdateAnimation(Z_Param_DeltaTime,Z_Param_Time);
	P_NATIVE_END;
}
// ********** End Class USunProminenceComponent Function UpdateAnimation ***************************

// ********** Begin Class USunProminenceComponent **************************************************
void USunProminenceComponent::StaticRegisterNativesUSunProminenceComponent()
{
	UClass* Class = USunProminenceComponent::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "ClearGeometry", &USunProminenceComponent::execClearGeometry },
		{ "GenerateGeometry", &USunProminenceComponent::execGenerateGeometry },
		{ "UpdateAnimation", &USunProminenceComponent::execUpdateAnimation },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USunProminenceComponent;
UClass* USunProminenceComponent::GetPrivateStaticClass()
{
	using TClass = USunProminenceComponent;
	if (!Z_Registration_Info_UClass_USunProminenceComponent.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("SunProminenceComponent"),
			Z_Registration_Info_UClass_USunProminenceComponent.InnerSingleton,
			StaticRegisterNativesUSunProminenceComponent,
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
	return Z_Registration_Info_UClass_USunProminenceComponent.InnerSingleton;
}
UClass* Z_Construct_UClass_USunProminenceComponent_NoRegister()
{
	return USunProminenceComponent::GetPrivateStaticClass();
}
struct Z_Construct_UClass_USunProminenceComponent_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "BlueprintType", "true" },
		{ "ClassGroupNames", "Sun" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Procedural geometry component for solar prominences\n * Generates arch-like plasma structures following magnetic field lines\n */" },
#endif
		{ "HideCategories", "Object LOD Mobility Trigger" },
		{ "IncludePath", "SunProminenceComponent.h" },
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
		{ "ObjectInitializerConstructorDeclared", "" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Procedural geometry component for solar prominences\nGenerates arch-like plasma structures following magnetic field lines" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ArchSegments_MetaData[] = {
		{ "Category", "Configuration" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Resolution of arch segments */" },
#endif
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Resolution of arch segments" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CrossSectionSegments_MetaData[] = {
		{ "Category", "Configuration" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Resolution around cross-section */" },
#endif
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Resolution around cross-section" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PlasmaRadius_MetaData[] = {
		{ "Category", "Configuration" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Base plasma tube radius (fraction of sun radius) */" },
#endif
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Base plasma tube radius (fraction of sun radius)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RadiusVariation_MetaData[] = {
		{ "Category", "Configuration" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Plasma radius variation factor */" },
#endif
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Plasma radius variation factor" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FIntPropertyParams NewProp_ArchSegments;
	static const UECodeGen_Private::FIntPropertyParams NewProp_CrossSectionSegments;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_PlasmaRadius;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RadiusVariation;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USunProminenceComponent_ClearGeometry, "ClearGeometry" }, // 2413532143
		{ &Z_Construct_UFunction_USunProminenceComponent_GenerateGeometry, "GenerateGeometry" }, // 2756210217
		{ &Z_Construct_UFunction_USunProminenceComponent_UpdateAnimation, "UpdateAnimation" }, // 1383573017
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USunProminenceComponent>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_USunProminenceComponent_Statics::NewProp_ArchSegments = { "ArchSegments", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(USunProminenceComponent, ArchSegments), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ArchSegments_MetaData), NewProp_ArchSegments_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_USunProminenceComponent_Statics::NewProp_CrossSectionSegments = { "CrossSectionSegments", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(USunProminenceComponent, CrossSectionSegments), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CrossSectionSegments_MetaData), NewProp_CrossSectionSegments_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_USunProminenceComponent_Statics::NewProp_PlasmaRadius = { "PlasmaRadius", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(USunProminenceComponent, PlasmaRadius), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PlasmaRadius_MetaData), NewProp_PlasmaRadius_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_USunProminenceComponent_Statics::NewProp_RadiusVariation = { "RadiusVariation", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(USunProminenceComponent, RadiusVariation), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RadiusVariation_MetaData), NewProp_RadiusVariation_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_USunProminenceComponent_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunProminenceComponent_Statics::NewProp_ArchSegments,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunProminenceComponent_Statics::NewProp_CrossSectionSegments,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunProminenceComponent_Statics::NewProp_PlasmaRadius,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunProminenceComponent_Statics::NewProp_RadiusVariation,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_USunProminenceComponent_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_USunProminenceComponent_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UProceduralMeshComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_USunProminenceComponent_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_USunProminenceComponent_Statics::ClassParams = {
	&USunProminenceComponent::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_USunProminenceComponent_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_USunProminenceComponent_Statics::PropPointers),
	0,
	0x00B000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_USunProminenceComponent_Statics::Class_MetaDataParams), Z_Construct_UClass_USunProminenceComponent_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_USunProminenceComponent()
{
	if (!Z_Registration_Info_UClass_USunProminenceComponent.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USunProminenceComponent.OuterSingleton, Z_Construct_UClass_USunProminenceComponent_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_USunProminenceComponent.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR(USunProminenceComponent);
USunProminenceComponent::~USunProminenceComponent() {}
// ********** End Class USunProminenceComponent ****************************************************

// ********** Begin Class USunProminenceManager Function GetActiveProminences **********************
struct Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics
{
	struct SunProminenceManager_eventGetActiveProminences_Parms
	{
		TArray<USunProminenceComponent*> ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Prominences" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Get all active prominences */" },
#endif
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Get all active prominences" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ReturnValue_MetaData[] = {
		{ "EditInline", "true" },
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::NewProp_ReturnValue_Inner = { "ReturnValue", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UClass_USunProminenceComponent_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x001000800800058a, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunProminenceManager_eventGetActiveProminences_Parms, ReturnValue), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ReturnValue_MetaData), NewProp_ReturnValue_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::NewProp_ReturnValue_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunProminenceManager, nullptr, "GetActiveProminences", Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::SunProminenceManager_eventGetActiveProminences_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::SunProminenceManager_eventGetActiveProminences_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunProminenceManager_GetActiveProminences()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunProminenceManager_GetActiveProminences_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunProminenceManager::execGetActiveProminences)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(TArray<USunProminenceComponent*>*)Z_Param__Result=P_THIS->GetActiveProminences();
	P_NATIVE_END;
}
// ********** End Class USunProminenceManager Function GetActiveProminences ************************

// ********** Begin Class USunProminenceManager Function RemoveProminence **************************
struct Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics
{
	struct SunProminenceManager_eventRemoveProminence_Parms
	{
		USunProminenceComponent* Prominence;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Prominences" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Remove a prominence */" },
#endif
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Remove a prominence" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Prominence_MetaData[] = {
		{ "EditInline", "true" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Prominence;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::NewProp_Prominence = { "Prominence", nullptr, (EPropertyFlags)0x0010000000080080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunProminenceManager_eventRemoveProminence_Parms, Prominence), Z_Construct_UClass_USunProminenceComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Prominence_MetaData), NewProp_Prominence_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::NewProp_Prominence,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunProminenceManager, nullptr, "RemoveProminence", Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::SunProminenceManager_eventRemoveProminence_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::SunProminenceManager_eventRemoveProminence_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunProminenceManager_RemoveProminence()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunProminenceManager_RemoveProminence_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunProminenceManager::execRemoveProminence)
{
	P_GET_OBJECT(USunProminenceComponent,Z_Param_Prominence);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->RemoveProminence(Z_Param_Prominence);
	P_NATIVE_END;
}
// ********** End Class USunProminenceManager Function RemoveProminence ****************************

// ********** Begin Class USunProminenceManager Function SpawnProminence ***************************
struct Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics
{
	struct SunProminenceManager_eventSpawnProminence_Parms
	{
		FRealisticProminenceData Data;
		float SunRadius;
		USunProminenceComponent* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Prominences" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Spawn a new prominence */" },
#endif
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Spawn a new prominence" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Data_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ReturnValue_MetaData[] = {
		{ "EditInline", "true" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_Data;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SunRadius;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::NewProp_Data = { "Data", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunProminenceManager_eventSpawnProminence_Parms, Data), Z_Construct_UScriptStruct_FRealisticProminenceData, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Data_MetaData), NewProp_Data_MetaData) }; // 4223718033
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::NewProp_SunRadius = { "SunRadius", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunProminenceManager_eventSpawnProminence_Parms, SunRadius), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000080588, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunProminenceManager_eventSpawnProminence_Parms, ReturnValue), Z_Construct_UClass_USunProminenceComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ReturnValue_MetaData), NewProp_ReturnValue_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::NewProp_Data,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::NewProp_SunRadius,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunProminenceManager, nullptr, "SpawnProminence", Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::SunProminenceManager_eventSpawnProminence_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04420401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::SunProminenceManager_eventSpawnProminence_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunProminenceManager_SpawnProminence()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunProminenceManager_SpawnProminence_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunProminenceManager::execSpawnProminence)
{
	P_GET_STRUCT_REF(FRealisticProminenceData,Z_Param_Out_Data);
	P_GET_PROPERTY(FFloatProperty,Z_Param_SunRadius);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(USunProminenceComponent**)Z_Param__Result=P_THIS->SpawnProminence(Z_Param_Out_Data,Z_Param_SunRadius);
	P_NATIVE_END;
}
// ********** End Class USunProminenceManager Function SpawnProminence *****************************

// ********** Begin Class USunProminenceManager Function UpdateAllProminences **********************
struct Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics
{
	struct SunProminenceManager_eventUpdateAllProminences_Parms
	{
		float DeltaTime;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Prominences" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Update all prominences */" },
#endif
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Update all prominences" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DeltaTime;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::NewProp_DeltaTime = { "DeltaTime", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunProminenceManager_eventUpdateAllProminences_Parms, DeltaTime), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::NewProp_DeltaTime,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunProminenceManager, nullptr, "UpdateAllProminences", Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::SunProminenceManager_eventUpdateAllProminences_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::SunProminenceManager_eventUpdateAllProminences_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunProminenceManager::execUpdateAllProminences)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_DeltaTime);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->UpdateAllProminences(Z_Param_DeltaTime);
	P_NATIVE_END;
}
// ********** End Class USunProminenceManager Function UpdateAllProminences ************************

// ********** Begin Class USunProminenceManager ****************************************************
void USunProminenceManager::StaticRegisterNativesUSunProminenceManager()
{
	UClass* Class = USunProminenceManager::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "GetActiveProminences", &USunProminenceManager::execGetActiveProminences },
		{ "RemoveProminence", &USunProminenceManager::execRemoveProminence },
		{ "SpawnProminence", &USunProminenceManager::execSpawnProminence },
		{ "UpdateAllProminences", &USunProminenceManager::execUpdateAllProminences },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USunProminenceManager;
UClass* USunProminenceManager::GetPrivateStaticClass()
{
	using TClass = USunProminenceManager;
	if (!Z_Registration_Info_UClass_USunProminenceManager.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("SunProminenceManager"),
			Z_Registration_Info_UClass_USunProminenceManager.InnerSingleton,
			StaticRegisterNativesUSunProminenceManager,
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
	return Z_Registration_Info_UClass_USunProminenceManager.InnerSingleton;
}
UClass* Z_Construct_UClass_USunProminenceManager_NoRegister()
{
	return USunProminenceManager::GetPrivateStaticClass();
}
struct Z_Construct_UClass_USunProminenceManager_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "ClassGroupNames", "Sun" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Component for managing multiple prominence instances\n */" },
#endif
		{ "HideCategories", "Trigger PhysicsVolume" },
		{ "IncludePath", "SunProminenceComponent.h" },
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Component for managing multiple prominence instances" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ActiveProminences_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_InactivePool_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/SunProminenceComponent.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ActiveProminences_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_ActiveProminences;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_InactivePool_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_InactivePool;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USunProminenceManager_GetActiveProminences, "GetActiveProminences" }, // 1783843998
		{ &Z_Construct_UFunction_USunProminenceManager_RemoveProminence, "RemoveProminence" }, // 1057471746
		{ &Z_Construct_UFunction_USunProminenceManager_SpawnProminence, "SpawnProminence" }, // 317895070
		{ &Z_Construct_UFunction_USunProminenceManager_UpdateAllProminences, "UpdateAllProminences" }, // 291490983
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USunProminenceManager>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_USunProminenceManager_Statics::NewProp_ActiveProminences_Inner = { "ActiveProminences", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UClass_USunProminenceComponent_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UClass_USunProminenceManager_Statics::NewProp_ActiveProminences = { "ActiveProminences", nullptr, (EPropertyFlags)0x0040008000000008, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(USunProminenceManager, ActiveProminences), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ActiveProminences_MetaData), NewProp_ActiveProminences_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_USunProminenceManager_Statics::NewProp_InactivePool_Inner = { "InactivePool", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UClass_USunProminenceComponent_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UClass_USunProminenceManager_Statics::NewProp_InactivePool = { "InactivePool", nullptr, (EPropertyFlags)0x0040008000000008, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(USunProminenceManager, InactivePool), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_InactivePool_MetaData), NewProp_InactivePool_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_USunProminenceManager_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunProminenceManager_Statics::NewProp_ActiveProminences_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunProminenceManager_Statics::NewProp_ActiveProminences,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunProminenceManager_Statics::NewProp_InactivePool_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_USunProminenceManager_Statics::NewProp_InactivePool,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_USunProminenceManager_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_USunProminenceManager_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_USceneComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_USunProminenceManager_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_USunProminenceManager_Statics::ClassParams = {
	&USunProminenceManager::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_USunProminenceManager_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_USunProminenceManager_Statics::PropPointers),
	0,
	0x00B000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_USunProminenceManager_Statics::Class_MetaDataParams), Z_Construct_UClass_USunProminenceManager_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_USunProminenceManager()
{
	if (!Z_Registration_Info_UClass_USunProminenceManager.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USunProminenceManager.OuterSingleton, Z_Construct_UClass_USunProminenceManager_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_USunProminenceManager.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR(USunProminenceManager);
USunProminenceManager::~USunProminenceManager() {}
// ********** End Class USunProminenceManager ******************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h__Script_RealisticSun_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USunProminenceComponent, USunProminenceComponent::StaticClass, TEXT("USunProminenceComponent"), &Z_Registration_Info_UClass_USunProminenceComponent, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USunProminenceComponent), 4247748943U) },
		{ Z_Construct_UClass_USunProminenceManager, USunProminenceManager::StaticClass, TEXT("USunProminenceManager"), &Z_Registration_Info_UClass_USunProminenceManager, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USunProminenceManager), 3876327211U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h__Script_RealisticSun_562619759(TEXT("/Script/RealisticSun"),
	Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h__Script_RealisticSun_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h__Script_RealisticSun_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
