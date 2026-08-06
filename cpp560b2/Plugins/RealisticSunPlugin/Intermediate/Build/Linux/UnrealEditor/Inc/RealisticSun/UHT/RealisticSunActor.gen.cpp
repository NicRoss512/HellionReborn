// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "RealisticSunActor.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

void EmptyLinkFunctionForGeneratedCodeRealisticSunActor() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FLinearColor();
ENGINE_API UClass* Z_Construct_UClass_AActor();
ENGINE_API UClass* Z_Construct_UClass_UBillboardComponent_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_UMaterialInterface_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_UStaticMeshComponent_NoRegister();
PROCEDURALMESHCOMPONENT_API UClass* Z_Construct_UClass_UProceduralMeshComponent_NoRegister();
REALISTICSUN_API UClass* Z_Construct_UClass_ARealisticSunActor();
REALISTICSUN_API UClass* Z_Construct_UClass_ARealisticSunActor_NoRegister();
REALISTICSUN_API UEnum* Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel();
REALISTICSUN_API UFunction* Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature();
REALISTICSUN_API UFunction* Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FRealisticProminenceData();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FRealisticSolarFlareData();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FRealisticSunspotData();
UPackage* Z_Construct_UPackage__Script_RealisticSun();
// ********** End Cross Module References **********************************************************

