// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "RealisticSunMaterialGenerator.generated.h"

class UMaterial;
class UMaterialExpression;
class UMaterialExpressionCustom;
class UMaterialExpressionScalarParameter;
class UMaterialExpressionVectorParameter;
class UMaterialExpressionTextureObjectParameter;
class UMaterialExpressionFunctionInput;
class UMaterialExpressionFunctionOutput;
class UMaterialExpressionTextureCoordinate;
class UMaterialExpressionVertexColor;
class UMaterialExpressionWorldPosition;
class UMaterialExpressionVertexNormalWS;
class UMaterialExpressionPixelNormalWS;
class UMaterialExpressionViewSize;
class UMaterialExpressionTime;
class UMaterialExpressionConstant;
class UMaterialExpressionConstant2Vector;
class UMaterialExpressionConstant3Vector;
class UMaterialExpressionConstant4Vector;
class UMaterialExpressionAdd;
class UMaterialExpressionMultiply;
class UMaterialExpressionSubtract;
class UMaterialExpressionDivide;
class UMaterialExpressionPower;
class UMaterialExpressionLinearInterpolate;
class UMaterialExpressionClamp;
class UMaterialExpressionSaturate;
class UMaterialExpressionAbs;
class UMaterialExpressionFloor;
class UMaterialExpressionFrac;
class UMaterialExpressionSine;
class UMaterialExpressionCosine;
class UMaterialExpressionComponentMask;
class UMaterialExpressionAppendVector;
class UMaterialExpressionDotProduct;
class UMaterialExpressionDistance;
class UMaterialExpressionNormalize;
class UMaterialExpressionReflectionVectorWS;
class UMaterialExpressionCameraVectorWS;
class UMaterialExpressionObjectPositionWS;
class UMaterialExpressionObjectBounds;
class UMaterialExpressionSceneDepth;
class UMaterialExpressionSceneTexture;

/**
 * HLSL code containers for each shader component
 * These are extracted from the .usf files for use in Custom nodes
 */
USTRUCT(BlueprintType)
struct FSunShaderCode
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere)
	FString NoiseFunctions;

	UPROPERTY(VisibleAnywhere)
	FString GranulationCode;

	UPROPERTY(VisibleAnywhere)
	FString SunspotCode;

	UPROPERTY(VisibleAnywhere)
	FString FaculaeCode;

	UPROPERTY(VisibleAnywhere)
	FString CoronaCode;

	UPROPERTY(VisibleAnywhere)
	FString ChromosphereCode;

	UPROPERTY(VisibleAnywhere)
	FString ProminenceCode;

	UPROPERTY(VisibleAnywhere)
	FString OpticalEffectsCode;

	UPROPERTY(VisibleAnywhere)
	FString BlackbodyCode;
};

/**
 * Material generation configuration for Linux Vulkan target
 */
USTRUCT(BlueprintType)
struct FSunMaterialConfig
{
	GENERATED_BODY()

	// Shader compilation target
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString ShaderTarget = TEXT("sf_vulkan_sm5");

	// Enable Vulkan-specific optimizations
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bVulkanOptimizations = true;

	// Use half precision where possible
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bUseHalfPrecision = false;

	// Enable conservative depth output
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bConservativeDepth = true;

	// Material output path
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString OutputPath = TEXT("/Game/Materials/Sun/");

	// Generate debug comments in shader code
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bGenerateDebugComments = false;
};

/**
 * Automatic material generator for Realistic Sun System
 * Creates complete material graphs programmatically in C++
 * 
 * Target: Linux Vulkan UE5.6
 */
UCLASS(BlueprintType)
class REALISTICSUN_API URealisticSunMaterialGenerator : public UObject
{
	GENERATED_BODY()

public:
	// ============== Main Generation Functions ==============

	/** Generate all sun materials at once */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials", meta = (CallInEditor = "true"))
	static void GenerateAllMaterials(const FSunMaterialConfig& Config);

	/** Generate surface material with granulation, sunspots, faculae */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInterface* GenerateSurfaceMaterial(const FString& PackagePath, bool bVulkanTarget = true);

	/** Generate corona material with K/F/E corona, streamers, holes */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInterface* GenerateCoronaMaterial(const FString& PackagePath, bool bVulkanTarget = true);

