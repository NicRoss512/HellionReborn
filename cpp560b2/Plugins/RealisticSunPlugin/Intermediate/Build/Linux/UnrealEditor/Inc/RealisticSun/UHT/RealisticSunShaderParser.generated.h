// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "RealisticSunShaderParser.h"

#ifdef REALISTICSUN_RealisticSunShaderParser_generated_h
#error "RealisticSunShaderParser.generated.h already included, missing '#pragma once' in RealisticSunShaderParser.h"
#endif
#define REALISTICSUN_RealisticSunShaderParser_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

struct FSunParsedShaderFile;

// ********** Begin ScriptStruct FSunShaderFunctionDefinition **************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h_15_GENERATED_BODY \
	friend struct Z_Construct_UScriptStruct_FSunShaderFunctionDefinition_Statics; \
	REALISTICSUN_API static class UScriptStruct* StaticStruct();


struct FSunShaderFunctionDefinition;
// ********** End ScriptStruct FSunShaderFunctionDefinition ****************************************

// ********** Begin ScriptStruct FSunShaderUniformParameter ****************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h_48_GENERATED_BODY \
	friend struct Z_Construct_UScriptStruct_FSunShaderUniformParameter_Statics; \
	REALISTICSUN_API static class UScriptStruct* StaticStruct();


struct FSunShaderUniformParameter;
// ********** End ScriptStruct FSunShaderUniformParameter ******************************************

// ********** Begin ScriptStruct FSunParsedShaderFile **********************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h_69_GENERATED_BODY \
	friend struct Z_Construct_UScriptStruct_FSunParsedShaderFile_Statics; \
	REALISTICSUN_API static class UScriptStruct* StaticStruct();


struct FSunParsedShaderFile;
// ********** End ScriptStruct FSunParsedShaderFile ************************************************

// ********** Begin Class URealisticSunShaderParser ************************************************
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h_94_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execParseShaderFile); \
	DECLARE_FUNCTION(execParseAllShaders);


REALISTICSUN_API UClass* Z_Construct_UClass_URealisticSunShaderParser_NoRegister();

#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h_94_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesURealisticSunShaderParser(); \
	friend struct Z_Construct_UClass_URealisticSunShaderParser_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend REALISTICSUN_API UClass* Z_Construct_UClass_URealisticSunShaderParser_NoRegister(); \
public: \
	DECLARE_CLASS2(URealisticSunShaderParser, UObject, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/RealisticSun"), Z_Construct_UClass_URealisticSunShaderParser_NoRegister) \
	DECLARE_SERIALIZER(URealisticSunShaderParser)


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h_94_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API URealisticSunShaderParser(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	URealisticSunShaderParser(URealisticSunShaderParser&&) = delete; \
	URealisticSunShaderParser(const URealisticSunShaderParser&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, URealisticSunShaderParser); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(URealisticSunShaderParser); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(URealisticSunShaderParser) \
	NO_API virtual ~URealisticSunShaderParser();


#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h_91_PROLOG
#define FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h_94_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h_94_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h_94_INCLASS_NO_PURE_DECLS \
	FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h_94_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class URealisticSunShaderParser;

// ********** End Class URealisticSunShaderParser **************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_project_cpp560b2_Plugins_RealisticSunPlugin_Source_RealisticSun_Public_RealisticSunShaderParser_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
