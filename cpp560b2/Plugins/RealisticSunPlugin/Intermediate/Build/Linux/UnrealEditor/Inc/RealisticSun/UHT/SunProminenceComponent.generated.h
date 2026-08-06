// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SunProminenceComponent.h"

#ifdef REALISTICSUN_SunProminenceComponent_generated_h
#error "SunProminenceComponent.generated.h already included, missing '#pragma once' in SunProminenceComponent.h"
#endif
#define REALISTICSUN_SunProminenceComponent_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

class USunProminenceComponent;
struct FRealisticProminenceData;

// ********** Begin Class USunProminenceComponent **************************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_19_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execClearGeometry); \
	DECLARE_FUNCTION(execUpdateAnimation); \
	DECLARE_FUNCTION(execGenerateGeometry);


REALISTICSUN_API UClass* Z_Construct_UClass_USunProminenceComponent_NoRegister();

#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_19_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUSunProminenceComponent(); \
	friend struct Z_Construct_UClass_USunProminenceComponent_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend REALISTICSUN_API UClass* Z_Construct_UClass_USunProminenceComponent_NoRegister(); \
public: \
	DECLARE_CLASS2(USunProminenceComponent, UProceduralMeshComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/RealisticSun"), Z_Construct_UClass_USunProminenceComponent_NoRegister) \
	DECLARE_SERIALIZER(USunProminenceComponent)


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_19_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	USunProminenceComponent(USunProminenceComponent&&) = delete; \
	USunProminenceComponent(const USunProminenceComponent&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USunProminenceComponent); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USunProminenceComponent); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USunProminenceComponent) \
	NO_API virtual ~USunProminenceComponent();


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_16_PROLOG
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_19_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_19_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_19_INCLASS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_19_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USunProminenceComponent;

// ********** End Class USunProminenceComponent ****************************************************

// ********** Begin Class USunProminenceManager ****************************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_92_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execGetActiveProminences); \
	DECLARE_FUNCTION(execUpdateAllProminences); \
	DECLARE_FUNCTION(execRemoveProminence); \
	DECLARE_FUNCTION(execSpawnProminence);


REALISTICSUN_API UClass* Z_Construct_UClass_USunProminenceManager_NoRegister();

#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_92_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUSunProminenceManager(); \
	friend struct Z_Construct_UClass_USunProminenceManager_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend REALISTICSUN_API UClass* Z_Construct_UClass_USunProminenceManager_NoRegister(); \
public: \
	DECLARE_CLASS2(USunProminenceManager, USceneComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/RealisticSun"), Z_Construct_UClass_USunProminenceManager_NoRegister) \
	DECLARE_SERIALIZER(USunProminenceManager)


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_92_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	USunProminenceManager(USunProminenceManager&&) = delete; \
	USunProminenceManager(const USunProminenceManager&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USunProminenceManager); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USunProminenceManager); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(USunProminenceManager) \
	NO_API virtual ~USunProminenceManager();


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_89_PROLOG
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_92_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_92_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_92_INCLASS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h_92_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USunProminenceManager;

// ********** End Class USunProminenceManager ******************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunProminenceComponent_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