	/** Generate chromosphere material with spicules, H-alpha emission */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInterface* GenerateChromosphereMaterial(const FString& PackagePath, bool bVulkanTarget = true);

	/** Generate prominence material for procedural plasma arcs */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInterface* GenerateProminenceMaterial(const FString& PackagePath, bool bVulkanTarget = true);

	/** Generate post-process material for god rays, lens flare, bloom */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInterface* GenerateOpticalEffectsMaterial(const FString& PackagePath, bool bVulkanTarget = true);

	/** Generate glow shell material (Mat_Glow) */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInterface* GenerateGlowMaterial(const FString& PackagePath, bool bVulkanTarget = true);

	/** Generate flare layer material (Mat_Flare) */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInterface* GenerateFlareMaterial(const FString& PackagePath, bool bVulkanTarget = true);

	/** Generate CME material (Mat_CME, applied after Niagara assembly in editor) */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInterface* GenerateCMEMaterial(const FString& PackagePath, bool bVulkanTarget = true);

	/** Generate solar wind particle material (Mat_SolarWind, for Niagara renderer) */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInterface* GenerateSolarWindMaterial(const FString& PackagePath, bool bVulkanTarget = true);

	// ── Legacy (ветка pre-mat-adaptation, Custom/*.ush): M_Sun*Old ──
	static UMaterialInterface* GenerateSurfaceMaterialOld(const FString& PackagePath, bool bVulkanTarget = true);
	static UMaterialInterface* GenerateCoronaMaterialOld(const FString& PackagePath, bool bVulkanTarget = true);
	static UMaterialInterface* GenerateChromosphereMaterialOld(const FString& PackagePath, bool bVulkanTarget = true);
	static UMaterialInterface* GenerateProminenceMaterialOld(const FString& PackagePath, bool bVulkanTarget = true);
	static UMaterialInterface* GenerateOpticalEffectsMaterialOld(const FString& PackagePath, bool bVulkanTarget = true);

	// ============== Shader Code Access ==============

	/** Get all shader code from .usf files */
	UFUNCTION(BlueprintCallable, Category = "Sun Shaders")
	static FSunShaderCode LoadShaderCode();

	/** Get noise functions HLSL (shared across all materials) */
	static FString GetNoiseFunctionsHLSL();

	/** Get blackbody color conversion HLSL */
	static FString GetBlackbodyHLSL();

	/** Get granulation code HLSL */
	static FString GetGranulationHLSL();

	/** Get sunspot code HLSL */
	static FString GetSunspotHLSL();

	/** Get faculae code HLSL */
	static FString GetFaculaeHLSL();

	/** Get corona composite code HLSL */
	static FString GetCoronaCompositeHLSL();

	/** Get chromosphere code HLSL */
	static FString GetChromosphereHLSL();

	/** Get prominence code HLSL */
	static FString GetProminenceHLSL();

	/** Get optical effects code HLSL */
	static FString GetOpticalEffectsHLSL();

private:
	// ============== Material Asset Helpers ==============

	/** Create a new material asset */
	static UMaterial* CreateMaterialAsset(const FString& PackagePath, const FString& MaterialName);

	/** Save material asset */
	static bool SaveMaterialAsset(UMaterial* Material);

	// ============== Expression Helpers ==============

	/** Add scalar parameter to material */
	static UMaterialExpressionScalarParameter* AddScalarParameter(
		UMaterial* Material,
		const FString& ParamName,
		float DefaultValue,
		FVector2D NodePosition,
		const FString& Group = TEXT(""));

	/** Add vector parameter to material */
	static UMaterialExpressionVectorParameter* AddVectorParameter(
		UMaterial* Material,
		const FString& ParamName,
		FLinearColor DefaultValue,
		FVector2D NodePosition,
		const FString& Group = TEXT(""));

	/** Add texture object parameter to material */
	static UMaterialExpressionTextureObjectParameter* AddTextureParameter(
		UMaterial* Material,
		const FString& ParamName,
		class UTexture* DefaultTexture,
		FVector2D NodePosition);

