// Copyright Epic Games, Inc. All Rights Reserved.

#include "RealisticSunMaterialGenerator.h"
#include "Materials/Material.h"
#include "UObject/SavePackage.h"            // UPackage::SavePackage / FSavePackageArgs (SavePackage ниже)
#include "Misc/Paths.h"                     // FPaths::GetPath
#include "HAL/FileManager.h"                // IFileManager::Get()
#include "Materials/MaterialExpressionMultiply.h"
#include "Materials/MaterialExpressionScalarParameter.h"
#include "Materials/MaterialExpressionVectorParameter.h"
#include "Materials/MaterialExpressionTextureObjectParameter.h"
#include "Materials/MaterialExpressionCustom.h"
#include "Materials/MaterialExpressionConstant.h"
#include "Materials/MaterialExpressionConstant2Vector.h"
#include "Materials/MaterialExpressionConstant3Vector.h"
#include "Materials/MaterialExpressionConstant4Vector.h"
#include "Materials/MaterialExpressionWorldPosition.h"
#include "Materials/MaterialExpressionVertexNormalWS.h"
#include "Materials/MaterialExpressionPixelNormalWS.h"
#include "Materials/MaterialExpressionTime.h"
#include "Materials/MaterialExpressionAdd.h"
#include "Materials/MaterialExpressionSubtract.h"
#include "Materials/MaterialExpressionDivide.h"
#include "Materials/MaterialExpressionPower.h"
#include "Materials/MaterialExpressionLinearInterpolate.h"
#include "Materials/MaterialExpressionClamp.h"
#include "Materials/MaterialExpressionSaturate.h"
#include "Materials/MaterialExpressionAbs.h"
#include "Materials/MaterialExpressionFloor.h"
#include "Materials/MaterialExpressionFrac.h"
#include "Materials/MaterialExpressionSine.h"
#include "Materials/MaterialExpressionCosine.h"
#include "Materials/MaterialExpressionComponentMask.h"
#include "Materials/MaterialExpressionAppendVector.h"
#include "Materials/MaterialExpressionDotProduct.h"
#include "Materials/MaterialExpressionDistance.h"
#include "Materials/MaterialExpressionNormalize.h"
#include "Materials/MaterialExpressionReflectionVectorWS.h"
#include "Materials/MaterialExpressionCameraVectorWS.h"
#include "Materials/MaterialExpressionObjectPositionWS.h"
#include "Materials/MaterialExpressionObjectBounds.h"
#include "Materials/MaterialExpressionSceneDepth.h"
#include "Materials/MaterialExpressionTextureCoordinate.h"
#include "Materials/MaterialExpressionPixelDepth.h"
#include "Materials/MaterialExpressionDepthOfFieldFunction.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/Package.h"
#include "Misc/PackageName.h"
#include "HAL/PlatformFileManager.h"

#define LOCTEXT_NAMESPACE "RealisticSunMaterialGenerator"

// (HLSL-сниппеты перенесены в Private/SunShaderCode.cpp)

// ============================================
// Material Asset Helpers
// ============================================

