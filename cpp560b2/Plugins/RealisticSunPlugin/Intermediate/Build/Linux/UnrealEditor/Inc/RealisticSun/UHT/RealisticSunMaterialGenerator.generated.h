// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "RealisticSunMaterialGenerator.h"

#ifdef REALISTICSUN_RealisticSunMaterialGenerator_generated_h
#error "RealisticSunMaterialGenerator.generated.h already included, missing '#pragma once' in RealisticSunMaterialGenerator.h"
#endif
#define REALISTICSUN_RealisticSunMaterialGenerator_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

class UMaterialInstanceDynamic;
class UMaterialInterface;
class UObject;
struct FSunMaterialConfig;
struct FSunShaderCode;

// ********** Begin ScriptStruct FSunShaderCode ****************************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_61_GENERATED_BODY \
	friend struct Z_Construct_UScriptStruct_FSunShaderCode_Statics; \
	REALISTICSUN_API static class UScriptStruct* StaticStruct();


struct FSunShaderCode;
// ********** End ScriptStruct FSunShaderCode ******************************************************

// ********** Begin ScriptStruct FSunMaterialConfig ************************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_97_GENERATED_BODY \
	friend struct Z_Construct_UScriptStruct_FSunMaterialConfig_Statics; \
	REALISTICSUN_API static class UScriptStruct* StaticStruct();


struct FSunMaterialConfig;
// ********** End ScriptStruct FSunMaterialConfig **************************************************

// ********** Begin Class URealisticSunMaterialGenerator *******************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_133_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execLoadShaderCode); \
	DECLARE_FUNCTION(execGenerateOpticalEffectsMaterial); \
	DECLARE_FUNCTION(execGenerateProminenceMaterial); \
	DECLARE_FUNCTION(execGenerateChromosphereMaterial); \
	DECLARE_FUNCTION(execGenerateCoronaMaterial); \
	DECLARE_FUNCTION(execGenerateSurfaceMaterial); \
	DECLARE_FUNCTION(execGenerateAllMaterials);


REALISTICSUN_API UClass* Z_Construct_UClass_URealisticSunMaterialGenerator_NoRegister();

#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_133_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesURealisticSunMaterialGenerator(); \
	friend struct Z_Construct_UClass_URealisticSunMaterialGenerator_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend REALISTICSUN_API UClass* Z_Construct_UClass_URealisticSunMaterialGenerator_NoRegister(); \
public: \
	DECLARE_CLASS2(URealisticSunMaterialGenerator, UObject, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/RealisticSun"), Z_Construct_UClass_URealisticSunMaterialGenerator_NoRegister) \
	DECLARE_SERIALIZER(URealisticSunMaterialGenerator)


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_133_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API URealisticSunMaterialGenerator(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	URealisticSunMaterialGenerator(URealisticSunMaterialGenerator&&) = delete; \
	URealisticSunMaterialGenerator(const URealisticSunMaterialGenerator&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, URealisticSunMaterialGenerator); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(URealisticSunMaterialGenerator); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(URealisticSunMaterialGenerator) \
	NO_API virtual ~URealisticSunMaterialGenerator();


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_130_PROLOG
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_133_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_133_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_133_INCLASS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_133_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class URealisticSunMaterialGenerator;

// ********** End Class URealisticSunMaterialGenerator *********************************************

// ********** Begin Class USunMaterialInstanceFactory **********************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_387_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execUpdateProminenceParameters); \
	DECLARE_FUNCTION(execUpdateSunspotParameters); \
	DECLARE_FUNCTION(execCreateProminenceMaterialInstance); \
	DECLARE_FUNCTION(execCreateChromosphereMaterialInstance); \
	DECLARE_FUNCTION(execCreateCoronaMaterialInstance); \
	DECLARE_FUNCTION(execCreateSurfaceMaterialInstance);


REALISTICSUN_API UClass* Z_Construct_UClass_USunMaterialInstanceFactory_NoRegister();

#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_387_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUSunMaterialInstanceFactory(); \
	friend struct Z_Construct_UClass_USunMaterialInstanceFactory_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend REALISTICSUN_API UClass* Z_Construct_UClass_USunMaterialInstanceFactory_NoRegister(); \
public: \
	DECLARE_CLASS2(USunMaterialInstanceFactory, UObject, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/RealisticSun"), Z_Construct_UClass_USunMaterialInstanceFactory_NoRegister) \
	DECLARE_SERIALIZER(USunMaterialInstanceFactory)


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_387_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USunMaterialInstanceFactory(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USunMaterialInstanceFactory(USunMaterialInstanceFactory&&) = delete; \
	USunMaterialInstanceFactory(const USunMaterialInstanceFactory&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USunMaterialInstanceFactory); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USunMaterialInstanceFactory); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USunMaterialInstanceFactory) \
	NO_API virtual ~USunMaterialInstanceFactory();


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_384_PROLOG
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_387_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_387_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_387_INCLASS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h_387_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USunMaterialInstanceFactory;

// ********** End Class USunMaterialInstanceFactory ************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunMaterialGenerator_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