	/** Add custom node with HLSL code */
	static UMaterialExpressionCustom* AddCustomNode(
		UMaterial* Material,
		const FString& NodeName,
		const FString& HLSLCode,
		const TArray<FString>& InputNames,
		FVector2D NodePosition,
		int32 OutputType = 3); // CMOT_Float3

	/** Add world position node */
	static UMaterialExpressionWorldPosition* AddWorldPosition(
		UMaterial* Material,
		FVector2D NodePosition);

	/** Add vertex normal node */
	static UMaterialExpressionVertexNormalWS* AddVertexNormal(
		UMaterial* Material,
		FVector2D NodePosition);

	/** Add pixel normal node */
	static UMaterialExpressionPixelNormalWS* AddPixelNormal(
		UMaterial* Material,
		FVector2D NodePosition);

	/** Add time node */
	static UMaterialExpressionTime* AddTime(
		UMaterial* Material,
		FVector2D NodePosition);

	/** Add constant node */
	static UMaterialExpressionConstant* AddConstant(
		UMaterial* Material,
		float Value,
		FVector2D NodePosition);

	/** Add constant 2 vector */
	static UMaterialExpressionConstant2Vector* AddConstant2(
		UMaterial* Material,
		float R, float G,
		FVector2D NodePosition);

	/** Add constant 3 vector */
	static UMaterialExpressionConstant3Vector* AddConstant3(
		UMaterial* Material,
		float R, float G, float B,
		FVector2D NodePosition);

	/** Add multiply node */
	static UMaterialExpressionMultiply* AddMultiply(
		UMaterial* Material,
		UMaterialExpression* A,
		UMaterialExpression* B,
		FVector2D NodePosition);

	/** Add add node */
	static UMaterialExpressionAdd* AddAdd(
		UMaterial* Material,
		UMaterialExpression* A,
		UMaterialExpression* B,
		FVector2D NodePosition);

	/** Add lerp node */
	static UMaterialExpressionLinearInterpolate* AddLerp(
		UMaterial* Material,
		UMaterialExpression* A,
		UMaterialExpression* B,
		UMaterialExpression* Alpha,
		FVector2D NodePosition);

	/** Add clamp node */
	static UMaterialExpressionClamp* AddClamp(
		UMaterial* Material,
		UMaterialExpression* Input,
		float Min,
		float Max,
		FVector2D NodePosition);

	/** Add component mask node */
	static UMaterialExpressionComponentMask* AddComponentMask(
		UMaterial* Material,
		UMaterialExpression* Input,
		bool R, bool G, bool B, bool A,
		FVector2D NodePosition);

	/** Add power node */
	static UMaterialExpressionPower* AddPower(
		UMaterial* Material,
		UMaterialExpression* Base,
		UMaterialExpression* Exponent,
		FVector2D NodePosition);

	// ============== Material Graph Builders ==============

	/** Build complete surface material graph */
	static void BuildSurfaceMaterialGraph(UMaterial* Material, bool bVulkanTarget);

	/** Build complete corona material graph */
	static void BuildCoronaMaterialGraph(UMaterial* Material, bool bVulkanTarget);

	/** Build complete chromosphere material graph */
	static void BuildChromosphereMaterialGraph(UMaterial* Material, bool bVulkanTarget);

	/** Build complete prominence material graph */
	static void BuildProminenceMaterialGraph(UMaterial* Material, bool bVulkanTarget);

	/** Build optical effects post-process material graph */
	static void BuildOpticalEffectsMaterialGraph(UMaterial* Material, bool bVulkanTarget);

	/** Build glow shell material graph (Mat_Glow) */
	static void BuildGlowMaterialGraph(UMaterial* Material, bool bVulkanTarget);

	/** Build flare layer material graph (Mat_Flare) */
	static void BuildFlareMaterialGraph(UMaterial* Material, bool bVulkanTarget);

	/** Build CME material graph (Mat_CME) */
	static void BuildCMEMaterialGraph(UMaterial* Material, bool bVulkanTarget);

	/** Build solar wind particle material graph (Mat_SolarWind) */
	static void BuildSolarWindMaterialGraph(UMaterial* Material, bool bVulkanTarget);