UMaterial* URealisticSunMaterialGenerator::CreateMaterialAsset(const FString& PackagePath, const FString& MaterialName)
{
	FString FullPackagePath = PackagePath + MaterialName;

#if !WITH_EDITOR
	// В готовой сборке материалы НЕ генерируются: без редактора нет ни обвязки
	// выражений (WITH_EDITOR), ни компилятора шейдеров. Только загрузка ассета,
	// который был сгенерирован в редакторе и сварен при паковке.
	FString FullObjectPath = FullPackagePath + TEXT(".") + MaterialName;
	if (UMaterialInterface* Loaded = LoadObject<UMaterialInterface>(nullptr, *FullObjectPath))
	{
		if (UMaterial* LoadedMaterial = Cast<UMaterial>(Loaded))
		{
			return LoadedMaterial;
		}
		UE_LOG(LogTemp, Error, TEXT("Sun asset %s is not a UMaterial"), *FullObjectPath);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Sun material %s not found in build. Open the editor, press Play once to generate it, then rebuild."), *FullObjectPath);
	}
	return nullptr;
#else
	// Редактор: если ассет уже существует — ВОЗВРАЩАЕМ ЕГО, не пересоздаём.
	// Раньше здесь был Rename(old -> transient) + NewObject: каждый реген убивал
	// все ранее созданные MID (родитель уходил в transient) — SIGSEGV в
	// SetScalar/VectorParameterValue и Warning "not in global object array".
	// Граф обновляется Build*MaterialGraph поверх старого (с Empty() коллекции).
	FString FullObjectPath = FullPackagePath + TEXT(".") + MaterialName;
	if (UMaterial* Old = LoadObject<UMaterial>(nullptr, *FullObjectPath))
	{
		return Old;
	}

	UPackage* Package = CreatePackage(*FullPackagePath);
	if (!Package)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create package: %s"), *FullPackagePath);
		return nullptr;
	}

	UMaterial* Material = NewObject<UMaterial>(Package, *MaterialName, RF_Public | RF_Standalone | RF_Transactional);
	if (!Material)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create material: %s"), *MaterialName);
		return nullptr;
	}

	Material->SetFlags(RF_Public | RF_Standalone);

	// Без этого уведомления Content Browser не покажет новый ассет.
	FAssetRegistryModule::AssetCreated(Material);

	return Material;
#endif
}

bool URealisticSunMaterialGenerator::SaveMaterialAsset(UMaterial* Material)
{
	if (!Material)
		return false;

#if WITH_EDITOR
	Material->PreEditChange(nullptr);
	Material->PostEditChange();

	// Раньше здесь был только MarkPackageDirty — ассет оставался в памяти,
	// на диск ничего не писалось, поэтому Content/Materials/Sun/ не появлялся,
	// и в Shipping-сборке нечего было варить (чёрное солнце). Сохраняем явно.
	UPackage* Package = Material->GetOutermost();
	FString PackageFileName = FPackageName::LongPackageNameToFilename(
		Package->GetName(), FPackageName::GetAssetPackageExtension());

	// SavePackage не создаёт родительские папки сам — при первой генерации
	// Content/Materials/Sun/ ещё может не существовать.
	IFileManager::Get().MakeDirectory(*FPaths::GetPath(PackageFileName), true);

	FSavePackageArgs SaveArgs;
	SaveArgs.TopLevelFlags = RF_Public | RF_Standalone;
	SaveArgs.SaveFlags = SAVE_NoError;

	if (UPackage::SavePackage(Package, Material, *PackageFileName, SaveArgs))
	{
		UE_LOG(LogTemp, Log, TEXT("Saved sun material: %s"), *PackageFileName);
		return true;
	}

	UE_LOG(LogTemp, Warning, TEXT("Failed to save sun material: %s"), *PackageFileName);
	Material->MarkPackageDirty();
	return false;
#else
	// В готовой сборке сохранять некуда: ассет должен прийти из cook.
	Material->MarkPackageDirty();
	return true;
#endif
}

// ============================================
// Expression Helpers
// ============================================

UMaterialExpressionScalarParameter* URealisticSunMaterialGenerator::AddScalarParameter(
	UMaterial* Material,
	const FString& ParamName,
	float DefaultValue,
	FVector2D NodePosition,
	const FString& Group)
{
	if (!Material) return nullptr;

	UMaterialExpressionScalarParameter* Param = NewObject<UMaterialExpressionScalarParameter>(Material);
	Param->ParameterName = FName(*ParamName);
	Param->DefaultValue = DefaultValue;
	Param->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Param->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);
	if (!Group.IsEmpty())
	{
		Param->Group = FName(*Group);
	}

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Param);
#endif

	return Param;
}

