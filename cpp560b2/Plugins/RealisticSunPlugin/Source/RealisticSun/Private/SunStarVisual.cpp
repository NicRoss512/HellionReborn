// SunStarVisual.cpp
// Визуал звезды: 4 оболочки + MID + PointLight + PostProcessVolume.
// Подробности и обоснование масштабов — в SunStarVisual.h и SunMaterialGraphBuilders.cpp.

#include "SunStarVisual.h"

#include "RealisticSunMaterialGenerator.h"

#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Engine/Scene.h"                   // FWeightedBlendable (Settings.WeightedBlendables)
#include "Engine/PostProcessVolume.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"

USunStarVisualComponent::USunStarVisualComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}

UStaticMeshComponent* USunStarVisualComponent::MakeShell(USceneComponent* Parent, const TCHAR* Name, float ShellScale)
{
	AActor* Owner = GetOwner();
	if (!Owner || !Parent)
	{
		return nullptr;
	}

	UStaticMeshComponent* Shell = NewObject<UStaticMeshComponent>(Owner, Name);
	Shell->SetupAttachment(Parent);
	Shell->SetMobility(EComponentMobility::Movable);
	Shell->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	// Свет стоит внутри непрозрачной оболочки — тени от структуры звезды выключены.
	Shell->SetCastShadow(false);
	Shell->SetHiddenInGame(false);

	static UStaticMesh* SphereMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/EngineMeshes/Sphere.Sphere"));
	if (SphereMesh)
	{
		Shell->SetStaticMesh(SphereMesh);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SunStarVisual: failed to load /Engine/EngineMeshes/Sphere"));
	}

	// Базовая сфера движка имеет радиус 50 UU.
	Shell->SetRelativeScale3D(FVector(ShellScale));
	Shell->RegisterComponent();
	return Shell;
}

UMaterialInstanceDynamic* USunStarVisualComponent::MakeMID(UMaterialInterface* BaseMaterial)
{
	if (!BaseMaterial || !GetOwner())
	{
		return nullptr;
	}
	return UMaterialInstanceDynamic::Create(BaseMaterial, GetOwner());
}

void USunStarVisualComponent::SetCameraParam(const FVector& CamLocation)
{
	const FLinearColor CamCol((float)CamLocation.X, (float)CamLocation.Y, (float)CamLocation.Z, 0.0f);
	if (IsValid(SurfaceMID))      SurfaceMID->SetVectorParameterValue(TEXT("CameraPos"), CamCol);
	if (IsValid(ChromosphereMID)) ChromosphereMID->SetVectorParameterValue(TEXT("CameraPos"), CamCol);
	if (IsValid(ProminenceMID))   ProminenceMID->SetVectorParameterValue(TEXT("CameraPos"), CamCol);
	if (IsValid(CoronaMID))       CoronaMID->SetVectorParameterValue(TEXT("CameraPos"), CamCol);
	// Legacy (Hellion Old):4 сферы + оптика-old нуждаются в камере так же
	if (IsValid(LegacySurfaceMID))      LegacySurfaceMID->SetVectorParameterValue(TEXT("CameraPos"), CamCol);
	if (IsValid(LegacyChromosphereMID)) LegacyChromosphereMID->SetVectorParameterValue(TEXT("CameraPos"), CamCol);
	if (IsValid(LegacyProminenceMID))   LegacyProminenceMID->SetVectorParameterValue(TEXT("CameraPos"), CamCol);
	if (IsValid(LegacyCoronaMID))       LegacyCoronaMID->SetVectorParameterValue(TEXT("CameraPos"), CamCol);
}

