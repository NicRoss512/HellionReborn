// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SunPhysicsLibrary.h"
#include "RealisticSunActor.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

void EmptyLinkFunctionForGeneratedCodeSunPhysicsLibrary() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UClass* Z_Construct_UClass_UObject();
COREUOBJECT_API UClass* Z_Construct_UClass_UObject_NoRegister();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FLinearColor();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector();
ENGINE_API UClass* Z_Construct_UClass_UBlueprintFunctionLibrary();
ENGINE_API UClass* Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_UTexture2D_NoRegister();
REALISTICSUN_API UClass* Z_Construct_UClass_USunMaterialFactory();
REALISTICSUN_API UClass* Z_Construct_UClass_USunMaterialFactory_NoRegister();
REALISTICSUN_API UClass* Z_Construct_UClass_USunPhysicsLibrary();
REALISTICSUN_API UClass* Z_Construct_UClass_USunPhysicsLibrary_NoRegister();
REALISTICSUN_API UEnum* Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FRealisticProminenceData();
REALISTICSUN_API UScriptStruct* Z_Construct_UScriptStruct_FRealisticSunspotData();
UPackage* Z_Construct_UPackage__Script_RealisticSun();
// ********** End Cross Module References **********************************************************

// ********** Begin Class USunPhysicsLibrary Function AngularDistance ******************************
struct Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics
{
	struct SunPhysicsLibrary_eventAngularDistance_Parms
	{
		float Lat1;
		float Lon1;
		float Lat2;
		float Lon2;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Geometry" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate angular distance between two points on sphere */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate angular distance between two points on sphere" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Lat1;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Lon1;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Lat2;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Lon2;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::NewProp_Lat1 = { "Lat1", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventAngularDistance_Parms, Lat1), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::NewProp_Lon1 = { "Lon1", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventAngularDistance_Parms, Lon1), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::NewProp_Lat2 = { "Lat2", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventAngularDistance_Parms, Lat2), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::NewProp_Lon2 = { "Lon2", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventAngularDistance_Parms, Lon2), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventAngularDistance_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::NewProp_Lat1,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::NewProp_Lon1,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::NewProp_Lat2,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::NewProp_Lon2,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "AngularDistance", Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::SunPhysicsLibrary_eventAngularDistance_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::SunPhysicsLibrary_eventAngularDistance_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execAngularDistance)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Lat1);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Lon1);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Lat2);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Lon2);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::AngularDistance(Z_Param_Lat1,Z_Param_Lon1,Z_Param_Lat2,Z_Param_Lon2);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function AngularDistance ********************************