UMaterialExpressionVectorParameter* URealisticSunMaterialGenerator::AddVectorParameter(
	UMaterial* Material,
	const FString& ParamName,
	FLinearColor DefaultValue,
	FVector2D NodePosition,
	const FString& Group)
{
	if (!Material) return nullptr;

	UMaterialExpressionVectorParameter* Param = NewObject<UMaterialExpressionVectorParameter>(Material);
	Param->ParameterName = FName(*ParamName);
	Param->DefaultValue = DefaultValue;
	Param->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Param->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);
	if (!Group.IsEmpty())
	{
		Param->Group = FName(*Group);
	}

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Param);
#endif

	return Param;
}

UMaterialExpressionTextureObjectParameter* URealisticSunMaterialGenerator::AddTextureParameter(
	UMaterial* Material,
	const FString& ParamName,
	UTexture* DefaultTexture,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionTextureObjectParameter* Param = NewObject<UMaterialExpressionTextureObjectParameter>(Material);
	Param->ParameterName = FName(*ParamName);
	// DefaultValue removed in UE5.6 - texture set via parameter
	Param->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Param->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Param);
#endif

	return Param;
}

UMaterialExpressionCustom* URealisticSunMaterialGenerator::AddCustomNode(
	UMaterial* Material,
	const FString& NodeName,
	const FString& HLSLCode,
	const TArray<FString>& InputNames,
	FVector2D NodePosition,
	int32 OutputType)
{
	if (!Material) return nullptr;

	UMaterialExpressionCustom* CustomNode = NewObject<UMaterialExpressionCustom>(Material);
	CustomNode->Description = NodeName;
	CustomNode->Code = HLSLCode;
	CustomNode->OutputType = static_cast<ECustomMaterialOutputType>(OutputType);

	// Include-файлы Mat_* (пути /Private/... соответствуют маппингу
	// /Plugin/RealisticSun -> Shaders/): подключаются глобально до тела Code.
	CustomNode->IncludeFilePaths.Add(TEXT("/Plugin/RealisticSun/Private/SunNoise.ush"));
	CustomNode->IncludeFilePaths.Add(TEXT("/Plugin/RealisticSun/Private/SunCommon.ush"));

	// Детерминированная индексация с 0: сбрасываем любой дефолтный вход, который
	// UE может создать вместе с нодой, и добавляем именованные входы строго с 0.
	// Все Build*MaterialGraph подключают Inputs[0..N-1] — НЕ менять без синхронной
	// правки всех графов. (Именованный плейсхолдер "In" запрещён: SM6 даёт ошибку
	// "missing input" на несоединённом входе с именем.)
	CustomNode->Inputs.Reset();

	for (int32 i = 0; i < InputNames.Num(); i++)
	{
		FCustomInput NewInput;
		NewInput.InputName = FName(*InputNames[i]);
		CustomNode->Inputs.Add(NewInput);
	}

	CustomNode->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	CustomNode->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(CustomNode);
	CustomNode->RebuildOutputs();
#endif

	return CustomNode;
}

