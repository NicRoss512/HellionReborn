// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SunPhysicsLibrary.h"

#ifdef REALISTICSUN_SunPhysicsLibrary_generated_h
#error "SunPhysicsLibrary.generated.h already included, missing '#pragma once' in SunPhysicsLibrary.h"
#endif
#define REALISTICSUN_SunPhysicsLibrary_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

class UMaterialInstanceDynamic;
class UObject;
class UTexture2D;
enum class ERealisticSunActivityLevel : uint8;
struct FLinearColor;
struct FRealisticProminenceData;
struct FRealisticSunspotData;

// ********** Begin Class USunPhysicsLibrary *******************************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_16_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execLimbDarkeningCoefficient); \
	DECLARE_FUNCTION(execInterpolateActivityLevel); \
	DECLARE_FUNCTION(execRandomSunspotPosition); \
	DECLARE_FUNCTION(execFlareDuration); \
	DECLARE_FUNCTION(execFlareEnergyRelease); \
	DECLARE_FUNCTION(execProminenceStability); \
	DECLARE_FUNCTION(execProminenceTemperature); \
	DECLARE_FUNCTION(execSunspotArea); \
	DECLARE_FUNCTION(execSunspotLifetime); \
	DECLARE_FUNCTION(execSunspotMagneticField); \
	DECLARE_FUNCTION(execProminenceOccurrenceRate); \
	DECLARE_FUNCTION(execFlareProbabilityMultiplier); \
	DECLARE_FUNCTION(execExpectedSunspotCount); \
	DECLARE_FUNCTION(execDifferentialRotationRate); \
	DECLARE_FUNCTION(execAngularDistance); \
	DECLARE_FUNCTION(execCartesianToSpherical); \
	DECLARE_FUNCTION(execSphericalToCartesian); \
	DECLARE_FUNCTION(execPlanckSpectralRadiance); \
	DECLARE_FUNCTION(execStefanBoltzmannRadiance); \
	DECLARE_FUNCTION(execWiensDisplacementLaw); \
	DECLARE_FUNCTION(execTemperatureToColorRGB);


REALISTICSUN_API UClass* Z_Construct_UClass_USunPhysicsLibrary_NoRegister();

#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_16_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUSunPhysicsLibrary(); \
	friend struct Z_Construct_UClass_USunPhysicsLibrary_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend REALISTICSUN_API UClass* Z_Construct_UClass_USunPhysicsLibrary_NoRegister(); \
public: \
	DECLARE_CLASS2(USunPhysicsLibrary, UBlueprintFunctionLibrary, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/RealisticSun"), Z_Construct_UClass_USunPhysicsLibrary_NoRegister) \
	DECLARE_SERIALIZER(USunPhysicsLibrary)


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_16_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USunPhysicsLibrary(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USunPhysicsLibrary(USunPhysicsLibrary&&) = delete; \
	USunPhysicsLibrary(const USunPhysicsLibrary&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USunPhysicsLibrary); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USunPhysicsLibrary); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USunPhysicsLibrary) \
	NO_API virtual ~USunPhysicsLibrary();


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_13_PROLOG
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_16_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_16_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_16_INCLASS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_16_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USunPhysicsLibrary;

// ********** End Class USunPhysicsLibrary *********************************************************

// ********** Begin Class USunMaterialFactory ******************************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_132_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execUpdateProminenceData); \
	DECLARE_FUNCTION(execUpdateSunspotData); \
	DECLARE_FUNCTION(execCreateProminenceMaterial); \
	DECLARE_FUNCTION(execCreateChromosphereMaterial); \
	DECLARE_FUNCTION(execCreateCoronaMaterial); \
	DECLARE_FUNCTION(execCreateSurfaceMaterial);


REALISTICSUN_API UClass* Z_Construct_UClass_USunMaterialFactory_NoRegister();

#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_132_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUSunMaterialFactory(); \
	friend struct Z_Construct_UClass_USunMaterialFactory_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend REALISTICSUN_API UClass* Z_Construct_UClass_USunMaterialFactory_NoRegister(); \
public: \
	DECLARE_CLASS2(USunMaterialFactory, UObject, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/RealisticSun"), Z_Construct_UClass_USunMaterialFactory_NoRegister) \
	DECLARE_SERIALIZER(USunMaterialFactory)


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_132_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USunMaterialFactory(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USunMaterialFactory(USunMaterialFactory&&) = delete; \
	USunMaterialFactory(const USunMaterialFactory&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USunMaterialFactory); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USunMaterialFactory); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USunMaterialFactory) \
	NO_API virtual ~USunMaterialFactory();


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_129_PROLOG
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_132_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_132_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_132_INCLASS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h_132_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USunMaterialFactory;

// ********** End Class USunMaterialFactory ********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_SunPhysicsLibrary_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