	// ── Legacy: графы из Custom/*.ush (старые входы/параметры, без LOD/Debug) ──
	static void BuildSurfaceMaterialGraphOld(UMaterial* Material, bool bVulkanTarget);
	static void BuildCoronaMaterialGraphOld(UMaterial* Material, bool bVulkanTarget);
	static void BuildChromosphereMaterialGraphOld(UMaterial* Material, bool bVulkanTarget);
	static void BuildProminenceMaterialGraphOld(UMaterial* Material, bool bVulkanTarget);
	static void BuildOpticalEffectsMaterialGraphOld(UMaterial* Material, bool bVulkanTarget);

	// ============== Composite Shader Builders ==============

	/** Create surface evaluation custom node with all effects */
	static UMaterialExpressionCustom* CreateSurfaceEvaluationNode(
		UMaterial* Material,
		const TArray<UMaterialExpression*>& Inputs,
		FVector2D NodePosition);

	/** Create corona evaluation custom node */
	static UMaterialExpressionCustom* CreateCoronaEvaluationNode(
		UMaterial* Material,
		const TArray<UMaterialExpression*>& Inputs,
		FVector2D NodePosition);

	/** Create chromosphere evaluation custom node */
	static UMaterialExpressionCustom* CreateChromosphereEvaluationNode(
		UMaterial* Material,
		const TArray<UMaterialExpression*>& Inputs,
		FVector2D NodePosition);

	/** Create prominence evaluation custom node */
	static UMaterialExpressionCustom* CreateProminenceEvaluationNode(
		UMaterial* Material,
		const TArray<UMaterialExpression*>& Inputs,
		FVector2D NodePosition);

	/** Create optical effects evaluation custom node */
	static UMaterialExpressionCustom* CreateOpticalEffectsEvaluationNode(
		UMaterial* Material,
		const TArray<UMaterialExpression*>& Inputs,
		FVector2D NodePosition);

	// ============== Vulkan-Specific Helpers ==============

	/** Add Vulkan-compatible shader preamble */
	static FString GetVulkanPreamble();

	/** Add precision qualifiers for Vulkan */
	static FString GetPrecisionDefines(bool bHalfPrecision);

	/** Fix HLSL for Vulkan compatibility */
	static FString FixHLSLForVulkan(const FString& HLSL);
};

/**
 * Runtime material instance factory for dynamic sun parameters
 */
UCLASS(BlueprintType)
class REALISTICSUN_API USunMaterialInstanceFactory : public UObject
{
	GENERATED_BODY()

public:
	/** Create a complete surface material instance with all parameters */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInstanceDynamic* CreateSurfaceMaterialInstance(
		UObject* WorldContext,
		UMaterialInterface* ParentMaterial,
		float SurfaceTemperature = 5778.0f,
		float GranulationScale = 1.0f,
		float GranulationContrast = 0.3f,
		float ActivityLevel = 0.5f,
		float FlareIntensity = 0.0f);

	/** Create a corona material instance */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInstanceDynamic* CreateCoronaMaterialInstance(
		UObject* WorldContext,
		UMaterialInterface* ParentMaterial,
		float CoronaIntensity = 1.0f,
		float CoronaExtent = 2.5f,
		float CoronaTemperature = 2000000.0f,
		float ActivityLevel = 0.5f);

	/** Create a chromosphere material instance */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInstanceDynamic* CreateChromosphereMaterialInstance(
		UObject* WorldContext,
		UMaterialInterface* ParentMaterial,
		float Intensity = 0.5f,
		float Temperature = 10000.0f);

	/** Create a prominence material instance */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static UMaterialInstanceDynamic* CreateProminenceMaterialInstance(
		UObject* WorldContext,
		UMaterialInterface* ParentMaterial,
		float Temperature = 10000.0f,
		float Intensity = 1.0f);

	/** Update sunspot data in material */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static void UpdateSunspotParameters(
		UMaterialInstanceDynamic* Material,
		const TArray<float>& Latitudes,
		const TArray<float>& Longitudes,
		const TArray<float>& Sizes,
		const TArray<float>& Twists);

	/** Update prominence data in material */
	UFUNCTION(BlueprintCallable, Category = "Sun Materials")
	static void UpdateProminenceParameters(
		UMaterialInstanceDynamic* Material,
		const TArray<float>& Latitudes,
		const TArray<float>& Longitudes,
		const TArray<float>& Heights,
		const TArray<float>& Intensities);
};
