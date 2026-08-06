// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "RealisticSunActor.h"

#ifdef REALISTICSUN_RealisticSunActor_generated_h
#error "RealisticSunActor.generated.h already included, missing '#pragma once' in RealisticSunActor.h"
#endif
#define REALISTICSUN_RealisticSunActor_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

class UMaterialInstanceDynamic;
struct FLinearColor;
struct FRealisticProminenceData;
struct FRealisticSolarFlareData;

// ********** Begin ScriptStruct FRealisticSunspotData *********************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_40_GENERATED_BODY \
	friend struct Z_Construct_UScriptStruct_FRealisticSunspotData_Statics; \
	REALISTICSUN_API static class UScriptStruct* StaticStruct();


struct FRealisticSunspotData;
// ********** End ScriptStruct FRealisticSunspotData ***********************************************

// ********** Begin ScriptStruct FRealisticProminenceData ******************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_81_GENERATED_BODY \
	friend struct Z_Construct_UScriptStruct_FRealisticProminenceData_Statics; \
	REALISTICSUN_API static class UScriptStruct* StaticStruct();


struct FRealisticProminenceData;
// ********** End ScriptStruct FRealisticProminenceData ********************************************

// ********** Begin ScriptStruct FRealisticSolarFlareData ******************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_118_GENERATED_BODY \
	friend struct Z_Construct_UScriptStruct_FRealisticSolarFlareData_Statics; \
	REALISTICSUN_API static class UScriptStruct* StaticStruct();


struct FRealisticSolarFlareData;
// ********** End ScriptStruct FRealisticSolarFlareData ********************************************

// ********** Begin Delegate FOnRealisticSolarFlareEvent *******************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_148_DELEGATE \
REALISTICSUN_API void FOnRealisticSolarFlareEvent_DelegateWrapper(const FMulticastScriptDelegate& OnRealisticSolarFlareEvent, FRealisticSolarFlareData const& FlareData);


// ********** End Delegate FOnRealisticSolarFlareEvent *********************************************

// ********** Begin Delegate FOnRealisticProminenceEvent *******************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_149_DELEGATE \
REALISTICSUN_API void FOnRealisticProminenceEvent_DelegateWrapper(const FMulticastScriptDelegate& OnRealisticProminenceEvent, FRealisticProminenceData const& ProminenceData);


// ********** End Delegate FOnRealisticProminenceEvent *********************************************

// ********** Begin Class ARealisticSunActor *******************************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_158_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execGetSimulationTime); \
	DECLARE_FUNCTION(execGetCurrentRotationAngle); \
	DECLARE_FUNCTION(execTriggerSolarFlare); \
	DECLARE_FUNCTION(execSpawnProminence); \
	DECLARE_FUNCTION(execGenerateProceduralSunspots); \
	DECLARE_FUNCTION(execBlackbodyRadiance); \
	DECLARE_FUNCTION(execTemperatureToColor); \
	DECLARE_FUNCTION(execGetCoronaMID); \
	DECLARE_FUNCTION(execGetSurfaceMID);


REALISTICSUN_API UClass* Z_Construct_UClass_ARealisticSunActor_NoRegister();

#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_158_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesARealisticSunActor(); \
	friend struct Z_Construct_UClass_ARealisticSunActor_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend REALISTICSUN_API UClass* Z_Construct_UClass_ARealisticSunActor_NoRegister(); \
public: \
	DECLARE_CLASS2(ARealisticSunActor, AActor, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/RealisticSun"), Z_Construct_UClass_ARealisticSunActor_NoRegister) \
	DECLARE_SERIALIZER(ARealisticSunActor)


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_158_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ARealisticSunActor(ARealisticSunActor&&) = delete; \
	ARealisticSunActor(const ARealisticSunActor&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ARealisticSunActor); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ARealisticSunActor); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(ARealisticSunActor) \
	NO_API virtual ~ARealisticSunActor();


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_155_PROLOG
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_158_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_158_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_158_INCLASS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h_158_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ARealisticSunActor;

// ********** End Class ARealisticSunActor *********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunActor_h

// ********** Begin Enum ERealisticSunActivityLevel ************************************************
#define FOREACH_ENUM_EREALISTICSUNACTIVITYLEVEL(op) \
	op(ERealisticSunActivityLevel::Minimum) \
	op(ERealisticSunActivityLevel::Low) \
	op(ERealisticSunActivityLevel::Moderate) \
	op(ERealisticSunActivityLevel::High) \
	op(ERealisticSunActivityLevel::Maximum) 

enum class ERealisticSunActivityLevel : uint8;
template<> struct TIsUEnumClass<ERealisticSunActivityLevel> { enum { Value = true }; };
template<> REALISTICSUN_API UEnum* StaticEnum<ERealisticSunActivityLevel>();
// ********** End Enum ERealisticSunActivityLevel **************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
