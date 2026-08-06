// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SunParticleEffects.h"

#ifdef REALISTICSUN_SunParticleEffects_generated_h
#error "SunParticleEffects.generated.h already included, missing '#pragma once' in SunParticleEffects.h"
#endif
#define REALISTICSUN_SunParticleEffects_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

struct FLinearColor;
struct FRealisticProminenceData;
struct FRealisticSolarFlareData;

// ********** Begin Class USunParticleEffects ******************************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_20_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execUpdateProminencePositions); \
	DECLARE_FUNCTION(execSetSolarWindIntensity); \
	DECLARE_FUNCTION(execTriggerFlareEffect); \
	DECLARE_FUNCTION(execUpdateParticleEffects); \
	DECLARE_FUNCTION(execInitializeSolarEffects);


REALISTICSUN_API UClass* Z_Construct_UClass_USunParticleEffects_NoRegister();

#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_20_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUSunParticleEffects(); \
	friend struct Z_Construct_UClass_USunParticleEffects_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend REALISTICSUN_API UClass* Z_Construct_UClass_USunParticleEffects_NoRegister(); \
public: \
	DECLARE_CLASS2(USunParticleEffects, UNiagaraComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/RealisticSun"), Z_Construct_UClass_USunParticleEffects_NoRegister) \
	DECLARE_SERIALIZER(USunParticleEffects)


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_20_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	USunParticleEffects(USunParticleEffects&&) = delete; \
	USunParticleEffects(const USunParticleEffects&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USunParticleEffects); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USunParticleEffects); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(USunParticleEffects) \
	NO_API virtual ~USunParticleEffects();


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_17_PROLOG
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_20_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_20_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_20_INCLASS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_20_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USunParticleEffects;

// ********** End Class USunParticleEffects ********************************************************

// ********** Begin Class USolarParticleDataInterface **********************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_69_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execGenerateProminenceFlow); \
	DECLARE_FUNCTION(execTemperatureToParticleColor); \
	DECLARE_FUNCTION(execGenerateFlareVelocity); \
	DECLARE_FUNCTION(execCalculateParticleLifetime); \
	DECLARE_FUNCTION(execGenerateSolarWindVelocity);


REALISTICSUN_API UClass* Z_Construct_UClass_USolarParticleDataInterface_NoRegister();

#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_69_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUSolarParticleDataInterface(); \
	friend struct Z_Construct_UClass_USolarParticleDataInterface_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend REALISTICSUN_API UClass* Z_Construct_UClass_USolarParticleDataInterface_NoRegister(); \
public: \
	DECLARE_CLASS2(USolarParticleDataInterface, UObject, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/RealisticSun"), Z_Construct_UClass_USolarParticleDataInterface_NoRegister) \
	DECLARE_SERIALIZER(USolarParticleDataInterface)


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_69_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USolarParticleDataInterface(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USolarParticleDataInterface(USolarParticleDataInterface&&) = delete; \
	USolarParticleDataInterface(const USolarParticleDataInterface&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USolarParticleDataInterface); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USolarParticleDataInterface); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USolarParticleDataInterface) \
	NO_API virtual ~USolarParticleDataInterface();


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_66_PROLOG
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_69_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_69_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_69_INCLASS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h_69_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USolarParticleDataInterface;

// ********** End Class USolarParticleDataInterface ************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunParticleEffects_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