// ********** Begin Enum ERealisticSunActivityLevel ************************************************
static FEnumRegistrationInfo Z_Registration_Info_UEnum_ERealisticSunActivityLevel;
static UEnum* ERealisticSunActivityLevel_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_ERealisticSunActivityLevel.OuterSingleton)
	{
		Z_Registration_Info_UEnum_ERealisticSunActivityLevel.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel, (UObject*)Z_Construct_UPackage__Script_RealisticSun(), TEXT("ERealisticSunActivityLevel"));
	}
	return Z_Registration_Info_UEnum_ERealisticSunActivityLevel.OuterSingleton;
}
template<> REALISTICSUN_API UEnum* StaticEnum<ERealisticSunActivityLevel>()
{
	return ERealisticSunActivityLevel_StaticEnum();
}
struct Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Enumeration for sun activity levels affecting all visual phenomena\n */" },
#endif
		{ "High.DisplayName", "High Activity" },
		{ "High.Name", "ERealisticSunActivityLevel::High" },
		{ "Low.DisplayName", "Low Activity" },
		{ "Low.Name", "ERealisticSunActivityLevel::Low" },
		{ "Maximum.DisplayName", "Solar Maximum" },
		{ "Maximum.Name", "ERealisticSunActivityLevel::Maximum" },
		{ "Minimum.DisplayName", "Solar Minimum" },
		{ "Minimum.Name", "ERealisticSunActivityLevel::Minimum" },
		{ "Moderate.DisplayName", "Moderate Activity" },
		{ "Moderate.Name", "ERealisticSunActivityLevel::Moderate" },
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enumeration for sun activity levels affecting all visual phenomena" },
#endif
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "ERealisticSunActivityLevel::Minimum", (int64)ERealisticSunActivityLevel::Minimum },
		{ "ERealisticSunActivityLevel::Low", (int64)ERealisticSunActivityLevel::Low },
		{ "ERealisticSunActivityLevel::Moderate", (int64)ERealisticSunActivityLevel::Moderate },
		{ "ERealisticSunActivityLevel::High", (int64)ERealisticSunActivityLevel::High },
		{ "ERealisticSunActivityLevel::Maximum", (int64)ERealisticSunActivityLevel::Maximum },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_RealisticSun,
	nullptr,
	"ERealisticSunActivityLevel",
	"ERealisticSunActivityLevel",
	Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel_Statics::Enum_MetaDataParams), Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel()
{
	if (!Z_Registration_Info_UEnum_ERealisticSunActivityLevel.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_ERealisticSunActivityLevel.InnerSingleton, Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_ERealisticSunActivityLevel.InnerSingleton;
}
// ********** End Enum ERealisticSunActivityLevel **************************************************

// ********** Begin ScriptStruct FRealisticSunspotData *********************************************
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FRealisticSunspotData;
class UScriptStruct* FRealisticSunspotData::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_FRealisticSunspotData.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_FRealisticSunspotData.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FRealisticSunspotData, (UObject*)Z_Construct_UPackage__Script_RealisticSun(), TEXT("RealisticSunspotData"));
	}
	return Z_Registration_Info_UScriptStruct_FRealisticSunspotData.OuterSingleton;
}
struct Z_Construct_UScriptStruct_FRealisticSunspotData_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Structure defining a sunspot with physically accurate parameters\n */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Structure defining a sunspot with physically accurate parameters" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Latitude_MetaData[] = {
		{ "Category", "Sunspot" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Latitude on sun surface (degrees, -90 to 90)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Latitude on sun surface (degrees, -90 to 90)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Longitude_MetaData[] = {
		{ "Category", "Sunspot" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Longitude on sun surface (degrees, -180 to 180)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Longitude on sun surface (degrees, -180 to 180)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RelativeSize_MetaData[] = {
		{ "Category", "Sunspot" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Size relative to sun radius (0.0 - 0.1)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Size relative to sun radius (0.0 - 0.1)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_UmbraIntensity_MetaData[] = {
		{ "Category", "Sunspot" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Umbral intensity (darker center, 0.0 - 1.0)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Umbral intensity (darker center, 0.0 - 1.0)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PenumbraRatio_MetaData[] = {
		{ "Category", "Sunspot" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Penumbra intensity ratio\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Penumbra intensity ratio" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_TwistAngle_MetaData[] = {
		{ "Category", "Sunspot" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Rotation/magnetic twist angle\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Rotation/magnetic twist angle" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Age_MetaData[] = {
		{ "Category", "Sunspot" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Age in simulation hours\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Age in simulation hours" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Lifespan_MetaData[] = {
		{ "Category", "Sunspot" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Lifespan in simulation hours\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Lifespan in simulation hours" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Latitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Longitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RelativeSize;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_UmbraIntensity;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_PenumbraRatio;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_TwistAngle;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Age;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Lifespan;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FRealisticSunspotData>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_Latitude = { "Latitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSunspotData, Latitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Latitude_MetaData), NewProp_Latitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_Longitude = { "Longitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSunspotData, Longitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Longitude_MetaData), NewProp_Longitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_RelativeSize = { "RelativeSize", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSunspotData, RelativeSize), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RelativeSize_MetaData), NewProp_RelativeSize_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_UmbraIntensity = { "UmbraIntensity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSunspotData, UmbraIntensity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_UmbraIntensity_MetaData), NewProp_UmbraIntensity_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_PenumbraRatio = { "PenumbraRatio", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSunspotData, PenumbraRatio), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PenumbraRatio_MetaData), NewProp_PenumbraRatio_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_TwistAngle = { "TwistAngle", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSunspotData, TwistAngle), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_TwistAngle_MetaData), NewProp_TwistAngle_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_Age = { "Age", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSunspotData, Age), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Age_MetaData), NewProp_Age_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_Lifespan = { "Lifespan", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSunspotData, Lifespan), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Lifespan_MetaData), NewProp_Lifespan_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_Latitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_Longitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_RelativeSize,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_UmbraIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_PenumbraRatio,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_TwistAngle,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_Age,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewProp_Lifespan,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
	nullptr,
	&NewStructOps,
	"RealisticSunspotData",
	Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::PropPointers),
	sizeof(FRealisticSunspotData),
	alignof(FRealisticSunspotData),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FRealisticSunspotData()
{
	if (!Z_Registration_Info_UScriptStruct_FRealisticSunspotData.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FRealisticSunspotData.InnerSingleton, Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_FRealisticSunspotData.InnerSingleton;
}
// ********** End ScriptStruct FRealisticSunspotData ***********************************************

// ********** Begin ScriptStruct FRealisticProminenceData ******************************************
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FRealisticProminenceData;
class UScriptStruct* FRealisticProminenceData::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_FRealisticProminenceData.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_FRealisticProminenceData.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FRealisticProminenceData, (UObject*)Z_Construct_UPackage__Script_RealisticSun(), TEXT("RealisticProminenceData"));
	}
	return Z_Registration_Info_UScriptStruct_FRealisticProminenceData.OuterSingleton;
}
struct Z_Construct_UScriptStruct_FRealisticProminenceData_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Structure defining a prominence event\n */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Structure defining a prominence event" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BaseLatitude_MetaData[] = {
		{ "Category", "Prominence" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Base latitude on sun surface\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Base latitude on sun surface" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BaseLongitude_MetaData[] = {
		{ "Category", "Prominence" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Base longitude\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Base longitude" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_HeightExtent_MetaData[] = {
		{ "Category", "Prominence" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Height extent in solar radii\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Height extent in solar radii" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ArcSpan_MetaData[] = {
		{ "Category", "Prominence" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Arc span in degrees\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Arc span in degrees" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Temperature_MetaData[] = {
		{ "Category", "Prominence" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Plasma temperature (Kelvin, affects color)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Plasma temperature (Kelvin, affects color)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Velocity_MetaData[] = {
		{ "Category", "Prominence" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Velocity for animation\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Velocity for animation" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Intensity_MetaData[] = {
		{ "Category", "Prominence" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Intensity multiplier\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Intensity multiplier" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BaseLatitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BaseLongitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_HeightExtent;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ArcSpan;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Temperature;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Velocity;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Intensity;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FRealisticProminenceData>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_BaseLatitude = { "BaseLatitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticProminenceData, BaseLatitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BaseLatitude_MetaData), NewProp_BaseLatitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_BaseLongitude = { "BaseLongitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticProminenceData, BaseLongitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BaseLongitude_MetaData), NewProp_BaseLongitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_HeightExtent = { "HeightExtent", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticProminenceData, HeightExtent), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_HeightExtent_MetaData), NewProp_HeightExtent_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_ArcSpan = { "ArcSpan", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticProminenceData, ArcSpan), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ArcSpan_MetaData), NewProp_ArcSpan_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_Temperature = { "Temperature", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticProminenceData, Temperature), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Temperature_MetaData), NewProp_Temperature_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_Velocity = { "Velocity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticProminenceData, Velocity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Velocity_MetaData), NewProp_Velocity_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_Intensity = { "Intensity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticProminenceData, Intensity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Intensity_MetaData), NewProp_Intensity_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_BaseLatitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_BaseLongitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_HeightExtent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_ArcSpan,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_Temperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_Velocity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewProp_Intensity,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
	nullptr,
	&NewStructOps,
	"RealisticProminenceData",
	Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::PropPointers),
	sizeof(FRealisticProminenceData),
	alignof(FRealisticProminenceData),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FRealisticProminenceData()
{
	if (!Z_Registration_Info_UScriptStruct_FRealisticProminenceData.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FRealisticProminenceData.InnerSingleton, Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_FRealisticProminenceData.InnerSingleton;
}
// ********** End ScriptStruct FRealisticProminenceData ********************************************

// ********** Begin ScriptStruct FRealisticSolarFlareData ******************************************
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FRealisticSolarFlareData;
class UScriptStruct* FRealisticSolarFlareData::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_FRealisticSolarFlareData.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_FRealisticSolarFlareData.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FRealisticSolarFlareData, (UObject*)Z_Construct_UPackage__Script_RealisticSun(), TEXT("RealisticSolarFlareData"));
	}
	return Z_Registration_Info_UScriptStruct_FRealisticSolarFlareData.OuterSingleton;
}
struct Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Structure for solar flare parameters\n */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Structure for solar flare parameters" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_IntensityClass_MetaData[] = {
		{ "Category", "Flare" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Flare class (A, B, C, M, X) as intensity multiplier\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Flare class (A, B, C, M, X) as intensity multiplier" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Duration_MetaData[] = {
		{ "Category", "Flare" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Duration in simulation seconds\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Duration in simulation seconds" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Latitude_MetaData[] = {
		{ "Category", "Flare" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Position on surface (latitude)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Position on surface (latitude)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Longitude_MetaData[] = {
		{ "Category", "Flare" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Position on surface (longitude)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Position on surface (longitude)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PeakTime_MetaData[] = {
		{ "Category", "Flare" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Peak time offset (0-1 normalized)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Peak time offset (0-1 normalized)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Progress_MetaData[] = {
		{ "Category", "Flare" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Current progress (0-1)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Current progress (0-1)" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_IntensityClass;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Duration;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Latitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Longitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_PeakTime;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Progress;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FRealisticSolarFlareData>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_IntensityClass = { "IntensityClass", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSolarFlareData, IntensityClass), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_IntensityClass_MetaData), NewProp_IntensityClass_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_Duration = { "Duration", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSolarFlareData, Duration), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Duration_MetaData), NewProp_Duration_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_Latitude = { "Latitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSolarFlareData, Latitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Latitude_MetaData), NewProp_Latitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_Longitude = { "Longitude", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSolarFlareData, Longitude), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Longitude_MetaData), NewProp_Longitude_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_PeakTime = { "PeakTime", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSolarFlareData, PeakTime), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PeakTime_MetaData), NewProp_PeakTime_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_Progress = { "Progress", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FRealisticSolarFlareData, Progress), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Progress_MetaData), NewProp_Progress_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_IntensityClass,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_Duration,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_Latitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_Longitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_PeakTime,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewProp_Progress,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::PropPointers) < 2048);
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
	nullptr,
	&NewStructOps,
	"RealisticSolarFlareData",
	Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::PropPointers),
	sizeof(FRealisticSolarFlareData),
	alignof(FRealisticSolarFlareData),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FRealisticSolarFlareData()
{
	if (!Z_Registration_Info_UScriptStruct_FRealisticSolarFlareData.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FRealisticSolarFlareData.InnerSingleton, Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::StructParams);
	}
	return Z_Registration_Info_UScriptStruct_FRealisticSolarFlareData.InnerSingleton;
}
// ********** End ScriptStruct FRealisticSolarFlareData ********************************************

// ********** Begin Delegate FOnRealisticSolarFlareEvent *******************************************
struct Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics
{
	struct _Script_RealisticSun_eventOnRealisticSolarFlareEvent_Parms
	{
		FRealisticSolarFlareData FlareData;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Dynamic delegate for solar events\n */" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Dynamic delegate for solar events" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FlareData_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_FlareData;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::NewProp_FlareData = { "FlareData", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_RealisticSun_eventOnRealisticSolarFlareEvent_Parms, FlareData), Z_Construct_UScriptStruct_FRealisticSolarFlareData, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FlareData_MetaData), NewProp_FlareData_MetaData) }; // 2243150412
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::NewProp_FlareData,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::PropPointers) < 2048);
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_RealisticSun, nullptr, "OnRealisticSolarFlareEvent__DelegateSignature", Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::PropPointers), sizeof(Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::_Script_RealisticSun_eventOnRealisticSolarFlareEvent_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00530000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::_Script_RealisticSun_eventOnRealisticSolarFlareEvent_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnRealisticSolarFlareEvent_DelegateWrapper(const FMulticastScriptDelegate& OnRealisticSolarFlareEvent, FRealisticSolarFlareData const& FlareData)
{
	struct _Script_RealisticSun_eventOnRealisticSolarFlareEvent_Parms
	{
		FRealisticSolarFlareData FlareData;
	};
	_Script_RealisticSun_eventOnRealisticSolarFlareEvent_Parms Parms;
	Parms.FlareData=FlareData;
	OnRealisticSolarFlareEvent.ProcessMulticastDelegate<UObject>(&Parms);
}
// ********** End Delegate FOnRealisticSolarFlareEvent *********************************************

// ********** Begin Delegate FOnRealisticProminenceEvent *******************************************
struct Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics
{
	struct _Script_RealisticSun_eventOnRealisticProminenceEvent_Parms
	{
		FRealisticProminenceData ProminenceData;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProminenceData_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_ProminenceData;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::NewProp_ProminenceData = { "ProminenceData", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_RealisticSun_eventOnRealisticProminenceEvent_Parms, ProminenceData), Z_Construct_UScriptStruct_FRealisticProminenceData, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProminenceData_MetaData), NewProp_ProminenceData_MetaData) }; // 4223718033
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::NewProp_ProminenceData,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::PropPointers) < 2048);
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_RealisticSun, nullptr, "OnRealisticProminenceEvent__DelegateSignature", Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::PropPointers), sizeof(Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::_Script_RealisticSun_eventOnRealisticProminenceEvent_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00530000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::_Script_RealisticSun_eventOnRealisticProminenceEvent_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnRealisticProminenceEvent_DelegateWrapper(const FMulticastScriptDelegate& OnRealisticProminenceEvent, FRealisticProminenceData const& ProminenceData)
{
	struct _Script_RealisticSun_eventOnRealisticProminenceEvent_Parms
	{
		FRealisticProminenceData ProminenceData;
	};
	_Script_RealisticSun_eventOnRealisticProminenceEvent_Parms Parms;
	Parms.ProminenceData=ProminenceData;
	OnRealisticProminenceEvent.ProcessMulticastDelegate<UObject>(&Parms);
}
// ********** End Delegate FOnRealisticProminenceEvent *********************************************

// ********** Begin Class ARealisticSunActor Function BlackbodyRadiance ****************************
struct Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics
{
	struct RealisticSunActor_eventBlackbodyRadiance_Parms
	{
		float Temperature;
		float WavelengthNm;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Calculate blackbody radiance at given wavelength\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate blackbody radiance at given wavelength" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Temperature;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_WavelengthNm;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::NewProp_Temperature = { "Temperature", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventBlackbodyRadiance_Parms, Temperature), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::NewProp_WavelengthNm = { "WavelengthNm", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventBlackbodyRadiance_Parms, WavelengthNm), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventBlackbodyRadiance_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::NewProp_Temperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::NewProp_WavelengthNm,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ARealisticSunActor, nullptr, "BlackbodyRadiance", Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::PropPointers), sizeof(Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::RealisticSunActor_eventBlackbodyRadiance_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::Function_MetaDataParams), Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::RealisticSunActor_eventBlackbodyRadiance_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ARealisticSunActor::execBlackbodyRadiance)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Temperature);
	P_GET_PROPERTY(FFloatProperty,Z_Param_WavelengthNm);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=ARealisticSunActor::BlackbodyRadiance(Z_Param_Temperature,Z_Param_WavelengthNm);
	P_NATIVE_END;
}
// ********** End Class ARealisticSunActor Function BlackbodyRadiance ******************************

// ********** Begin Class ARealisticSunActor Function GenerateProceduralSunspots *******************
struct Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics
{
	struct RealisticSunActor_eventGenerateProceduralSunspots_Parms
	{
		int32 Count;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Generation" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Generate procedural sunspots based on activity level\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate procedural sunspots based on activity level" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FIntPropertyParams NewProp_Count;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::NewProp_Count = { "Count", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventGenerateProceduralSunspots_Parms, Count), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::NewProp_Count,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ARealisticSunActor, nullptr, "GenerateProceduralSunspots", Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::PropPointers), sizeof(Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::RealisticSunActor_eventGenerateProceduralSunspots_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::Function_MetaDataParams), Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::RealisticSunActor_eventGenerateProceduralSunspots_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ARealisticSunActor::execGenerateProceduralSunspots)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_Count);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->GenerateProceduralSunspots(Z_Param_Count);
	P_NATIVE_END;
}
// ********** End Class ARealisticSunActor Function GenerateProceduralSunspots *********************

// ********** Begin Class ARealisticSunActor Function GetCoronaMID *********************************
struct Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics
{
	struct RealisticSunActor_eventGetCoronaMID_Parms
	{
		UMaterialInstanceDynamic* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Get the corona dynamic material instance\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Get the corona dynamic material instance" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventGetCoronaMID_Parms, ReturnValue), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ARealisticSunActor, nullptr, "GetCoronaMID", Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::PropPointers), sizeof(Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::RealisticSunActor_eventGetCoronaMID_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::Function_MetaDataParams), Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::RealisticSunActor_eventGetCoronaMID_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ARealisticSunActor::execGetCoronaMID)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInstanceDynamic**)Z_Param__Result=P_THIS->GetCoronaMID();
	P_NATIVE_END;
}
// ********** End Class ARealisticSunActor Function GetCoronaMID ***********************************

// ********** Begin Class ARealisticSunActor Function GetCurrentRotationAngle **********************
struct Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics
{
	struct RealisticSunActor_eventGetCurrentRotationAngle_Parms
	{
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun State" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Get current rotation angle in degrees\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Get current rotation angle in degrees" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventGetCurrentRotationAngle_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ARealisticSunActor, nullptr, "GetCurrentRotationAngle", Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::PropPointers), sizeof(Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::RealisticSunActor_eventGetCurrentRotationAngle_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::Function_MetaDataParams), Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::RealisticSunActor_eventGetCurrentRotationAngle_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ARealisticSunActor::execGetCurrentRotationAngle)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=P_THIS->GetCurrentRotationAngle();
	P_NATIVE_END;
}
// ********** End Class ARealisticSunActor Function GetCurrentRotationAngle ************************

// ********** Begin Class ARealisticSunActor Function GetSimulationTime ****************************
struct Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics
{
	struct RealisticSunActor_eventGetSimulationTime_Parms
	{
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun State" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Get simulation time in hours\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Get simulation time in hours" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventGetSimulationTime_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ARealisticSunActor, nullptr, "GetSimulationTime", Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::PropPointers), sizeof(Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::RealisticSunActor_eventGetSimulationTime_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::Function_MetaDataParams), Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::RealisticSunActor_eventGetSimulationTime_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ARealisticSunActor::execGetSimulationTime)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=P_THIS->GetSimulationTime();
	P_NATIVE_END;
}
// ********** End Class ARealisticSunActor Function GetSimulationTime ******************************

// ********** Begin Class ARealisticSunActor Function GetSurfaceMID ********************************
struct Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics
{
	struct RealisticSunActor_eventGetSurfaceMID_Parms
	{
		UMaterialInstanceDynamic* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Get the surface dynamic material instance\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Get the surface dynamic material instance" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventGetSurfaceMID_Parms, ReturnValue), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ARealisticSunActor, nullptr, "GetSurfaceMID", Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::PropPointers), sizeof(Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::RealisticSunActor_eventGetSurfaceMID_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::Function_MetaDataParams), Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::RealisticSunActor_eventGetSurfaceMID_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ARealisticSunActor::execGetSurfaceMID)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInstanceDynamic**)Z_Param__Result=P_THIS->GetSurfaceMID();
	P_NATIVE_END;
}
// ********** End Class ARealisticSunActor Function GetSurfaceMID **********************************

// ********** Begin Class ARealisticSunActor Function SpawnProminence ******************************
struct Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics
{
	struct RealisticSunActor_eventSpawnProminence_Parms
	{
		FRealisticProminenceData Prominence;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Events" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Spawn a new prominence\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Spawn a new prominence" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Prominence_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_Prominence;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::NewProp_Prominence = { "Prominence", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventSpawnProminence_Parms, Prominence), Z_Construct_UScriptStruct_FRealisticProminenceData, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Prominence_MetaData), NewProp_Prominence_MetaData) }; // 4223718033
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::NewProp_Prominence,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ARealisticSunActor, nullptr, "SpawnProminence", Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::PropPointers), sizeof(Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::RealisticSunActor_eventSpawnProminence_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04420401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::Function_MetaDataParams), Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::RealisticSunActor_eventSpawnProminence_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ARealisticSunActor_SpawnProminence()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ARealisticSunActor_SpawnProminence_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ARealisticSunActor::execSpawnProminence)
{
	P_GET_STRUCT_REF(FRealisticProminenceData,Z_Param_Out_Prominence);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SpawnProminence(Z_Param_Out_Prominence);
	P_NATIVE_END;
}
// ********** End Class ARealisticSunActor Function SpawnProminence ********************************