void USunStarVisualComponent::BuildStar(USceneComponent* Parent, const FSunStarVisualConfig& InConfig)
{
	if (bBuilt)
	{
		UE_LOG(LogTemp, Warning, TEXT("SunStarVisual: BuildStar called twice, ignoring"));
		return;
	}
	AActor* Owner = GetOwner();
	if (!Owner || !Parent)
	{
		UE_LOG(LogTemp, Error, TEXT("SunStarVisual: BuildStar failed — no owner/parent"));
		return;
	}

	Config = InConfig;
	bBuilt = true;

	// Базовая сфера движка радиусом 50 UU.
	const float UnitScale = Config.SunRadiusUU / 50.0f;

	// ---- оболочки (снизу вверх: фотосфера → хромосфера → протуберанцы → корона) ----
	SurfaceMesh      = MakeShell(Parent, TEXT("SunSurfaceMesh"), UnitScale * Config.SurfaceShellScale);
	ChromosphereMesh = MakeShell(Parent, TEXT("SunChromosphereMesh"), UnitScale * Config.ChromosphereShellScale);
	ProminenceMesh   = MakeShell(Parent, TEXT("SunProminenceMesh"), UnitScale * Config.ProminenceShellScale);
	CoronaMesh       = MakeShell(Parent, TEXT("SunCoronaMesh"), UnitScale * Config.CoronaShellScale);
	GlowMesh         = MakeShell(Parent, TEXT("SunGlowMesh"), UnitScale * Config.GlowShellScale);
	FlareMesh        = MakeShell(Parent, TEXT("SunFlareMesh"), UnitScale * Config.FlareShellScale);

	// ---- Legacy-оболочки (вторая звезда, Custom/*.ush): физики нет (NoCollision) ----
	LegacySurfaceMesh      = MakeShell(Parent, TEXT("LegacySunSurfaceMesh"), UnitScale * Config.LegacySurfaceScale);
	LegacyChromosphereMesh = MakeShell(Parent, TEXT("LegacySunChromosphereMesh"), UnitScale * Config.LegacyChromosphereScale);
	LegacyProminenceMesh   = MakeShell(Parent, TEXT("LegacySunProminenceMesh"), UnitScale * Config.LegacyProminenceScale);
	LegacyCoronaMesh       = MakeShell(Parent, TEXT("LegacySunCoronaMesh"), UnitScale * Config.LegacyCoronaScale);

	// ---- материалы: Load-first (ассет генерируется ТОЛЬКО если его нет) ----
	// В редакторе Generate пересоздаёт/перезаписывает ассет при каждом вызове:
	// старые MID становятся битыми (Warning "not in global object array",
	// оптика мигает, слайдеры вылетают в продакшене).
	const FString& Path = Config.MaterialPackagePath;
	auto LoadMat = [&Path](const TCHAR* Name, UMaterialInterface* (*Gen)(const FString&, bool)) -> UMaterialInterface*
	{
		const FString Full = Path + Name + TEXT(".") + Name;
		if (UMaterialInterface* M = LoadObject<UMaterialInterface>(nullptr, *Full))
		{
			return M;
		}
		return Gen(Path, true);
	};
	SurfaceMID      = MakeMID(LoadMat(TEXT("M_SunSurface"), &URealisticSunMaterialGenerator::GenerateSurfaceMaterial));
	ChromosphereMID = MakeMID(LoadMat(TEXT("M_SunChromosphere"), &URealisticSunMaterialGenerator::GenerateChromosphereMaterial));
	ProminenceMID   = MakeMID(LoadMat(TEXT("M_SunProminence"), &URealisticSunMaterialGenerator::GenerateProminenceMaterial));
	CoronaMID       = MakeMID(LoadMat(TEXT("M_SunCorona"), &URealisticSunMaterialGenerator::GenerateCoronaMaterial));
	OpticalMID      = MakeMID(LoadMat(TEXT("PP_SolarOpticalEffects"), &URealisticSunMaterialGenerator::GenerateOpticalEffectsMaterial));
	GlowMID         = MakeMID(LoadMat(TEXT("M_SunGlow"), &URealisticSunMaterialGenerator::GenerateGlowMaterial));
	FlareMID        = MakeMID(LoadMat(TEXT("M_SunFlare"), &URealisticSunMaterialGenerator::GenerateFlareMaterial));
	CMEMID          = MakeMID(LoadMat(TEXT("M_SunCME"), &URealisticSunMaterialGenerator::GenerateCMEMaterial));
	SolarWindMID    = MakeMID(LoadMat(TEXT("M_SunSolarWind"), &URealisticSunMaterialGenerator::GenerateSolarWindMaterial));
	LegacySurfaceMID      = MakeMID(LoadMat(TEXT("M_SunSurfaceOld"), &URealisticSunMaterialGenerator::GenerateSurfaceMaterialOld));
	LegacyChromosphereMID = MakeMID(LoadMat(TEXT("M_SunChromosphereOld"), &URealisticSunMaterialGenerator::GenerateChromosphereMaterialOld));
	LegacyProminenceMID   = MakeMID(LoadMat(TEXT("M_SunProminenceOld"), &URealisticSunMaterialGenerator::GenerateProminenceMaterialOld));
	LegacyCoronaMID       = MakeMID(LoadMat(TEXT("M_SunCoronaOld"), &URealisticSunMaterialGenerator::GenerateCoronaMaterialOld));
	LegacyOpticalMID      = MakeMID(LoadMat(TEXT("PP_SolarOpticalEffectsOld"), &URealisticSunMaterialGenerator::GenerateOpticalEffectsMaterialOld));

	if (SurfaceMesh && SurfaceMID)           SurfaceMesh->SetMaterial(0, SurfaceMID);
	if (ChromosphereMesh && ChromosphereMID) ChromosphereMesh->SetMaterial(0, ChromosphereMID);
	if (ProminenceMesh && ProminenceMID)     ProminenceMesh->SetMaterial(0, ProminenceMID);
	if (CoronaMesh && CoronaMID)             CoronaMesh->SetMaterial(0, CoronaMID);
	if (GlowMesh && GlowMID)                 GlowMesh->SetMaterial(0, GlowMID);
	if (FlareMesh && FlareMID)               FlareMesh->SetMaterial(0, FlareMID);
	if (LegacySurfaceMesh && LegacySurfaceMID)         LegacySurfaceMesh->SetMaterial(0, LegacySurfaceMID);
	if (LegacyChromosphereMesh && LegacyChromosphereMID) LegacyChromosphereMesh->SetMaterial(0, LegacyChromosphereMID);
	if (LegacyProminenceMesh && LegacyProminenceMID)   LegacyProminenceMesh->SetMaterial(0, LegacyProminenceMID);
	if (LegacyCoronaMesh && LegacyCoronaMID)           LegacyCoronaMesh->SetMaterial(0, LegacyCoronaMID);

	UE_LOG(LogTemp, Log, TEXT("Legacy star: surfaceMesh=%s chromoMesh=%s promMesh=%s coronaMesh=%s | surfaceMID=%s promMID=%s opticalMID=%s"),
		LegacySurfaceMesh ? TEXT("OK") : TEXT("NULL"),
		LegacyChromosphereMesh ? TEXT("OK") : TEXT("NULL"),
		LegacyProminenceMesh ? TEXT("OK") : TEXT("NULL"),
		LegacyCoronaMesh ? TEXT("OK") : TEXT("NULL"),
		LegacySurfaceMID ? TEXT("OK") : TEXT("NULL"),
		LegacyProminenceMID ? TEXT("OK") : TEXT("NULL"),
		LegacyOpticalMID ? TEXT("OK") : TEXT("NULL"));


	if (!SurfaceMID)
	{
		UE_LOG(LogTemp, Error, TEXT("SunStarVisual: surface material unavailable (path=%s) — star will use default material"), *Path);
	}

	// ---- параметры материалов (имена обязаны совпадать с графами плагина) ----
	if (IsValid(SurfaceMID))
	{
		SurfaceMID->SetScalarParameterValue(TEXT("SurfaceTemperature"), Config.SurfaceTemperature);
		SurfaceMID->SetScalarParameterValue(TEXT("RotationSpeed"), Config.RotationSpeedDegPerSec);
		SurfaceMID->SetScalarParameterValue(TEXT("GranulationScale"), Config.GranulationScale);
		SurfaceMID->SetScalarParameterValue(TEXT("GranulationContrast"), Config.GranulationContrast);
	}
	if (IsValid(CoronaMID))
	{
		CoronaMID->SetScalarParameterValue(TEXT("SunRadius"), Config.SunRadiusUU);
		CoronaMID->SetScalarParameterValue(TEXT("CoronaIntensity"), Config.CoronaIntensity);
		CoronaMID->SetScalarParameterValue(TEXT("CoronaSize"), Config.CoronaExtent);
	}
	if (IsValid(GlowMID))
	{
		GlowMID->SetScalarParameterValue(TEXT("SunRadius"), Config.SunRadiusUU);
	}
	if (IsValid(CMEMID))
	{
		CMEMID->SetScalarParameterValue(TEXT("SunRadius"), Config.SunRadiusUU);
	}
	if (IsValid(ChromosphereMID))
	{
		ChromosphereMID->SetScalarParameterValue(TEXT("SunRadius"), Config.SunRadiusUU);
		ChromosphereMID->SetScalarParameterValue(TEXT("ChromosphereIntensity"), Config.ChromosphereIntensity);
	}
	if (IsValid(ProminenceMID))
	{
		ProminenceMID->SetScalarParameterValue(TEXT("SunRadius"), Config.SunRadiusUU);
		ProminenceMID->SetScalarParameterValue(TEXT("ProminenceIntensity"), Config.ProminenceIntensity);
	}
	if (IsValid(OpticalMID))
	{
		OpticalMID->SetScalarParameterValue(TEXT("GodRayIntensity"), Config.GodRayIntensity);
	}
	if (IsValid(LegacyCoronaMID))
	{
		LegacyCoronaMID->SetScalarParameterValue(TEXT("SunRadius"), Config.SunRadiusUU);
		LegacyCoronaMID->SetScalarParameterValue(TEXT("CoronaIntensity"), Config.CoronaIntensity);
		LegacyCoronaMID->SetScalarParameterValue(TEXT("CoronaExtent"), Config.CoronaExtent);
		LegacyCoronaMID->SetScalarParameterValue(TEXT("CoronaTemperature"), Config.CoronaTemperature);
	}
	if (IsValid(LegacyChromosphereMID))
	{
		LegacyChromosphereMID->SetScalarParameterValue(TEXT("SunRadius"), Config.SunRadiusUU);
		LegacyChromosphereMID->SetScalarParameterValue(TEXT("ChromosphereIntensity"), Config.ChromosphereIntensity);
	}
	if (IsValid(LegacyProminenceMID))
	{
		LegacyProminenceMID->SetScalarParameterValue(TEXT("SunRadius"), Config.SunRadiusUU);
		LegacyProminenceMID->SetScalarParameterValue(TEXT("ProminenceIntensity"), Config.ProminenceIntensity);
	}
	if (IsValid(LegacySurfaceMID))
	{
		LegacySurfaceMID->SetScalarParameterValue(TEXT("SurfaceTemperature"), Config.SurfaceTemperature);
		LegacySurfaceMID->SetScalarParameterValue(TEXT("RotationSpeed"), Config.RotationSpeedDegPerSec);
		LegacySurfaceMID->SetScalarParameterValue(TEXT("GranulationScale"), Config.GranulationScale);
		LegacySurfaceMID->SetScalarParameterValue(TEXT("GranulationContrast"), Config.GranulationContrast);
	}

	// Числа из Legacy-протуберанцев — ПОСЛЕ записей (иначе читаем дефолты графа).
	if (IsValid(LegacyProminenceMID))
	{
		float V1 = -1.0f, V2 = -1.0f;
		LegacyProminenceMID->GetScalarParameterValue(TEXT("SunRadius"), V1);
		LegacyProminenceMID->GetScalarParameterValue(TEXT("ProminenceIntensity"), V2);
		UE_LOG(LogTemp, Log, TEXT("Legacy prominence MID: SunRadius=%.3e ProminenceIntensity=%.2f (Config R=%.3e I=%.2f)"),
			V1, V2, Config.SunRadiusUU, Config.ProminenceIntensity);
	}
	if (IsValid(LegacyOpticalMID))
	{
		LegacyOpticalMID->SetScalarParameterValue(TEXT("GodRayIntensity"), Config.GodRayIntensity);
	}

	// ---- PointLight в центре звезды (значения по умолчанию подобраны под последнюю планету) ----
	if (Config.bEnablePointLight)
	{
		SunLight = NewObject<UPointLightComponent>(Owner, TEXT("SunCenterLight"));
		SunLight->SetupAttachment(Parent);
		SunLight->SetMobility(EComponentMobility::Movable);
		SunLight->SetIntensity(Config.LightIntensity);
		SunLight->SetAttenuationRadius(Config.LightAttenuationRadius);
		SunLight->SetLightColor(Config.LightColor);
		SunLight->SetCastShadows(Config.bLightCastShadows);
		SunLight->SetRelativeLocation(FVector::ZeroVector);
		SunLight->RegisterComponent();
	}

	// ---- PostProcessVolume (unbound) с оптическими эффектами ----
	if (Config.bEnablePostProcess && OpticalMID)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = Owner;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		PPVolume = GetWorld()->SpawnActor<APostProcessVolume>(
			Owner->GetActorLocation(), FRotator::ZeroRotator, SpawnParams);
		if (PPVolume)
		{
			PPVolume->bUnbound = true;
			PPVolume->Settings.WeightedBlendables.Array.Add(FWeightedBlendable(1.0f, OpticalMID));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("SunStarVisual: failed to spawn PostProcessVolume"));
		}
	}

	// ---- Legacy PostProcessVolume со старой оптикой (отдельный чекбокс) ----
	if (Config.bEnableLegacyPostProcess && LegacyOpticalMID)
	{
		FActorSpawnParameters SpawnParamsL;
		SpawnParamsL.Owner = Owner;
		SpawnParamsL.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		LegacyPPVolume = GetWorld()->SpawnActor<APostProcessVolume>(
			Owner->GetActorLocation(), FRotator::ZeroRotator, SpawnParamsL);
		if (LegacyPPVolume)
		{
			LegacyPPVolume->bUnbound = true;
			LegacyPPVolume->Settings.WeightedBlendables.Array.Add(FWeightedBlendable(1.0f, LegacyOpticalMID));
		}
	}

	// ---- стартовая позиция камеры в материалы ----
	if (UWorld* World = GetWorld())
	{
		if (APlayerCameraManager* PCM = UGameplayStatics::GetPlayerCameraManager(World, 0))
		{
			SetCameraParam(PCM->GetCameraLocation());
		}
	}

	UE_LOG(LogTemp, Log,
		TEXT("SunStarVisual: star built — R=%.1f UU, shells x%.2f/x%.2f/x%.2f, light=%s, PP=%s"),
		Config.SunRadiusUU, Config.ChromosphereShellScale, Config.ProminenceShellScale, Config.CoronaShellScale,
		SunLight ? TEXT("on") : TEXT("off"), PPVolume ? TEXT("on") : TEXT("off"));
}

void USunStarVisualComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!bBuilt)
	{
		return;
	}
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// Позиция камеры → viewDir/окклюзия фотосферой во всех материалах.
	// Именно это делает пролёт планеты сквозь корону корректным (оболочка изнутри).
	if (APlayerCameraManager* PCM = UGameplayStatics::GetPlayerCameraManager(World, 0))
	{
		SetCameraParam(PCM->GetCameraLocation());
	}

	// Экранная позиция звезды → пост-процесс (гало/лучи следуют за солнцем).
	if (IsValid(OpticalMID))
	{
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0))
		{
			int32 ViewW = 0;
			int32 ViewH = 0;
			PC->GetViewportSize(ViewW, ViewH);
			const FVector SunWorld = GetOwner() ? GetOwner()->GetActorLocation() : FVector::ZeroVector;
			FVector2D ScreenPos;
			FLinearColor SunScreen(0.5f, 0.5f, 0.0f, 0.0f);
			if (ViewW > 0 && ViewH > 0 && PC->ProjectWorldLocationToScreen(SunWorld, ScreenPos, true))
			{
				SunScreen = FLinearColor(ScreenPos.X / ViewW, ScreenPos.Y / ViewH, 0.0f, 0.0f);
			}
			else
			{
				// звезда за камерой — уносим источник эффекта за край экрана
				SunScreen = FLinearColor(-10.0f, -10.0f, 0.0f, 0.0f);
			}
			OpticalMID->SetVectorParameterValue(TEXT("SunScreenPos"), SunScreen);
			if (IsValid(LegacyOpticalMID))
			{
				LegacyOpticalMID->SetVectorParameterValue(TEXT("SunScreenPos"), SunScreen);
			}
		}
	}
	else if (IsValid(LegacyOpticalMID))
	{
		// OpticalMID есть всегда после BuildStar — ветка нужна для полноты
	}
}