UMaterialExpressionWorldPosition* URealisticSunMaterialGenerator::AddWorldPosition(
	UMaterial* Material,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionWorldPosition* Node = NewObject<UMaterialExpressionWorldPosition>(Material);
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionVertexNormalWS* URealisticSunMaterialGenerator::AddVertexNormal(
	UMaterial* Material,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionVertexNormalWS* Node = NewObject<UMaterialExpressionVertexNormalWS>(Material);
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionPixelNormalWS* URealisticSunMaterialGenerator::AddPixelNormal(
	UMaterial* Material,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionPixelNormalWS* Node = NewObject<UMaterialExpressionPixelNormalWS>(Material);
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionTime* URealisticSunMaterialGenerator::AddTime(
	UMaterial* Material,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionTime* Node = NewObject<UMaterialExpressionTime>(Material);
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionConstant* URealisticSunMaterialGenerator::AddConstant(
	UMaterial* Material,
	float Value,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionConstant* Node = NewObject<UMaterialExpressionConstant>(Material);
	Node->R = Value;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionConstant2Vector* URealisticSunMaterialGenerator::AddConstant2(
	UMaterial* Material,
	float R, float G,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionConstant2Vector* Node = NewObject<UMaterialExpressionConstant2Vector>(Material);
	Node->R = R;
	Node->G = G;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionConstant3Vector* URealisticSunMaterialGenerator::AddConstant3(
	UMaterial* Material,
	float R, float G, float B,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionConstant3Vector* Node = NewObject<UMaterialExpressionConstant3Vector>(Material);
	Node->Constant = FLinearColor(R, G, B, 1.0f);
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionMultiply* URealisticSunMaterialGenerator::AddMultiply(
	UMaterial* Material,
	UMaterialExpression* A,
	UMaterialExpression* B,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionMultiply* Node = NewObject<UMaterialExpressionMultiply>(Material);
	Node->A.Expression = A;
	Node->B.Expression = B;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionAdd* URealisticSunMaterialGenerator::AddAdd(
	UMaterial* Material,
	UMaterialExpression* A,
	UMaterialExpression* B,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionAdd* Node = NewObject<UMaterialExpressionAdd>(Material);
	Node->A.Expression = A;
	Node->B.Expression = B;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionLinearInterpolate* URealisticSunMaterialGenerator::AddLerp(
	UMaterial* Material,
	UMaterialExpression* A,
	UMaterialExpression* B,
	UMaterialExpression* Alpha,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionLinearInterpolate* Node = NewObject<UMaterialExpressionLinearInterpolate>(Material);
	Node->A.Expression = A;
	Node->B.Expression = B;
	Node->Alpha.Expression = Alpha;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionClamp* URealisticSunMaterialGenerator::AddClamp(
	UMaterial* Material,
	UMaterialExpression* Input,
	float Min,
	float Max,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionClamp* Node = NewObject<UMaterialExpressionClamp>(Material);
	Node->Input.Expression = Input;
	Node->MinDefault = Min;
	Node->MaxDefault = Max;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionComponentMask* URealisticSunMaterialGenerator::AddComponentMask(
	UMaterial* Material,
	UMaterialExpression* Input,
	bool R, bool G, bool B, bool A,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionComponentMask* Node = NewObject<UMaterialExpressionComponentMask>(Material);
	Node->Input.Expression = Input;
	Node->R = R;
	Node->G = G;
	Node->B = B;
	Node->A = A;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

UMaterialExpressionPower* URealisticSunMaterialGenerator::AddPower(
	UMaterial* Material,
	UMaterialExpression* Base,
	UMaterialExpression* Exponent,
	FVector2D NodePosition)
{
	if (!Material) return nullptr;

	UMaterialExpressionPower* Node = NewObject<UMaterialExpressionPower>(Material);
	Node->Base.Expression = Base;
	Node->Exponent.Expression = Exponent;
	Node->MaterialExpressionEditorX = FMath::RoundToInt(NodePosition.X);
	Node->MaterialExpressionEditorY = FMath::RoundToInt(NodePosition.Y);

#if WITH_EDITOR
	Material->GetExpressionCollection().AddExpression(Node);
#endif

	return Node;
}

// (Build*MaterialGraph перенесены в Private/SunMaterialGraphBuilders.cpp)

// ============================================
// Public Interface - Generate Materials
// ============================================


// ── Legacy (Custom/*.ush) ──

UMaterialInterface* URealisticSunMaterialGenerator::GenerateSurfaceMaterialOld(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunSurfaceOld");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildSurfaceMaterialGraphOld(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated surface (legacy): %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateCoronaMaterialOld(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunCoronaOld");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildCoronaMaterialGraphOld(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated corona (legacy): %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateChromosphereMaterialOld(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunChromosphereOld");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildChromosphereMaterialGraphOld(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated chromosphere (legacy): %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateProminenceMaterialOld(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunProminenceOld");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildProminenceMaterialGraphOld(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated prominence (legacy): %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateOpticalEffectsMaterialOld(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("PP_SolarOpticalEffectsOld");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildOpticalEffectsMaterialGraphOld(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated optical (PP) (legacy): %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

void URealisticSunMaterialGenerator::GenerateAllMaterials(const FSunMaterialConfig& Config)
{
	FString OutputPath = Config.OutputPath;

	UMaterialInterface* SurfaceMat = GenerateSurfaceMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* CoronaMat = GenerateCoronaMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* ChromosphereMat = GenerateChromosphereMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* ProminenceMat = GenerateProminenceMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* OpticalEffectsMat = GenerateOpticalEffectsMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* GlowMat = GenerateGlowMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* FlareMat = GenerateFlareMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* CMEMat = GenerateCMEMaterial(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* SolarWindMat = GenerateSolarWindMaterial(OutputPath, Config.bVulkanOptimizations);

	// Legacy (ветка pre-mat-adaptation): M_Sun*Old + PP_SolarOpticalEffectsOld
	UMaterialInterface* SurfaceMatOld = GenerateSurfaceMaterialOld(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* CoronaMatOld = GenerateCoronaMaterialOld(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* ChromosphereMatOld = GenerateChromosphereMaterialOld(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* ProminenceMatOld = GenerateProminenceMaterialOld(OutputPath, Config.bVulkanOptimizations);
	UMaterialInterface* OpticalEffectsMatOld = GenerateOpticalEffectsMaterialOld(OutputPath, Config.bVulkanOptimizations);

	UE_LOG(LogTemp, Log, TEXT("Generated all sun materials (9 new + 5 legacy) at: %s"), *OutputPath);
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateSurfaceMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunSurface");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	// Редактор: собираем граф из актуального HLSL и сохраняем ассет на диск.
	// В готовой сборке материал уже сварен при паковке — строить заново нельзя.
	if (Material)
	{
		BuildSurfaceMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated surface material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateCoronaMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunCorona");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildCoronaMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated corona material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateChromosphereMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunChromosphere");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildChromosphereMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated chromosphere material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateProminenceMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunProminence");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildProminenceMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated prominence material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateOpticalEffectsMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("PP_SolarOpticalEffects");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildOpticalEffectsMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated optical effects material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateGlowMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunGlow");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildGlowMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated glow material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateFlareMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunFlare");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildFlareMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated flare material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateCMEMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunCME");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildCMEMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated CME material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

UMaterialInterface* URealisticSunMaterialGenerator::GenerateSolarWindMaterial(const FString& PackagePath, bool bVulkanTarget)
{
	FString MaterialName = TEXT("M_SunSolarWind");
	UMaterial* Material = CreateMaterialAsset(PackagePath, MaterialName);

#if WITH_EDITOR
	if (Material)
	{
		BuildSolarWindMaterialGraph(Material, bVulkanTarget);
		SaveMaterialAsset(Material);
		UE_LOG(LogTemp, Log, TEXT("Generated solar wind material: %s%s"), *PackagePath, *MaterialName);
	}
#endif

	return Material;
}

// ============================================
// Material Instance Factory Implementation
// ============================================

UMaterialInstanceDynamic* USunMaterialInstanceFactory::CreateSurfaceMaterialInstance(
	UObject* WorldContext,
	UMaterialInterface* ParentMaterial,
	float SurfaceTemperature,
	float GranulationScale,
	float GranulationContrast,
	float ActivityLevel,
	float FlareIntensity)
{
	if (!ParentMaterial) return nullptr;

	UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(ParentMaterial, WorldContext);
	if (!MID) return nullptr;

	MID->SetScalarParameterValue(FName("SurfaceTemperature"), SurfaceTemperature);
	MID->SetScalarParameterValue(FName("GranulationScale"), GranulationScale);
	MID->SetScalarParameterValue(FName("GranulationContrast"), GranulationContrast);
	MID->SetScalarParameterValue(FName("ActivityLevel"), ActivityLevel);
	MID->SetScalarParameterValue(FName("FlareIntensity"), FlareIntensity);

	return MID;
}

UMaterialInstanceDynamic* USunMaterialInstanceFactory::CreateCoronaMaterialInstance(
	UObject* WorldContext,
	UMaterialInterface* ParentMaterial,
	float CoronaIntensity,
	float CoronaExtent,
	float CoronaTemperature,
	float ActivityLevel)
{
	if (!ParentMaterial) return nullptr;

	UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(ParentMaterial, WorldContext);
	if (!MID) return nullptr;

	MID->SetScalarParameterValue(FName("CoronaIntensity"), CoronaIntensity);
	MID->SetScalarParameterValue(FName("CoronaExtent"), CoronaExtent);
	MID->SetScalarParameterValue(FName("CoronaTemperature"), CoronaTemperature);
	MID->SetScalarParameterValue(FName("ActivityLevel"), ActivityLevel);

	return MID;
}

UMaterialInstanceDynamic* USunMaterialInstanceFactory::CreateChromosphereMaterialInstance(
	UObject* WorldContext,
	UMaterialInterface* ParentMaterial,
	float Intensity,
	float Temperature)
{
	if (!ParentMaterial) return nullptr;

	UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(ParentMaterial, WorldContext);
	if (!MID) return nullptr;

	MID->SetScalarParameterValue(FName("ChromosphereIntensity"), Intensity);

	return MID;
}

UMaterialInstanceDynamic* USunMaterialInstanceFactory::CreateProminenceMaterialInstance(
	UObject* WorldContext,
	UMaterialInterface* ParentMaterial,
	float Temperature,
	float Intensity)
{
	if (!ParentMaterial) return nullptr;

	UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(ParentMaterial, WorldContext);
	if (!MID) return nullptr;

	MID->SetScalarParameterValue(FName("ProminenceIntensity"), Intensity);

	return MID;
}

void USunMaterialInstanceFactory::UpdateSunspotParameters(
	UMaterialInstanceDynamic* Material,
	const TArray<float>& Latitudes,
	const TArray<float>& Longitudes,
	const TArray<float>& Sizes,
	const TArray<float>& Twists)
{
	if (!Material) return;

	int32 Count = FMath::Min3(Latitudes.Num(), Longitudes.Num(), Sizes.Num());
	Material->SetScalarParameterValue(FName("SunspotCount"), Count);

	for (int32 i = 0; i < FMath::Min(Count, 8); i++)
	{
		FString ParamName = FString::Printf(TEXT("Sunspot%d"), i);
		FLinearColor SpotData(Latitudes[i], Longitudes[i], Sizes[i], Twists.IsValidIndex(i) ? Twists[i] : 0.0f);
		Material->SetVectorParameterValue(FName(*ParamName), SpotData);
	}
}

void USunMaterialInstanceFactory::UpdateProminenceParameters(
	UMaterialInstanceDynamic* Material,
	const TArray<float>& Latitudes,
	const TArray<float>& Longitudes,
	const TArray<float>& Heights,
	const TArray<float>& Intensities)
{
	if (!Material) return;

	int32 Count = FMath::Min3(Latitudes.Num(), Longitudes.Num(), Heights.Num());
	Material->SetScalarParameterValue(FName("ProminenceCount"), Count);

	for (int32 i = 0; i < FMath::Min(Count, 4); i++)
	{
		FString ParamName = FString::Printf(TEXT("Prominence%d"), i);
		FLinearColor PromData(Latitudes[i], Longitudes[i], Heights[i], Intensities.IsValidIndex(i) ? Intensities[i] : 1.0f);
		Material->SetVectorParameterValue(FName(*ParamName), PromData);
	}
}

#undef LOCTEXT_NAMESPACE