// ********** Begin Class ARealisticSunActor Function TemperatureToColor ***************************
struct Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics
{
	struct RealisticSunActor_eventTemperatureToColor_Parms
	{
		float Temperature;
		FLinearColor ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Convert temperature to RGB color\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Convert temperature to RGB color" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Temperature;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::NewProp_Temperature = { "Temperature", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventTemperatureToColor_Parms, Temperature), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventTemperatureToColor_Parms, ReturnValue), Z_Construct_UScriptStruct_FLinearColor, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::NewProp_Temperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ARealisticSunActor, nullptr, "TemperatureToColor", Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::PropPointers), sizeof(Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::RealisticSunActor_eventTemperatureToColor_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14822401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::Function_MetaDataParams), Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::RealisticSunActor_eventTemperatureToColor_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ARealisticSunActor::execTemperatureToColor)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Temperature);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FLinearColor*)Z_Param__Result=ARealisticSunActor::TemperatureToColor(Z_Param_Temperature);
	P_NATIVE_END;
}
// ********** End Class ARealisticSunActor Function TemperatureToColor *****************************

// ********** Begin Class ARealisticSunActor Function TriggerSolarFlare ****************************
struct Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics
{
	struct RealisticSunActor_eventTriggerSolarFlare_Parms
	{
		FRealisticSolarFlareData Flare;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Events" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Trigger a solar flare\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Trigger a solar flare" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Flare_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_Flare;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::NewProp_Flare = { "Flare", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RealisticSunActor_eventTriggerSolarFlare_Parms, Flare), Z_Construct_UScriptStruct_FRealisticSolarFlareData, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Flare_MetaData), NewProp_Flare_MetaData) }; // 2243150412
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::NewProp_Flare,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ARealisticSunActor, nullptr, "TriggerSolarFlare", Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::PropPointers), sizeof(Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::RealisticSunActor_eventTriggerSolarFlare_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04420401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::Function_MetaDataParams), Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::RealisticSunActor_eventTriggerSolarFlare_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ARealisticSunActor::execTriggerSolarFlare)
{
	P_GET_STRUCT_REF(FRealisticSolarFlareData,Z_Param_Out_Flare);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->TriggerSolarFlare(Z_Param_Out_Flare);
	P_NATIVE_END;
}
// ********** End Class ARealisticSunActor Function TriggerSolarFlare ******************************