// ── Живые настройки (админ-панель) ──────────────────────────────────────────

void USunStarVisualComponent::SetMaterialScalar(FName ParamName, float Value)
{
	UStaticMeshComponent* Meshes[6] = { SurfaceMesh, ChromosphereMesh, ProminenceMesh, CoronaMesh, GlowMesh, FlareMesh };
	for (UStaticMeshComponent* M : Meshes)
	{
		if (M && M->GetMaterial(0))
		{
			if (UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(M->GetMaterial(0)))
			{
				MID->SetScalarParameterValue(ParamName, Value);
			}
		}
	}
	UMaterialInstanceDynamic* LooseMIDs[4] = { OpticalMID, CMEMID, SolarWindMID, nullptr };
	for (UMaterialInstanceDynamic* MID : LooseMIDs)
	{
		if (IsValid(MID))
		{
			MID->SetScalarParameterValue(ParamName, Value);
		}
	}
}

void USunStarVisualComponent::SetShellScales(float SurfaceScale, float ChromosphereScale, float ProminenceScale, float CoronaScale, float GlowScale, float FlareScale)
{
	Config.SurfaceShellScale = SurfaceScale;
	Config.ChromosphereShellScale = ChromosphereScale;
	Config.ProminenceShellScale = ProminenceScale;
	Config.CoronaShellScale = CoronaScale;
	Config.GlowShellScale = GlowScale;
	Config.FlareShellScale = FlareScale;

	const double R = Config.SunRadiusUU;
	if (R <= 0.0)
	{
		return;
	}
	if (IsValid(SurfaceMesh))
	{
		SurfaceMesh->SetRelativeScale3D(FVector(SurfaceScale * R / 50.0));
	}
	if (IsValid(ChromosphereMesh))
	{
		ChromosphereMesh->SetRelativeScale3D(FVector(ChromosphereScale * R / 50.0));
	}
	if (IsValid(ProminenceMesh))
	{
		ProminenceMesh->SetRelativeScale3D(FVector(ProminenceScale * R / 50.0));
	}
	if (IsValid(CoronaMesh))
	{
		CoronaMesh->SetRelativeScale3D(FVector(CoronaScale * R / 50.0));
	}
	if (IsValid(GlowMesh))
	{
		GlowMesh->SetRelativeScale3D(FVector(GlowScale * R / 50.0));
	}
	if (IsValid(FlareMesh))
	{
		FlareMesh->SetRelativeScale3D(FVector(FlareScale * R / 50.0));
	}
}