// ********** Begin Class USunPhysicsLibrary Function CartesianToSpherical *************************
struct Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics
{
	struct SunPhysicsLibrary_eventCartesianToSpherical_Parms
	{
		FVector Position;
		float OutLatitude;
		float OutLongitude;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Geometry" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Convert Cartesian position to spherical coordinates */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Convert Cartesian position to spherical coordinates" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_Position;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_OutLatitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_OutLongitude;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::NewProp_Position = { "Position", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventCartesianToSpherical_Parms, Position), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::NewProp_OutLatitude = { "OutLatitude", nullptr, (EPropertyFlags)0x0010000000000180, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventCartesianToSpherical_Parms, OutLatitude), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::NewProp_OutLongitude = { "OutLongitude", nullptr, (EPropertyFlags)0x0010000000000180, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventCartesianToSpherical_Parms, OutLongitude), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::NewProp_Position,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::NewProp_OutLatitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::NewProp_OutLongitude,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "CartesianToSpherical", Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::SunPhysicsLibrary_eventCartesianToSpherical_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14C22401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::SunPhysicsLibrary_eventCartesianToSpherical_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execCartesianToSpherical)
{
	P_GET_STRUCT(FVector,Z_Param_Position);
	P_GET_PROPERTY_REF(FFloatProperty,Z_Param_Out_OutLatitude);
	P_GET_PROPERTY_REF(FFloatProperty,Z_Param_Out_OutLongitude);
	P_FINISH;
	P_NATIVE_BEGIN;
	USunPhysicsLibrary::CartesianToSpherical(Z_Param_Position,Z_Param_Out_OutLatitude,Z_Param_Out_OutLongitude);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function CartesianToSpherical ***************************

// ********** Begin Class USunPhysicsLibrary Function DifferentialRotationRate *********************
struct Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics
{
	struct SunPhysicsLibrary_eventDifferentialRotationRate_Parms
	{
		float Latitude;
		float RotationPeriodEquator;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Geometry" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate differential rotation rate at given latitude */" },
#endif
		{ "CPP_Default_RotationPeriodEquator", "609.119995" },
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate differential rotation rate at given latitude" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Latitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RotationPeriodEquator;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::NewProp_Latitude = { "Latitude", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventDifferentialRotationRate_Parms, Latitude), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::NewProp_RotationPeriodEquator = { "RotationPeriodEquator", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventDifferentialRotationRate_Parms, RotationPeriodEquator), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventDifferentialRotationRate_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::NewProp_Latitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::NewProp_RotationPeriodEquator,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "DifferentialRotationRate", Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::SunPhysicsLibrary_eventDifferentialRotationRate_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::SunPhysicsLibrary_eventDifferentialRotationRate_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execDifferentialRotationRate)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Latitude);
	P_GET_PROPERTY(FFloatProperty,Z_Param_RotationPeriodEquator);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::DifferentialRotationRate(Z_Param_Latitude,Z_Param_RotationPeriodEquator);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function DifferentialRotationRate ***********************

// ********** Begin Class USunPhysicsLibrary Function ExpectedSunspotCount *************************
struct Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics
{
	struct SunPhysicsLibrary_eventExpectedSunspotCount_Parms
	{
		ERealisticSunActivityLevel ActivityLevel;
		int32 ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Activity" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate expected sunspot count for given activity level */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate expected sunspot count for given activity level" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FBytePropertyParams NewProp_ActivityLevel_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_ActivityLevel;
	static const UECodeGen_Private::FIntPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FBytePropertyParams Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::NewProp_ActivityLevel_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::NewProp_ActivityLevel = { "ActivityLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventExpectedSunspotCount_Parms, ActivityLevel), Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel, METADATA_PARAMS(0, nullptr) }; // 3535920420
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventExpectedSunspotCount_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::NewProp_ActivityLevel_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::NewProp_ActivityLevel,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "ExpectedSunspotCount", Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::SunPhysicsLibrary_eventExpectedSunspotCount_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::SunPhysicsLibrary_eventExpectedSunspotCount_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execExpectedSunspotCount)
{
	P_GET_ENUM(ERealisticSunActivityLevel,Z_Param_ActivityLevel);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(int32*)Z_Param__Result=USunPhysicsLibrary::ExpectedSunspotCount(ERealisticSunActivityLevel(Z_Param_ActivityLevel));
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function ExpectedSunspotCount ***************************

// ********** Begin Class USunPhysicsLibrary Function FlareDuration ********************************
struct Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics
{
	struct SunPhysicsLibrary_eventFlareDuration_Parms
	{
		float IntensityClass;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Flare Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate flare duration from intensity */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate flare duration from intensity" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_IntensityClass;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::NewProp_IntensityClass = { "IntensityClass", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventFlareDuration_Parms, IntensityClass), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventFlareDuration_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::NewProp_IntensityClass,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "FlareDuration", Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::SunPhysicsLibrary_eventFlareDuration_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::SunPhysicsLibrary_eventFlareDuration_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execFlareDuration)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_IntensityClass);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::FlareDuration(Z_Param_IntensityClass);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function FlareDuration **********************************

// ********** Begin Class USunPhysicsLibrary Function FlareEnergyRelease ***************************
struct Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics
{
	struct SunPhysicsLibrary_eventFlareEnergyRelease_Parms
	{
		float IntensityClass;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Flare Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate flare energy release */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate flare energy release" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_IntensityClass;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::NewProp_IntensityClass = { "IntensityClass", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventFlareEnergyRelease_Parms, IntensityClass), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventFlareEnergyRelease_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::NewProp_IntensityClass,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "FlareEnergyRelease", Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::SunPhysicsLibrary_eventFlareEnergyRelease_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::SunPhysicsLibrary_eventFlareEnergyRelease_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execFlareEnergyRelease)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_IntensityClass);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::FlareEnergyRelease(Z_Param_IntensityClass);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function FlareEnergyRelease *****************************

// ********** Begin Class USunPhysicsLibrary Function FlareProbabilityMultiplier *******************
struct Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics
{
	struct SunPhysicsLibrary_eventFlareProbabilityMultiplier_Parms
	{
		ERealisticSunActivityLevel ActivityLevel;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Activity" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate flare probability multiplier for activity level */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate flare probability multiplier for activity level" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FBytePropertyParams NewProp_ActivityLevel_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_ActivityLevel;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FBytePropertyParams Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::NewProp_ActivityLevel_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::NewProp_ActivityLevel = { "ActivityLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventFlareProbabilityMultiplier_Parms, ActivityLevel), Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel, METADATA_PARAMS(0, nullptr) }; // 3535920420
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventFlareProbabilityMultiplier_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::NewProp_ActivityLevel_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::NewProp_ActivityLevel,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "FlareProbabilityMultiplier", Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::SunPhysicsLibrary_eventFlareProbabilityMultiplier_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::SunPhysicsLibrary_eventFlareProbabilityMultiplier_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execFlareProbabilityMultiplier)
{
	P_GET_ENUM(ERealisticSunActivityLevel,Z_Param_ActivityLevel);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::FlareProbabilityMultiplier(ERealisticSunActivityLevel(Z_Param_ActivityLevel));
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function FlareProbabilityMultiplier *********************

// ********** Begin Class USunPhysicsLibrary Function InterpolateActivityLevel *********************
struct Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics
{
	struct SunPhysicsLibrary_eventInterpolateActivityLevel_Parms
	{
		ERealisticSunActivityLevel Level;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Activity" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Interpolate between solar activity levels */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Interpolate between solar activity levels" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FBytePropertyParams NewProp_Level_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_Level;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FBytePropertyParams Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::NewProp_Level_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::NewProp_Level = { "Level", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventInterpolateActivityLevel_Parms, Level), Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel, METADATA_PARAMS(0, nullptr) }; // 3535920420
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventInterpolateActivityLevel_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::NewProp_Level_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::NewProp_Level,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "InterpolateActivityLevel", Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::SunPhysicsLibrary_eventInterpolateActivityLevel_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::SunPhysicsLibrary_eventInterpolateActivityLevel_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execInterpolateActivityLevel)
{
	P_GET_ENUM(ERealisticSunActivityLevel,Z_Param_Level);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::InterpolateActivityLevel(ERealisticSunActivityLevel(Z_Param_Level));
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function InterpolateActivityLevel ***********************

// ********** Begin Class USunPhysicsLibrary Function LimbDarkeningCoefficient *********************
struct Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics
{
	struct SunPhysicsLibrary_eventLimbDarkeningCoefficient_Parms
	{
		float WavelengthNm;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate limb darkening coefficient */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate limb darkening coefficient" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_WavelengthNm;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::NewProp_WavelengthNm = { "WavelengthNm", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventLimbDarkeningCoefficient_Parms, WavelengthNm), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventLimbDarkeningCoefficient_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::NewProp_WavelengthNm,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "LimbDarkeningCoefficient", Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::SunPhysicsLibrary_eventLimbDarkeningCoefficient_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::SunPhysicsLibrary_eventLimbDarkeningCoefficient_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execLimbDarkeningCoefficient)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_WavelengthNm);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::LimbDarkeningCoefficient(Z_Param_WavelengthNm);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function LimbDarkeningCoefficient ***********************

// ********** Begin Class USunPhysicsLibrary Function PlanckSpectralRadiance ***********************
struct Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics
{
	struct SunPhysicsLibrary_eventPlanckSpectralRadiance_Parms
	{
		float TemperatureKelvin;
		float WavelengthNm;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate Planck's law spectral radiance */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate Planck's law spectral radiance" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_TemperatureKelvin;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_WavelengthNm;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::NewProp_TemperatureKelvin = { "TemperatureKelvin", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventPlanckSpectralRadiance_Parms, TemperatureKelvin), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::NewProp_WavelengthNm = { "WavelengthNm", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventPlanckSpectralRadiance_Parms, WavelengthNm), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventPlanckSpectralRadiance_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::NewProp_TemperatureKelvin,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::NewProp_WavelengthNm,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "PlanckSpectralRadiance", Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::SunPhysicsLibrary_eventPlanckSpectralRadiance_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::SunPhysicsLibrary_eventPlanckSpectralRadiance_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execPlanckSpectralRadiance)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_TemperatureKelvin);
	P_GET_PROPERTY(FFloatProperty,Z_Param_WavelengthNm);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::PlanckSpectralRadiance(Z_Param_TemperatureKelvin,Z_Param_WavelengthNm);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function PlanckSpectralRadiance *************************

// ********** Begin Class USunPhysicsLibrary Function ProminenceOccurrenceRate *********************
struct Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics
{
	struct SunPhysicsLibrary_eventProminenceOccurrenceRate_Parms
	{
		ERealisticSunActivityLevel ActivityLevel;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Activity" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate prominence occurrence rate */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate prominence occurrence rate" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FBytePropertyParams NewProp_ActivityLevel_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_ActivityLevel;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FBytePropertyParams Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::NewProp_ActivityLevel_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::NewProp_ActivityLevel = { "ActivityLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventProminenceOccurrenceRate_Parms, ActivityLevel), Z_Construct_UEnum_RealisticSun_ERealisticSunActivityLevel, METADATA_PARAMS(0, nullptr) }; // 3535920420
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventProminenceOccurrenceRate_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::NewProp_ActivityLevel_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::NewProp_ActivityLevel,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "ProminenceOccurrenceRate", Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::SunPhysicsLibrary_eventProminenceOccurrenceRate_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::SunPhysicsLibrary_eventProminenceOccurrenceRate_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execProminenceOccurrenceRate)
{
	P_GET_ENUM(ERealisticSunActivityLevel,Z_Param_ActivityLevel);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::ProminenceOccurrenceRate(ERealisticSunActivityLevel(Z_Param_ActivityLevel));
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function ProminenceOccurrenceRate ***********************

// ********** Begin Class USunPhysicsLibrary Function ProminenceStability **************************
struct Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics
{
	struct SunPhysicsLibrary_eventProminenceStability_Parms
	{
		float HeightExtent;
		float MagneticFieldStrength;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Prominence Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate prominence stability */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate prominence stability" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_HeightExtent;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MagneticFieldStrength;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::NewProp_HeightExtent = { "HeightExtent", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventProminenceStability_Parms, HeightExtent), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::NewProp_MagneticFieldStrength = { "MagneticFieldStrength", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventProminenceStability_Parms, MagneticFieldStrength), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventProminenceStability_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::NewProp_HeightExtent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::NewProp_MagneticFieldStrength,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "ProminenceStability", Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::SunPhysicsLibrary_eventProminenceStability_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::SunPhysicsLibrary_eventProminenceStability_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execProminenceStability)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_HeightExtent);
	P_GET_PROPERTY(FFloatProperty,Z_Param_MagneticFieldStrength);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::ProminenceStability(Z_Param_HeightExtent,Z_Param_MagneticFieldStrength);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function ProminenceStability ****************************

// ********** Begin Class USunPhysicsLibrary Function ProminenceTemperature ************************
struct Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics
{
	struct SunPhysicsLibrary_eventProminenceTemperature_Parms
	{
		float HeightExtent;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Prominence Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate prominence plasma temperature from height */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate prominence plasma temperature from height" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_HeightExtent;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::NewProp_HeightExtent = { "HeightExtent", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventProminenceTemperature_Parms, HeightExtent), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventProminenceTemperature_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::NewProp_HeightExtent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "ProminenceTemperature", Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::SunPhysicsLibrary_eventProminenceTemperature_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::SunPhysicsLibrary_eventProminenceTemperature_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execProminenceTemperature)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_HeightExtent);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::ProminenceTemperature(Z_Param_HeightExtent);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function ProminenceTemperature **************************

// ********** Begin Class USunPhysicsLibrary Function RandomSunspotPosition ************************
struct Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics
{
	struct SunPhysicsLibrary_eventRandomSunspotPosition_Parms
	{
		int32 Seed;
		float OutLatitude;
		float OutLongitude;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Generation" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Generate random sunspot position within activity belt */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Generate random sunspot position within activity belt" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FIntPropertyParams NewProp_Seed;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_OutLatitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_OutLongitude;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::NewProp_Seed = { "Seed", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventRandomSunspotPosition_Parms, Seed), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::NewProp_OutLatitude = { "OutLatitude", nullptr, (EPropertyFlags)0x0010000000000180, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventRandomSunspotPosition_Parms, OutLatitude), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::NewProp_OutLongitude = { "OutLongitude", nullptr, (EPropertyFlags)0x0010000000000180, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventRandomSunspotPosition_Parms, OutLongitude), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::NewProp_Seed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::NewProp_OutLatitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::NewProp_OutLongitude,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "RandomSunspotPosition", Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::SunPhysicsLibrary_eventRandomSunspotPosition_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::SunPhysicsLibrary_eventRandomSunspotPosition_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execRandomSunspotPosition)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_Seed);
	P_GET_PROPERTY_REF(FFloatProperty,Z_Param_Out_OutLatitude);
	P_GET_PROPERTY_REF(FFloatProperty,Z_Param_Out_OutLongitude);
	P_FINISH;
	P_NATIVE_BEGIN;
	USunPhysicsLibrary::RandomSunspotPosition(Z_Param_Seed,Z_Param_Out_OutLatitude,Z_Param_Out_OutLongitude);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function RandomSunspotPosition **************************

// ********** Begin Class USunPhysicsLibrary Function SphericalToCartesian *************************
struct Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics
{
	struct SunPhysicsLibrary_eventSphericalToCartesian_Parms
	{
		float Latitude;
		float Longitude;
		float Radius;
		FVector ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Geometry" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Convert spherical coordinates to Cartesian (sun-centered) */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Convert spherical coordinates to Cartesian (sun-centered)" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Latitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Longitude;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Radius;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::NewProp_Latitude = { "Latitude", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventSphericalToCartesian_Parms, Latitude), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::NewProp_Longitude = { "Longitude", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventSphericalToCartesian_Parms, Longitude), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::NewProp_Radius = { "Radius", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventSphericalToCartesian_Parms, Radius), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventSphericalToCartesian_Parms, ReturnValue), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::NewProp_Latitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::NewProp_Longitude,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::NewProp_Radius,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "SphericalToCartesian", Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::SunPhysicsLibrary_eventSphericalToCartesian_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14822401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::SunPhysicsLibrary_eventSphericalToCartesian_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execSphericalToCartesian)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Latitude);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Longitude);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Radius);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FVector*)Z_Param__Result=USunPhysicsLibrary::SphericalToCartesian(Z_Param_Latitude,Z_Param_Longitude,Z_Param_Radius);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function SphericalToCartesian ***************************

// ********** Begin Class USunPhysicsLibrary Function StefanBoltzmannRadiance **********************
struct Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics
{
	struct SunPhysicsLibrary_eventStefanBoltzmannRadiance_Parms
	{
		float TemperatureKelvin;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate Stefan-Boltzmann radiance for given temperature */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate Stefan-Boltzmann radiance for given temperature" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_TemperatureKelvin;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::NewProp_TemperatureKelvin = { "TemperatureKelvin", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventStefanBoltzmannRadiance_Parms, TemperatureKelvin), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventStefanBoltzmannRadiance_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::NewProp_TemperatureKelvin,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "StefanBoltzmannRadiance", Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::SunPhysicsLibrary_eventStefanBoltzmannRadiance_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::SunPhysicsLibrary_eventStefanBoltzmannRadiance_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execStefanBoltzmannRadiance)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_TemperatureKelvin);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::StefanBoltzmannRadiance(Z_Param_TemperatureKelvin);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function StefanBoltzmannRadiance ************************

// ********** Begin Class USunPhysicsLibrary Function SunspotArea **********************************
struct Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics
{
	struct SunPhysicsLibrary_eventSunspotArea_Parms
	{
		float RelativeSize;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sunspot Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate sunspot area from relative size */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate sunspot area from relative size" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RelativeSize;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::NewProp_RelativeSize = { "RelativeSize", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventSunspotArea_Parms, RelativeSize), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventSunspotArea_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::NewProp_RelativeSize,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "SunspotArea", Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::SunPhysicsLibrary_eventSunspotArea_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::SunPhysicsLibrary_eventSunspotArea_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execSunspotArea)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_RelativeSize);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::SunspotArea(Z_Param_RelativeSize);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function SunspotArea ************************************

// ********** Begin Class USunPhysicsLibrary Function SunspotLifetime ******************************
struct Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics
{
	struct SunPhysicsLibrary_eventSunspotLifetime_Parms
	{
		float RelativeSize;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sunspot Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate sunspot lifetime based on size */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate sunspot lifetime based on size" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RelativeSize;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::NewProp_RelativeSize = { "RelativeSize", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventSunspotLifetime_Parms, RelativeSize), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventSunspotLifetime_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::NewProp_RelativeSize,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "SunspotLifetime", Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::SunPhysicsLibrary_eventSunspotLifetime_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::SunPhysicsLibrary_eventSunspotLifetime_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execSunspotLifetime)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_RelativeSize);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::SunspotLifetime(Z_Param_RelativeSize);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function SunspotLifetime ********************************

// ********** Begin Class USunPhysicsLibrary Function SunspotMagneticField *************************
struct Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics
{
	struct SunPhysicsLibrary_eventSunspotMagneticField_Parms
	{
		float RelativeSize;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sunspot Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate sunspot magnetic field strength */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate sunspot magnetic field strength" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RelativeSize;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::NewProp_RelativeSize = { "RelativeSize", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventSunspotMagneticField_Parms, RelativeSize), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventSunspotMagneticField_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::NewProp_RelativeSize,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "SunspotMagneticField", Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::SunPhysicsLibrary_eventSunspotMagneticField_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::SunPhysicsLibrary_eventSunspotMagneticField_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execSunspotMagneticField)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_RelativeSize);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::SunspotMagneticField(Z_Param_RelativeSize);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function SunspotMagneticField ***************************

// ********** Begin Class USunPhysicsLibrary Function TemperatureToColorRGB ************************
struct Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics
{
	struct SunPhysicsLibrary_eventTemperatureToColorRGB_Parms
	{
		float TemperatureKelvin;
		FLinearColor ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Convert temperature in Kelvin to RGB color using blackbody radiation */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Convert temperature in Kelvin to RGB color using blackbody radiation" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_TemperatureKelvin;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::NewProp_TemperatureKelvin = { "TemperatureKelvin", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventTemperatureToColorRGB_Parms, TemperatureKelvin), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventTemperatureToColorRGB_Parms, ReturnValue), Z_Construct_UScriptStruct_FLinearColor, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::NewProp_TemperatureKelvin,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "TemperatureToColorRGB", Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::SunPhysicsLibrary_eventTemperatureToColorRGB_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14822401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::SunPhysicsLibrary_eventTemperatureToColorRGB_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execTemperatureToColorRGB)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_TemperatureKelvin);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(FLinearColor*)Z_Param__Result=USunPhysicsLibrary::TemperatureToColorRGB(Z_Param_TemperatureKelvin);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function TemperatureToColorRGB **************************

// ********** Begin Class USunPhysicsLibrary Function WiensDisplacementLaw *************************
struct Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics
{
	struct SunPhysicsLibrary_eventWiensDisplacementLaw_Parms
	{
		float TemperatureKelvin;
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Physics" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Calculate Wien's displacement law - peak wavelength for given temperature */" },
#endif
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Calculate Wien's displacement law - peak wavelength for given temperature" },
#endif
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_TemperatureKelvin;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::NewProp_TemperatureKelvin = { "TemperatureKelvin", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventWiensDisplacementLaw_Parms, TemperatureKelvin), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunPhysicsLibrary_eventWiensDisplacementLaw_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::NewProp_TemperatureKelvin,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunPhysicsLibrary, nullptr, "WiensDisplacementLaw", Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::SunPhysicsLibrary_eventWiensDisplacementLaw_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x14022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::SunPhysicsLibrary_eventWiensDisplacementLaw_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunPhysicsLibrary::execWiensDisplacementLaw)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_TemperatureKelvin);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=USunPhysicsLibrary::WiensDisplacementLaw(Z_Param_TemperatureKelvin);
	P_NATIVE_END;
}
// ********** End Class USunPhysicsLibrary Function WiensDisplacementLaw ***************************

// ********** Begin Class USunPhysicsLibrary *******************************************************
void USunPhysicsLibrary::StaticRegisterNativesUSunPhysicsLibrary()
{
	UClass* Class = USunPhysicsLibrary::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "AngularDistance", &USunPhysicsLibrary::execAngularDistance },
		{ "CartesianToSpherical", &USunPhysicsLibrary::execCartesianToSpherical },
		{ "DifferentialRotationRate", &USunPhysicsLibrary::execDifferentialRotationRate },
		{ "ExpectedSunspotCount", &USunPhysicsLibrary::execExpectedSunspotCount },
		{ "FlareDuration", &USunPhysicsLibrary::execFlareDuration },
		{ "FlareEnergyRelease", &USunPhysicsLibrary::execFlareEnergyRelease },
		{ "FlareProbabilityMultiplier", &USunPhysicsLibrary::execFlareProbabilityMultiplier },
		{ "InterpolateActivityLevel", &USunPhysicsLibrary::execInterpolateActivityLevel },
		{ "LimbDarkeningCoefficient", &USunPhysicsLibrary::execLimbDarkeningCoefficient },
		{ "PlanckSpectralRadiance", &USunPhysicsLibrary::execPlanckSpectralRadiance },
		{ "ProminenceOccurrenceRate", &USunPhysicsLibrary::execProminenceOccurrenceRate },
		{ "ProminenceStability", &USunPhysicsLibrary::execProminenceStability },
		{ "ProminenceTemperature", &USunPhysicsLibrary::execProminenceTemperature },
		{ "RandomSunspotPosition", &USunPhysicsLibrary::execRandomSunspotPosition },
		{ "SphericalToCartesian", &USunPhysicsLibrary::execSphericalToCartesian },
		{ "StefanBoltzmannRadiance", &USunPhysicsLibrary::execStefanBoltzmannRadiance },
		{ "SunspotArea", &USunPhysicsLibrary::execSunspotArea },
		{ "SunspotLifetime", &USunPhysicsLibrary::execSunspotLifetime },
		{ "SunspotMagneticField", &USunPhysicsLibrary::execSunspotMagneticField },
		{ "TemperatureToColorRGB", &USunPhysicsLibrary::execTemperatureToColorRGB },
		{ "WiensDisplacementLaw", &USunPhysicsLibrary::execWiensDisplacementLaw },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USunPhysicsLibrary;
UClass* USunPhysicsLibrary::GetPrivateStaticClass()
{
	using TClass = USunPhysicsLibrary;
	if (!Z_Registration_Info_UClass_USunPhysicsLibrary.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("SunPhysicsLibrary"),
			Z_Registration_Info_UClass_USunPhysicsLibrary.InnerSingleton,
			StaticRegisterNativesUSunPhysicsLibrary,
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
	return Z_Registration_Info_UClass_USunPhysicsLibrary.InnerSingleton;
}
UClass* Z_Construct_UClass_USunPhysicsLibrary_NoRegister()
{
	return USunPhysicsLibrary::GetPrivateStaticClass();
}
struct Z_Construct_UClass_USunPhysicsLibrary_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Solar physics calculations and utilities\n */" },
#endif
		{ "IncludePath", "SunPhysicsLibrary.h" },
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Solar physics calculations and utilities" },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USunPhysicsLibrary_AngularDistance, "AngularDistance" }, // 115801872
		{ &Z_Construct_UFunction_USunPhysicsLibrary_CartesianToSpherical, "CartesianToSpherical" }, // 346052096
		{ &Z_Construct_UFunction_USunPhysicsLibrary_DifferentialRotationRate, "DifferentialRotationRate" }, // 628826098
		{ &Z_Construct_UFunction_USunPhysicsLibrary_ExpectedSunspotCount, "ExpectedSunspotCount" }, // 176739243
		{ &Z_Construct_UFunction_USunPhysicsLibrary_FlareDuration, "FlareDuration" }, // 1792942521
		{ &Z_Construct_UFunction_USunPhysicsLibrary_FlareEnergyRelease, "FlareEnergyRelease" }, // 823423430
		{ &Z_Construct_UFunction_USunPhysicsLibrary_FlareProbabilityMultiplier, "FlareProbabilityMultiplier" }, // 3991736574
		{ &Z_Construct_UFunction_USunPhysicsLibrary_InterpolateActivityLevel, "InterpolateActivityLevel" }, // 1863380234
		{ &Z_Construct_UFunction_USunPhysicsLibrary_LimbDarkeningCoefficient, "LimbDarkeningCoefficient" }, // 2687751822
		{ &Z_Construct_UFunction_USunPhysicsLibrary_PlanckSpectralRadiance, "PlanckSpectralRadiance" }, // 561321898
		{ &Z_Construct_UFunction_USunPhysicsLibrary_ProminenceOccurrenceRate, "ProminenceOccurrenceRate" }, // 625934861
		{ &Z_Construct_UFunction_USunPhysicsLibrary_ProminenceStability, "ProminenceStability" }, // 2087088296
		{ &Z_Construct_UFunction_USunPhysicsLibrary_ProminenceTemperature, "ProminenceTemperature" }, // 3969077338
		{ &Z_Construct_UFunction_USunPhysicsLibrary_RandomSunspotPosition, "RandomSunspotPosition" }, // 1415973046
		{ &Z_Construct_UFunction_USunPhysicsLibrary_SphericalToCartesian, "SphericalToCartesian" }, // 1936812025
		{ &Z_Construct_UFunction_USunPhysicsLibrary_StefanBoltzmannRadiance, "StefanBoltzmannRadiance" }, // 4039923885
		{ &Z_Construct_UFunction_USunPhysicsLibrary_SunspotArea, "SunspotArea" }, // 3872969720
		{ &Z_Construct_UFunction_USunPhysicsLibrary_SunspotLifetime, "SunspotLifetime" }, // 2165777048
		{ &Z_Construct_UFunction_USunPhysicsLibrary_SunspotMagneticField, "SunspotMagneticField" }, // 3229017588
		{ &Z_Construct_UFunction_USunPhysicsLibrary_TemperatureToColorRGB, "TemperatureToColorRGB" }, // 2873115408
		{ &Z_Construct_UFunction_USunPhysicsLibrary_WiensDisplacementLaw, "WiensDisplacementLaw" }, // 2813692552
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USunPhysicsLibrary>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_USunPhysicsLibrary_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UBlueprintFunctionLibrary,
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_USunPhysicsLibrary_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_USunPhysicsLibrary_Statics::ClassParams = {
	&USunPhysicsLibrary::StaticClass,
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
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_USunPhysicsLibrary_Statics::Class_MetaDataParams), Z_Construct_UClass_USunPhysicsLibrary_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_USunPhysicsLibrary()
{
	if (!Z_Registration_Info_UClass_USunPhysicsLibrary.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USunPhysicsLibrary.OuterSingleton, Z_Construct_UClass_USunPhysicsLibrary_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_USunPhysicsLibrary.OuterSingleton;
}
USunPhysicsLibrary::USunPhysicsLibrary(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(USunPhysicsLibrary);
USunPhysicsLibrary::~USunPhysicsLibrary() {}
// ********** End Class USunPhysicsLibrary *********************************************************

// ********** Begin Class USunMaterialFactory Function CreateChromosphereMaterial ******************
struct Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics
{
	struct SunMaterialFactory_eventCreateChromosphereMaterial_Parms
	{
		UObject* WorldContext;
		float Intensity;
		float Temperature;
		UMaterialInstanceDynamic* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContext;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Intensity;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Temperature;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::NewProp_WorldContext = { "WorldContext", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateChromosphereMaterial_Parms, WorldContext), Z_Construct_UClass_UObject_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::NewProp_Intensity = { "Intensity", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateChromosphereMaterial_Parms, Intensity), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::NewProp_Temperature = { "Temperature", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateChromosphereMaterial_Parms, Temperature), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateChromosphereMaterial_Parms, ReturnValue), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::NewProp_WorldContext,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::NewProp_Intensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::NewProp_Temperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialFactory, nullptr, "CreateChromosphereMaterial", Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::SunMaterialFactory_eventCreateChromosphereMaterial_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::SunMaterialFactory_eventCreateChromosphereMaterial_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialFactory::execCreateChromosphereMaterial)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContext);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Intensity);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Temperature);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInstanceDynamic**)Z_Param__Result=USunMaterialFactory::CreateChromosphereMaterial(Z_Param_WorldContext,Z_Param_Intensity,Z_Param_Temperature);
	P_NATIVE_END;
}
// ********** End Class USunMaterialFactory Function CreateChromosphereMaterial ********************

// ********** Begin Class USunMaterialFactory Function CreateCoronaMaterial ************************
struct Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics
{
	struct SunMaterialFactory_eventCreateCoronaMaterial_Parms
	{
		UObject* WorldContext;
		float CoronaIntensity;
		float CoronaExtent;
		float CoronaTemperature;
		float ActivityLevel;
		UMaterialInstanceDynamic* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContext;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CoronaIntensity;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CoronaExtent;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CoronaTemperature;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ActivityLevel;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_WorldContext = { "WorldContext", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateCoronaMaterial_Parms, WorldContext), Z_Construct_UClass_UObject_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_CoronaIntensity = { "CoronaIntensity", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateCoronaMaterial_Parms, CoronaIntensity), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_CoronaExtent = { "CoronaExtent", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateCoronaMaterial_Parms, CoronaExtent), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_CoronaTemperature = { "CoronaTemperature", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateCoronaMaterial_Parms, CoronaTemperature), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_ActivityLevel = { "ActivityLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateCoronaMaterial_Parms, ActivityLevel), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateCoronaMaterial_Parms, ReturnValue), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_WorldContext,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_CoronaIntensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_CoronaExtent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_CoronaTemperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_ActivityLevel,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialFactory, nullptr, "CreateCoronaMaterial", Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::SunMaterialFactory_eventCreateCoronaMaterial_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::SunMaterialFactory_eventCreateCoronaMaterial_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialFactory::execCreateCoronaMaterial)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContext);
	P_GET_PROPERTY(FFloatProperty,Z_Param_CoronaIntensity);
	P_GET_PROPERTY(FFloatProperty,Z_Param_CoronaExtent);
	P_GET_PROPERTY(FFloatProperty,Z_Param_CoronaTemperature);
	P_GET_PROPERTY(FFloatProperty,Z_Param_ActivityLevel);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInstanceDynamic**)Z_Param__Result=USunMaterialFactory::CreateCoronaMaterial(Z_Param_WorldContext,Z_Param_CoronaIntensity,Z_Param_CoronaExtent,Z_Param_CoronaTemperature,Z_Param_ActivityLevel);
	P_NATIVE_END;
}
// ********** End Class USunMaterialFactory Function CreateCoronaMaterial **************************

// ********** Begin Class USunMaterialFactory Function CreateProminenceMaterial ********************
struct Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics
{
	struct SunMaterialFactory_eventCreateProminenceMaterial_Parms
	{
		UObject* WorldContext;
		float Temperature;
		float Intensity;
		UMaterialInstanceDynamic* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContext;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Temperature;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Intensity;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::NewProp_WorldContext = { "WorldContext", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateProminenceMaterial_Parms, WorldContext), Z_Construct_UClass_UObject_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::NewProp_Temperature = { "Temperature", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateProminenceMaterial_Parms, Temperature), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::NewProp_Intensity = { "Intensity", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateProminenceMaterial_Parms, Intensity), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateProminenceMaterial_Parms, ReturnValue), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::NewProp_WorldContext,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::NewProp_Temperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::NewProp_Intensity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialFactory, nullptr, "CreateProminenceMaterial", Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::SunMaterialFactory_eventCreateProminenceMaterial_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::SunMaterialFactory_eventCreateProminenceMaterial_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialFactory::execCreateProminenceMaterial)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContext);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Temperature);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Intensity);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInstanceDynamic**)Z_Param__Result=USunMaterialFactory::CreateProminenceMaterial(Z_Param_WorldContext,Z_Param_Temperature,Z_Param_Intensity);
	P_NATIVE_END;
}
// ********** End Class USunMaterialFactory Function CreateProminenceMaterial **********************

// ********** Begin Class USunMaterialFactory Function CreateSurfaceMaterial ***********************
struct Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics
{
	struct SunMaterialFactory_eventCreateSurfaceMaterial_Parms
	{
		UObject* WorldContext;
		float SurfaceTemperature;
		float GranulationScale;
		float GranulationContrast;
		float ActivityLevel;
		UTexture2D* NoiseTexture;
		UMaterialInstanceDynamic* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
		{ "CPP_Default_NoiseTexture", "None" },
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_WorldContext;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SurfaceTemperature;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_GranulationScale;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_GranulationContrast;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ActivityLevel;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_NoiseTexture;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_WorldContext = { "WorldContext", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateSurfaceMaterial_Parms, WorldContext), Z_Construct_UClass_UObject_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_SurfaceTemperature = { "SurfaceTemperature", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateSurfaceMaterial_Parms, SurfaceTemperature), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_GranulationScale = { "GranulationScale", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateSurfaceMaterial_Parms, GranulationScale), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_GranulationContrast = { "GranulationContrast", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateSurfaceMaterial_Parms, GranulationContrast), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_ActivityLevel = { "ActivityLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateSurfaceMaterial_Parms, ActivityLevel), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_NoiseTexture = { "NoiseTexture", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateSurfaceMaterial_Parms, NoiseTexture), Z_Construct_UClass_UTexture2D_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventCreateSurfaceMaterial_Parms, ReturnValue), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_WorldContext,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_SurfaceTemperature,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_GranulationScale,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_GranulationContrast,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_ActivityLevel,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_NoiseTexture,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialFactory, nullptr, "CreateSurfaceMaterial", Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::SunMaterialFactory_eventCreateSurfaceMaterial_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04022401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::SunMaterialFactory_eventCreateSurfaceMaterial_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialFactory::execCreateSurfaceMaterial)
{
	P_GET_OBJECT(UObject,Z_Param_WorldContext);
	P_GET_PROPERTY(FFloatProperty,Z_Param_SurfaceTemperature);
	P_GET_PROPERTY(FFloatProperty,Z_Param_GranulationScale);
	P_GET_PROPERTY(FFloatProperty,Z_Param_GranulationContrast);
	P_GET_PROPERTY(FFloatProperty,Z_Param_ActivityLevel);
	P_GET_OBJECT(UTexture2D,Z_Param_NoiseTexture);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UMaterialInstanceDynamic**)Z_Param__Result=USunMaterialFactory::CreateSurfaceMaterial(Z_Param_WorldContext,Z_Param_SurfaceTemperature,Z_Param_GranulationScale,Z_Param_GranulationContrast,Z_Param_ActivityLevel,Z_Param_NoiseTexture);
	P_NATIVE_END;
}
// ********** End Class USunMaterialFactory Function CreateSurfaceMaterial *************************

// ********** Begin Class USunMaterialFactory Function UpdateProminenceData ************************
struct Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics
{
	struct SunMaterialFactory_eventUpdateProminenceData_Parms
	{
		UMaterialInstanceDynamic* Material;
		TArray<FRealisticProminenceData> Prominences;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Prominences_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Material;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Prominences_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Prominences;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::NewProp_Material = { "Material", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventUpdateProminenceData_Parms, Material), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::NewProp_Prominences_Inner = { "Prominences", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FRealisticProminenceData, METADATA_PARAMS(0, nullptr) }; // 4223718033
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::NewProp_Prominences = { "Prominences", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventUpdateProminenceData_Parms, Prominences), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Prominences_MetaData), NewProp_Prominences_MetaData) }; // 4223718033
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::NewProp_Material,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::NewProp_Prominences_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::NewProp_Prominences,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialFactory, nullptr, "UpdateProminenceData", Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::SunMaterialFactory_eventUpdateProminenceData_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::SunMaterialFactory_eventUpdateProminenceData_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialFactory::execUpdateProminenceData)
{
	P_GET_OBJECT(UMaterialInstanceDynamic,Z_Param_Material);
	P_GET_TARRAY_REF(FRealisticProminenceData,Z_Param_Out_Prominences);
	P_FINISH;
	P_NATIVE_BEGIN;
	USunMaterialFactory::UpdateProminenceData(Z_Param_Material,Z_Param_Out_Prominences);
	P_NATIVE_END;
}
// ********** End Class USunMaterialFactory Function UpdateProminenceData **************************

// ********** Begin Class USunMaterialFactory Function UpdateSunspotData ***************************
struct Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics
{
	struct SunMaterialFactory_eventUpdateSunspotData_Parms
	{
		UMaterialInstanceDynamic* Material;
		TArray<FRealisticSunspotData> Sunspots;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Sun Materials" },
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Sunspots_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Material;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Sunspots_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Sunspots;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::NewProp_Material = { "Material", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventUpdateSunspotData_Parms, Material), Z_Construct_UClass_UMaterialInstanceDynamic_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::NewProp_Sunspots_Inner = { "Sunspots", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FRealisticSunspotData, METADATA_PARAMS(0, nullptr) }; // 114593765
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::NewProp_Sunspots = { "Sunspots", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(SunMaterialFactory_eventUpdateSunspotData_Parms, Sunspots), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Sunspots_MetaData), NewProp_Sunspots_MetaData) }; // 114593765
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::NewProp_Material,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::NewProp_Sunspots_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::NewProp_Sunspots,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_USunMaterialFactory, nullptr, "UpdateSunspotData", Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::PropPointers), sizeof(Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::SunMaterialFactory_eventUpdateSunspotData_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04422401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::Function_MetaDataParams), Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::SunMaterialFactory_eventUpdateSunspotData_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(USunMaterialFactory::execUpdateSunspotData)
{
	P_GET_OBJECT(UMaterialInstanceDynamic,Z_Param_Material);
	P_GET_TARRAY_REF(FRealisticSunspotData,Z_Param_Out_Sunspots);
	P_FINISH;
	P_NATIVE_BEGIN;
	USunMaterialFactory::UpdateSunspotData(Z_Param_Material,Z_Param_Out_Sunspots);
	P_NATIVE_END;
}
// ********** End Class USunMaterialFactory Function UpdateSunspotData *****************************

// ********** Begin Class USunMaterialFactory ******************************************************
void USunMaterialFactory::StaticRegisterNativesUSunMaterialFactory()
{
	UClass* Class = USunMaterialFactory::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "CreateChromosphereMaterial", &USunMaterialFactory::execCreateChromosphereMaterial },
		{ "CreateCoronaMaterial", &USunMaterialFactory::execCreateCoronaMaterial },
		{ "CreateProminenceMaterial", &USunMaterialFactory::execCreateProminenceMaterial },
		{ "CreateSurfaceMaterial", &USunMaterialFactory::execCreateSurfaceMaterial },
		{ "UpdateProminenceData", &USunMaterialFactory::execUpdateProminenceData },
		{ "UpdateSunspotData", &USunMaterialFactory::execUpdateSunspotData },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_USunMaterialFactory;
UClass* USunMaterialFactory::GetPrivateStaticClass()
{
	using TClass = USunMaterialFactory;
	if (!Z_Registration_Info_UClass_USunMaterialFactory.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("SunMaterialFactory"),
			Z_Registration_Info_UClass_USunMaterialFactory.InnerSingleton,
			StaticRegisterNativesUSunMaterialFactory,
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
	return Z_Registration_Info_UClass_USunMaterialFactory.InnerSingleton;
}
UClass* Z_Construct_UClass_USunMaterialFactory_NoRegister()
{
	return USunMaterialFactory::GetPrivateStaticClass();
}
struct Z_Construct_UClass_USunMaterialFactory_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Runtime-generated material instances for sun rendering\n */" },
#endif
		{ "IncludePath", "SunPhysicsLibrary.h" },
		{ "ModuleRelativePath", "Public/SunPhysicsLibrary.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Runtime-generated material instances for sun rendering" },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_USunMaterialFactory_CreateChromosphereMaterial, "CreateChromosphereMaterial" }, // 2644254184
		{ &Z_Construct_UFunction_USunMaterialFactory_CreateCoronaMaterial, "CreateCoronaMaterial" }, // 3630057511
		{ &Z_Construct_UFunction_USunMaterialFactory_CreateProminenceMaterial, "CreateProminenceMaterial" }, // 1453697831
		{ &Z_Construct_UFunction_USunMaterialFactory_CreateSurfaceMaterial, "CreateSurfaceMaterial" }, // 88425676
		{ &Z_Construct_UFunction_USunMaterialFactory_UpdateProminenceData, "UpdateProminenceData" }, // 2100194620
		{ &Z_Construct_UFunction_USunMaterialFactory_UpdateSunspotData, "UpdateSunspotData" }, // 2712946695
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USunMaterialFactory>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_USunMaterialFactory_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UObject,
	(UObject* (*)())Z_Construct_UPackage__Script_RealisticSun,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_USunMaterialFactory_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_USunMaterialFactory_Statics::ClassParams = {
	&USunMaterialFactory::StaticClass,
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
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_USunMaterialFactory_Statics::Class_MetaDataParams), Z_Construct_UClass_USunMaterialFactory_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_USunMaterialFactory()
{
	if (!Z_Registration_Info_UClass_USunMaterialFactory.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USunMaterialFactory.OuterSingleton, Z_Construct_UClass_USunMaterialFactory_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_USunMaterialFactory.OuterSingleton;
}
USunMaterialFactory::USunMaterialFactory(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(USunMaterialFactory);
USunMaterialFactory::~USunMaterialFactory() {}
// ********** End Class USunMaterialFactory ********************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h__Script_RealisticSun_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USunPhysicsLibrary, USunPhysicsLibrary::StaticClass, TEXT("USunPhysicsLibrary"), &Z_Registration_Info_UClass_USunPhysicsLibrary, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USunPhysicsLibrary), 134022483U) },
		{ Z_Construct_UClass_USunMaterialFactory, USunMaterialFactory::StaticClass, TEXT("USunMaterialFactory"), &Z_Registration_Info_UClass_USunMaterialFactory, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USunMaterialFactory), 2982506815U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h__Script_RealisticSun_1668511469(TEXT("/Script/RealisticSun"),
	Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h__Script_RealisticSun_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h__Script_RealisticSun_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