// ********** Begin Class ARealisticSunActor *******************************************************
void ARealisticSunActor::StaticRegisterNativesARealisticSunActor()
{
	UClass* Class = ARealisticSunActor::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "BlackbodyRadiance", &ARealisticSunActor::execBlackbodyRadiance },
		{ "GenerateProceduralSunspots", &ARealisticSunActor::execGenerateProceduralSunspots },
		{ "GetCoronaMID", &ARealisticSunActor::execGetCoronaMID },
		{ "GetCurrentRotationAngle", &ARealisticSunActor::execGetCurrentRotationAngle },
		{ "GetSimulationTime", &ARealisticSunActor::execGetSimulationTime },
		{ "GetSurfaceMID", &ARealisticSunActor::execGetSurfaceMID },
		{ "SpawnProminence", &ARealisticSunActor::execSpawnProminence },
		{ "TemperatureToColor", &ARealisticSunActor::execTemperatureToColor },
		{ "TriggerSolarFlare", &ARealisticSunActor::execTriggerSolarFlare },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_ARealisticSunActor;
UClass* ARealisticSunActor::GetPrivateStaticClass()
{
	using TClass = ARealisticSunActor;
	if (!Z_Registration_Info_UClass_ARealisticSunActor.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("RealisticSunActor"),
			Z_Registration_Info_UClass_ARealisticSunActor.InnerSingleton,
			StaticRegisterNativesARealisticSunActor,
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
	return Z_Registration_Info_UClass_ARealisticSunActor.InnerSingleton;
}
UClass* Z_Construct_UClass_ARealisticSunActor_NoRegister()
{
	return ARealisticSunActor::GetPrivateStaticClass();
}
struct Z_Construct_UClass_ARealisticSunActor_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "BlueprintType", "true" },
		{ "ClassGroupNames", "Sun" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Main actor class for realistic sun rendering\n * Implements physically-based solar phenomena with full C++ implementation\n */" },
#endif
		{ "IncludePath", "RealisticSunActor.h" },
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
		{ "ObjectInitializerConstructorDeclared", "" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Main actor class for realistic sun rendering\nImplements physically-based solar phenomena with full C++ implementation" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SunRadius_MetaData[] = {
		{ "Category", "Sun Physics" },
		{ "ClampMin", "100.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Radius of the sun in world units\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Radius of the sun in world units" },
#endif
		{ "UIMin", "100.0" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SurfaceTemperature_MetaData[] = {
		{ "Category", "Sun Physics" },
		{ "ClampMax", "8000.0" },
		{ "ClampMin", "4000.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Surface temperature in Kelvin (affects color temperature)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Surface temperature in Kelvin (affects color temperature)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CoronaTemperature_MetaData[] = {
		{ "Category", "Sun Physics" },
		{ "ClampMax", "3000000.0" },
		{ "ClampMin", "1000000.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Corona temperature in Kelvin\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Corona temperature in Kelvin" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ActivityLevel_MetaData[] = {
		{ "Category", "Sun Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Solar activity level affecting all phenomena\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Solar activity level affecting all phenomena" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RotationPeriod_MetaData[] = {
		{ "Category", "Sun Physics" },
		{ "ClampMin", "1.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Rotation period in simulation hours (Earth hours, real Sun: ~609 hours at equator)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Rotation period in simulation hours (Earth hours, real Sun: ~609 hours at equator)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableGranulation_MetaData[] = {
		{ "Category", "Surface Features" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Enable granulation simulation\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enable granulation simulation" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_GranulationScale_MetaData[] = {
		{ "Category", "Surface Features" },
		{ "ClampMax", "2.0" },
		{ "ClampMin", "0.5" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Granulation cell size scale (0.5 - 2.0)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Granulation cell size scale (0.5 - 2.0)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_GranulationContrast_MetaData[] = {
		{ "Category", "Surface Features" },
		{ "ClampMax", "1.0" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Granulation contrast (affects visibility of convection cells)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Granulation contrast (affects visibility of convection cells)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableSunspots_MetaData[] = {
		{ "Category", "Surface Features" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Enable sunspots\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enable sunspots" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Sunspots_MetaData[] = {
		{ "Category", "Surface Features" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Array of sunspots\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Array of sunspots" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bAutoGenerateSunspots_MetaData[] = {
		{ "Category", "Surface Features" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Auto-generate sunspots based on activity level\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Auto-generate sunspots based on activity level" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableFaculae_MetaData[] = {
		{ "Category", "Surface Features" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Enable faculae (bright regions around sunspots)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enable faculae (bright regions around sunspots)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CoronaIntensity_MetaData[] = {
		{ "Category", "Corona" },
		{ "ClampMax", "1.0" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Corona visibility (0 - 1)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Corona visibility (0 - 1)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CoronaExtent_MetaData[] = {
		{ "Category", "Corona" },
		{ "ClampMax", "5.0" },
		{ "ClampMin", "1.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Corona extent in solar radii\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Corona extent in solar radii" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableChromosphere_MetaData[] = {
		{ "Category", "Chromosphere" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Enable chromosphere layer\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enable chromosphere layer" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ChromosphereIntensity_MetaData[] = {
		{ "Category", "Chromosphere" },
		{ "ClampMax", "1.0" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Chromosphere intensity\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Chromosphere intensity" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableProminences_MetaData[] = {
		{ "Category", "Prominences" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Enable prominences\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enable prominences" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Prominences_MetaData[] = {
		{ "Category", "Prominences" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Array of active prominences\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Array of active prominences" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxProminenceHeight_MetaData[] = {
		{ "Category", "Prominences" },
		{ "ClampMax", "2.0" },
		{ "ClampMin", "0.1" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Maximum prominence height in solar radii\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Maximum prominence height in solar radii" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProminenceSpawnRate_MetaData[] = {
		{ "Category", "Prominences" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Prominence spawn rate (per simulation hour)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Prominence spawn rate (per simulation hour)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableSolarFlares_MetaData[] = {
		{ "Category", "Flares" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Enable solar flares\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enable solar flares" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ActiveFlare_MetaData[] = {
		{ "Category", "Flares" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Current active flare\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Current active flare" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BaseFlareProbability_MetaData[] = {
		{ "Category", "Flares" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Flare probability per hour based on activity level\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Flare probability per hour based on activity level" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableGodRays_MetaData[] = {
		{ "Category", "Optical Effects" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Enable god rays / volumetric light\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enable god rays / volumetric light" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_GodRayIntensity_MetaData[] = {
		{ "Category", "Optical Effects" },
		{ "ClampMax", "2.0" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// God ray intensity\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "God ray intensity" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableLensFlare_MetaData[] = {
		{ "Category", "Optical Effects" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Enable lens flare\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enable lens flare" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LensFlareIntensity_MetaData[] = {
		{ "Category", "Optical Effects" },
		{ "ClampMax", "1.0" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Lens flare intensity\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Lens flare intensity" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BloomIntensity_MetaData[] = {
		{ "Category", "Optical Effects" },
		{ "ClampMax", "5.0" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Bloom intensity\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Bloom intensity" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SimulationSpeed_MetaData[] = {
		{ "Category", "Animation" },
		{ "ClampMin", "0.0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Global simulation speed multiplier\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Global simulation speed multiplier" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bEnableDifferentialRotation_MetaData[] = {
		{ "Category", "Animation" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Enable differential rotation (equator rotates faster than poles)\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Enable differential rotation (equator rotates faster than poles)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SurfaceMaterial_MetaData[] = {
		{ "Category", "Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Surface material\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Surface material" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CoronaMaterial_MetaData[] = {
		{ "Category", "Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Corona material\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Corona material" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ChromosphereMaterial_MetaData[] = {
		{ "Category", "Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Chromosphere material\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Chromosphere material" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProminenceMaterial_MetaData[] = {
		{ "Category", "Materials" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Prominence material\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Prominence material" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnSolarFlareEvent_MetaData[] = {
		{ "Category", "Events" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Broadcast when a solar flare occurs\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Broadcast when a solar flare occurs" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnProminenceEvent_MetaData[] = {
		{ "Category", "Events" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Broadcast when a prominence spawns\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Broadcast when a prominence spawns" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SurfaceMesh_MetaData[] = {
		{ "Category", "Components" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Main surface mesh component\n" },
#endif
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Main surface mesh component" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CoronaMesh_MetaData[] = {
		{ "Category", "Components" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Corona mesh component\n" },
#endif
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Corona mesh component" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ChromosphereMesh_MetaData[] = {
		{ "Category", "Components" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Chromosphere mesh component\n" },
#endif
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Chromosphere mesh component" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProminenceMesh_MetaData[] = {
		{ "Category", "Components" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Prominence procedural mesh\n" },
#endif
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Prominence procedural mesh" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SunBillboard_MetaData[] = {
		{ "Category", "Components" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Billboard for sun representation at distance\n" },
#endif
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Billboard for sun representation at distance" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SurfaceMID_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Dynamic material instances\n" },
#endif
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Dynamic material instances" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CoronaMID_MetaData[] = {
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ChromosphereMID_MetaData[] = {
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ProminenceMID_MetaData[] = {
		{ "ModuleRelativePath", "Public/RealisticSunActor.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SunRadius;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SurfaceTemperature;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CoronaTemperature;
	static const UECodeGen_Private::FBytePropertyParams NewProp_ActivityLevel_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_ActivityLevel;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RotationPeriod;
	static void NewProp_bEnableGranulation_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableGranulation;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_GranulationScale;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_GranulationContrast;
	static void NewProp_bEnableSunspots_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableSunspots;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Sunspots_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Sunspots;
	static void NewProp_bAutoGenerateSunspots_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bAutoGenerateSunspots;
	static void NewProp_bEnableFaculae_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableFaculae;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CoronaIntensity;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CoronaExtent;
	static void NewProp_bEnableChromosphere_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableChromosphere;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ChromosphereIntensity;
	static void NewProp_bEnableProminences_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableProminences;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Prominences_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Prominences;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxProminenceHeight;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ProminenceSpawnRate;
	static void NewProp_bEnableSolarFlares_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableSolarFlares;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ActiveFlare;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BaseFlareProbability;
	static void NewProp_bEnableGodRays_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableGodRays;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_GodRayIntensity;
	static void NewProp_bEnableLensFlare_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableLensFlare;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LensFlareIntensity;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BloomIntensity;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SimulationSpeed;
	static void NewProp_bEnableDifferentialRotation_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bEnableDifferentialRotation;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_SurfaceMaterial;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_CoronaMaterial;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ChromosphereMaterial;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ProminenceMaterial;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnSolarFlareEvent;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnProminenceEvent;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_SurfaceMesh;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_CoronaMesh;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ChromosphereMesh;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ProminenceMesh;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_SunBillboard;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_SurfaceMID;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_CoronaMID;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ChromosphereMID;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ProminenceMID;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_ARealisticSunActor_BlackbodyRadiance, "BlackbodyRadiance" }, // 3328921911
		{ &Z_Construct_UFunction_ARealisticSunActor_GenerateProceduralSunspots, "GenerateProceduralSunspots" }, // 990694252
		{ &Z_Construct_UFunction_ARealisticSunActor_GetCoronaMID, "GetCoronaMID" }, // 3519866273
		{ &Z_Construct_UFunction_ARealisticSunActor_GetCurrentRotationAngle, "GetCurrentRotationAngle" }, // 849998044
		{ &Z_Construct_UFunction_ARealisticSunActor_GetSimulationTime, "GetSimulationTime" }, // 3385312618
		{ &Z_Construct_UFunction_ARealisticSunActor_GetSurfaceMID, "GetSurfaceMID" }, // 153801275
		{ &Z_Construct_UFunction_ARealisticSunActor_SpawnProminence, "SpawnProminence" }, // 1164221906
		{ &Z_Construct_UFunction_ARealisticSunActor_TemperatureToColor, "TemperatureToColor" }, // 2878848924
		{ &Z_Construct_UFunction_ARealisticSunActor_TriggerSolarFlare, "TriggerSolarFlare" }, // 3201000304
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ARealisticSunActor>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SunRadius = { "SunRadius", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, SunRadius), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SunRadius_MetaData), NewProp_SunRadius_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SurfaceTemperature = { "SurfaceTemperature", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, SurfaceTemperature), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SurfaceTemperature_MetaData), NewProp_SurfaceTemperature_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaTemperature = { "CoronaTemperature", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, CoronaTemperature), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CoronaTemperature_MetaData), NewProp_CoronaTemperature_MetaData) };
const UECodeGen_Private::FBytePropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ActivityLevel_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ActivityLevel = { "ActivityLevel", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, ActivityLevel), Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ActivityLevel_MetaData), NewProp_ActivityLevel_MetaData) }; // 3535920420
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_RotationPeriod = { "RotationPeriod", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, RotationPeriod), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RotationPeriod_MetaData), NewProp_RotationPeriod_MetaData) };
void Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableGranulation_SetBit(void* Obj)
{
	((ARealisticSunActor*)Obj)->bEnableGranulation = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableGranulation = { "bEnableGranulation", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ARealisticSunActor), &Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableGranulation_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableGranulation_MetaData), NewProp_bEnableGranulation_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_GranulationScale = { "GranulationScale", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, GranulationScale), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_GranulationScale_MetaData), NewProp_GranulationScale_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_GranulationContrast = { "GranulationContrast", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, GranulationContrast), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_GranulationContrast_MetaData), NewProp_GranulationContrast_MetaData) };
void Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableSunspots_SetBit(void* Obj)
{
	((ARealisticSunActor*)Obj)->bEnableSunspots = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableSunspots = { "bEnableSunspots", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ARealisticSunActor), &Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableSunspots_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableSunspots_MetaData), NewProp_bEnableSunspots_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_Sunspots_Inner = { "Sunspots", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FRealisticSunspotData, METADATA_PARAMS(0, nullptr) }; // 114593765
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_Sunspots = { "Sunspots", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, Sunspots), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Sunspots_MetaData), NewProp_Sunspots_MetaData) }; // 114593765
void Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bAutoGenerateSunspots_SetBit(void* Obj)
{
	((ARealisticSunActor*)Obj)->bAutoGenerateSunspots = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bAutoGenerateSunspots = { "bAutoGenerateSunspots", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ARealisticSunActor), &Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bAutoGenerateSunspots_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bAutoGenerateSunspots_MetaData), NewProp_bAutoGenerateSunspots_MetaData) };
void Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableFaculae_SetBit(void* Obj)
{
	((ARealisticSunActor*)Obj)->bEnableFaculae = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableFaculae = { "bEnableFaculae", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ARealisticSunActor), &Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableFaculae_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableFaculae_MetaData), NewProp_bEnableFaculae_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaIntensity = { "CoronaIntensity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, CoronaIntensity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CoronaIntensity_MetaData), NewProp_CoronaIntensity_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaExtent = { "CoronaExtent", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, CoronaExtent), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CoronaExtent_MetaData), NewProp_CoronaExtent_MetaData) };
void Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableChromosphere_SetBit(void* Obj)
{
	((ARealisticSunActor*)Obj)->bEnableChromosphere = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableChromosphere = { "bEnableChromosphere", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ARealisticSunActor), &Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableChromosphere_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableChromosphere_MetaData), NewProp_bEnableChromosphere_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ChromosphereIntensity = { "ChromosphereIntensity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, ChromosphereIntensity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ChromosphereIntensity_MetaData), NewProp_ChromosphereIntensity_MetaData) };
void Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableProminences_SetBit(void* Obj)
{
	((ARealisticSunActor*)Obj)->bEnableProminences = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableProminences = { "bEnableProminences", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ARealisticSunActor), &Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableProminences_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableProminences_MetaData), NewProp_bEnableProminences_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_Prominences_Inner = { "Prominences", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FRealisticProminenceData, METADATA_PARAMS(0, nullptr) }; // 4223718033
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_Prominences = { "Prominences", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, Prominences), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Prominences_MetaData), NewProp_Prominences_MetaData) }; // 4223718033
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_MaxProminenceHeight = { "MaxProminenceHeight", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, MaxProminenceHeight), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxProminenceHeight_MetaData), NewProp_MaxProminenceHeight_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ProminenceSpawnRate = { "ProminenceSpawnRate", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, ProminenceSpawnRate), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProminenceSpawnRate_MetaData), NewProp_ProminenceSpawnRate_MetaData) };
void Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableSolarFlares_SetBit(void* Obj)
{
	((ARealisticSunActor*)Obj)->bEnableSolarFlares = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableSolarFlares = { "bEnableSolarFlares", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ARealisticSunActor), &Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableSolarFlares_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableSolarFlares_MetaData), NewProp_bEnableSolarFlares_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ActiveFlare = { "ActiveFlare", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, ActiveFlare), Z_Construct_UScriptStruct_FRealisticSolarFlareData, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ActiveFlare_MetaData), NewProp_ActiveFlare_MetaData) }; // 2243150412
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_BaseFlareProbability = { "BaseFlareProbability", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, BaseFlareProbability), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BaseFlareProbability_MetaData), NewProp_BaseFlareProbability_MetaData) };
void Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableGodRays_SetBit(void* Obj)
{
	((ARealisticSunActor*)Obj)->bEnableGodRays = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableGodRays = { "bEnableGodRays", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ARealisticSunActor), &Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableGodRays_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableGodRays_MetaData), NewProp_bEnableGodRays_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_GodRayIntensity = { "GodRayIntensity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, GodRayIntensity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_GodRayIntensity_MetaData), NewProp_GodRayIntensity_MetaData) };
void Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableLensFlare_SetBit(void* Obj)
{
	((ARealisticSunActor*)Obj)->bEnableLensFlare = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableLensFlare = { "bEnableLensFlare", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ARealisticSunActor), &Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableLensFlare_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableLensFlare_MetaData), NewProp_bEnableLensFlare_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_LensFlareIntensity = { "LensFlareIntensity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, LensFlareIntensity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LensFlareIntensity_MetaData), NewProp_LensFlareIntensity_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_BloomIntensity = { "BloomIntensity", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, BloomIntensity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BloomIntensity_MetaData), NewProp_BloomIntensity_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SimulationSpeed = { "SimulationSpeed", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, SimulationSpeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SimulationSpeed_MetaData), NewProp_SimulationSpeed_MetaData) };
void Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableDifferentialRotation_SetBit(void* Obj)
{
	((ARealisticSunActor*)Obj)->bEnableDifferentialRotation = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableDifferentialRotation = { "bEnableDifferentialRotation", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ARealisticSunActor), &Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableDifferentialRotation_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bEnableDifferentialRotation_MetaData), NewProp_bEnableDifferentialRotation_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SurfaceMaterial = { "SurfaceMaterial", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, SurfaceMaterial), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SurfaceMaterial_MetaData), NewProp_SurfaceMaterial_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaMaterial = { "CoronaMaterial", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, CoronaMaterial), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CoronaMaterial_MetaData), NewProp_CoronaMaterial_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ChromosphereMaterial = { "ChromosphereMaterial", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, ChromosphereMaterial), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ChromosphereMaterial_MetaData), NewProp_ChromosphereMaterial_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ProminenceMaterial = { "ProminenceMaterial", nullptr, (EPropertyFlags)0x0010000000000005, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, ProminenceMaterial), Z_Construct_UClass_UMaterialInterface_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProminenceMaterial_MetaData), NewProp_ProminenceMaterial_MetaData) };
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_OnSolarFlareEvent = { "OnSolarFlareEvent", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, OnSolarFlareEvent), Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnSolarFlareEvent_MetaData), NewProp_OnSolarFlareEvent_MetaData) }; // 3108348843
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_OnProminenceEvent = { "OnProminenceEvent", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, OnProminenceEvent), Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnProminenceEvent_MetaData), NewProp_OnProminenceEvent_MetaData) }; // 4170810287
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SurfaceMesh = { "SurfaceMesh", nullptr, (EPropertyFlags)0x00200800000a001d, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, SurfaceMesh), Z_Construct_UClass_UStaticMeshComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SurfaceMesh_MetaData), NewProp_SurfaceMesh_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaMesh = { "CoronaMesh", nullptr, (EPropertyFlags)0x00200800000a001d, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, CoronaMesh), Z_Construct_UClass_UStaticMeshComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CoronaMesh_MetaData), NewProp_CoronaMesh_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ChromosphereMesh = { "ChromosphereMesh", nullptr, (EPropertyFlags)0x00200800000a001d, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, ChromosphereMesh), Z_Construct_UClass_UStaticMeshComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ChromosphereMesh_MetaData), NewProp_ChromosphereMesh_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ProminenceMesh = { "ProminenceMesh", nullptr, (EPropertyFlags)0x00200800000a001d, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, ProminenceMesh), Z_Construct_UClass_UProceduralMeshComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProminenceMesh_MetaData), NewProp_ProminenceMesh_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SunBillboard = { "SunBillboard", nullptr, (EPropertyFlags)0x00200800000a001d, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, SunBillboard), Z_Construct_UClass_UBillboardComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SunBillboard_MetaData), NewProp_SunBillboard_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SurfaceMID = { "SurfaceMID", nullptr, (EPropertyFlags)0x0020080000000000, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, SurfaceMID), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SurfaceMID_MetaData), NewProp_SurfaceMID_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaMID = { "CoronaMID", nullptr, (EPropertyFlags)0x0020080000000000, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, CoronaMID), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CoronaMID_MetaData), NewProp_CoronaMID_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ChromosphereMID = { "ChromosphereMID", nullptr, (EPropertyFlags)0x0020080000000000, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, ChromosphereMID), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ChromosphereMID_MetaData), NewProp_ChromosphereMID_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ProminenceMID = { "ProminenceMID", nullptr, (EPropertyFlags)0x0020080000000000, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ARealisticSunActor, ProminenceMID), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ProminenceMID_MetaData), NewProp_ProminenceMID_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_ARealisticSunActor_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SunRadius,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SurfaceTemperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaTemperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ActivityLevel_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ActivityLevel,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_RotationPeriod,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableGranulation,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_GranulationScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_GranulationContrast,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableSunspots,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_Sunspots_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_Sunspots,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bAutoGenerateSunspots,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableFaculae,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaExtent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableChromosphere,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ChromosphereIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableProminences,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_Prominences_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_Prominences,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_MaxProminenceHeight,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ProminenceSpawnRate,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableSolarFlares,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ActiveFlare,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_BaseFlareProbability,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableGodRays,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_GodRayIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableLensFlare,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_LensFlareIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_BloomIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SimulationSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_bEnableDifferentialRotation,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SurfaceMaterial,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaMaterial,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ChromosphereMaterial,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ProminenceMaterial,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_OnSolarFlareEvent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_OnProminenceEvent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SurfaceMesh,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaMesh,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ChromosphereMesh,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ProminenceMesh,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SunBillboard,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_SurfaceMID,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_CoronaMID,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ChromosphereMID,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ARealisticSunActor_Statics::NewProp_ProminenceMID,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ARealisticSunActor_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_ARealisticSunActor_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_AActor,
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ARealisticSunActor_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_ARealisticSunActor_Statics::ClassParams = {
	&ARealisticSunActor::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_ARealisticSunActor_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_ARealisticSunActor_Statics::PropPointers),
	0,
	0x009001A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_ARealisticSunActor_Statics::Class_MetaDataParams), Z_Construct_UClass_ARealisticSunActor_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_ARealisticSunActor()
{
	if (!Z_Registration_Info_UClass_ARealisticSunActor.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ARealisticSunActor.OuterSingleton, Z_Construct_UClass_ARealisticSunActor_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_ARealisticSunActor.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR(ARealisticSunActor);
ARealisticSunActor::~ARealisticSunActor() {}
// ********** End Class ARealisticSunActor *********************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h__Script_RealisticSun_Statics
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ ERealisticSunActivityLevel_StaticEnum, TEXT("ERealisticSunActivityLevel"), &Z_Registration_Info_UEnum_ERealisticSunActivityLevel, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 3535920420U) },
	};
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ FRealisticSunspotData::StaticStruct, Z_Construct_UScriptStruct_FRealisticSunspotData_Statics::NewStructOps, TEXT("RealisticSunspotData"), &Z_Registration_Info_UScriptStruct_FRealisticSunspotData, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FRealisticSunspotData), 114593765U) },
		{ FRealisticProminenceData::StaticStruct, Z_Construct_UScriptStruct_FRealisticProminenceData_Statics::NewStructOps, TEXT("RealisticProminenceData"), &Z_Registration_Info_UScriptStruct_FRealisticProminenceData, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FRealisticProminenceData), 4223718033U) },
		{ FRealisticSolarFlareData::StaticStruct, Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics::NewStructOps, TEXT("RealisticSolarFlareData"), &Z_Registration_Info_UScriptStruct_FRealisticSolarFlareData, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FRealisticSolarFlareData), 2243150412U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ARealisticSunActor, ARealisticSunActor::StaticClass, TEXT("ARealisticSunActor"), &Z_Registration_Info_UClass_ARealisticSunActor, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ARealisticSunActor), 1886994286U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h__Script_RealisticSun_714163004(TEXT("/Script/RealisticSun"),
	Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h__Script_RealisticSun_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h__Script_RealisticSun_Statics::ClassInfo),
	Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h__Script_RealisticSun_Statics::ScriptStructInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h__Script_RealisticSun_Statics::ScriptStructInfo),
	Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h__Script_RealisticSun_Statics::EnumInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h__Script_RealisticSun_Statics::EnumInfo));
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