void USunStarVisualComponent::SetPostProcessEnabled(bool bEnabled)
{
	Config.bEnablePostProcess = bEnabled;

	// Объём мог не создаться на старте (Config.bEnablePostProcess == false).
	if (bEnabled && !PPVolume && OpticalMID)
	{
		if (UWorld* W = GetWorld())
		{
			AActor* Owner = GetOwner();
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = Owner;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			PPVolume = W->SpawnActor<APostProcessVolume>(
				Owner ? Owner->GetActorLocation() : FVector::ZeroVector,
				FRotator::ZeroRotator, SpawnParams);
			if (PPVolume)
			{
				PPVolume->bUnbound = true;
			}
		}
	}

	if (!PPVolume || !OpticalMID)
	{
		return;
	}

	// Вес blendable: ищем добавленный в BuildStar элемент по его MID.
	for (FWeightedBlendable& B : PPVolume->Settings.WeightedBlendables.Array)
	{
		if (B.Object == OpticalMID)
		{
			B.Weight = bEnabled ? 1.0f : 0.0f;
			return;
		}
	}
	if (bEnabled)
	{
		PPVolume->Settings.WeightedBlendables.Array.Add(FWeightedBlendable(1.0f, OpticalMID));
	}
}

// ── Legacy-звезда (Custom/*.ush): отдельное управление ─────────────────────

void USunStarVisualComponent::SetMaterialLegacyScalar(FName ParamName, float Value)
{
	UStaticMeshComponent* Meshes[4] = { LegacySurfaceMesh, LegacyChromosphereMesh, LegacyProminenceMesh, LegacyCoronaMesh };
	for (UStaticMeshComponent* M : Meshes)
	{
		if (M && M->GetMaterial(0))
		{
			if (UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(M->GetMaterial(0)))
			{
				MID->SetScalarParameterValue(ParamName, Value);
			}
		}
	}
	if (IsValid(LegacyOpticalMID))
	{
		LegacyOpticalMID->SetScalarParameterValue(ParamName, Value);
	}
}

void USunStarVisualComponent::SetLegacyShellScales(float SurfaceScale, float ChromosphereScale, float ProminenceScale, float CoronaScale)
{
	Config.LegacySurfaceScale = SurfaceScale;
	Config.LegacyChromosphereScale = ChromosphereScale;
	Config.LegacyProminenceScale = ProminenceScale;
	Config.LegacyCoronaScale = CoronaScale;

	const double R = Config.SunRadiusUU;
	if (R <= 0.0)
	{
		return;
	}
	if (IsValid(LegacySurfaceMesh))
	{
		LegacySurfaceMesh->SetRelativeScale3D(FVector(SurfaceScale * R / 50.0));
	}
	if (IsValid(LegacyChromosphereMesh))
	{
		LegacyChromosphereMesh->SetRelativeScale3D(FVector(ChromosphereScale * R / 50.0));
	}
	if (IsValid(LegacyProminenceMesh))
	{
		LegacyProminenceMesh->SetRelativeScale3D(FVector(ProminenceScale * R / 50.0));
	}
	if (IsValid(LegacyCoronaMesh))
	{
		LegacyCoronaMesh->SetRelativeScale3D(FVector(CoronaScale * R / 50.0));
	}
}

void USunStarVisualComponent::SetLegacyPostProcessEnabled(bool bEnabled)
{
	Config.bEnableLegacyPostProcess = bEnabled;
	if (!bEnabled)
	{
		if (LegacyPPVolume)
		{
			LegacyPPVolume->Destroy();
			LegacyPPVolume = nullptr;
		}
		return;
	}
	if (LegacyPPVolume || !LegacyOpticalMID)
	{
		return; // уже включён, или материалов нет
	}
	if (AActor* Owner = GetOwner())
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = Owner;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		LegacyPPVolume = GetWorld()->SpawnActor<APostProcessVolume>(
			Owner->GetActorLocation(), FRotator::ZeroRotator, SpawnParams);
		if (LegacyPPVolume)
		{
			LegacyPPVolume->bUnbound = true;
			LegacyPPVolume->Settings.WeightedBlendables.Array.Add(FWeightedBlendable(1.0f, LegacyOpticalMID));
		}
	}
}
