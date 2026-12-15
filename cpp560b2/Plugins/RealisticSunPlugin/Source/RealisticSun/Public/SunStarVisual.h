// SunStarVisual.h
// Визуал звезды целиком принадлежит плагину: 4 оболочки (фотосфера, хромосфера,
// протуберанцы, корона), динамические материалы, PointLight в центре и
// PostProcessVolume с оптическими эффектами. Основной код (HellionActor) только
// вызывает BuildStar() с параметрами из JSON.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SunStarVisual.generated.h"

class UStaticMeshComponent;
class UMaterialInstanceDynamic;
class UPointLightComponent;
class APostProcessVolume;

/** Параметры всей визуальной структуры звезды. */
USTRUCT(BlueprintType)
struct REALISTICSUN_API FSunStarVisualConfig
{
	GENERATED_BODY()

	// ----- геометрия -----
	/** Радиус поверхности в UU (Radius / MetersPerUU * VisualScale). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Geometry")
	float SunRadiusUU = 1000.0f;

	/** Оболочка хромосферы, множитель радиуса (SDO: тонкая красная кайма). */
	/** Множитель радиуса фотосферы. Правится в .h (дефолт действует — SetupVisual его не затирает) и слайдером «Фотосфера» панели. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Geometry")
	float SurfaceShellScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Geometry")
	float ChromosphereShellScale = 1.05f;

	/** Оболочка протуберанцер, множитель радиуса (видны нити вне диска). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Geometry")
	float ProminenceShellScale = 1.4f;

	/** Оболочка короны, множитель радиуса (длинные стримеры до ~2.6 R). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Geometry")
	float CoronaShellScale = 2.6f;

	/** Оболочка Glow (Mat_Glow), множитель радиуса — мягкий ореол вокруг звезды. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Geometry")
	float GlowShellScale = 3.0f;

	/** Слой Flare (Mat_Flare), множитель радиуса — вспышки чуть выше поверхности. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Geometry")
	float FlareShellScale = 1.001f;

	// Legacy-звезда (Custom/*.ush): обычные масштабы (1x), отдельное управление.
	float LegacySurfaceScale = 1.0f;
	float LegacyChromosphereScale = 1.05f;
	float LegacyProminenceScale = 1.4f;
	float LegacyCoronaScale = 2.6f;
	bool bEnableLegacyPostProcess = false;

	// ----- параметры материалов -----
	/** Скорость вращения поверхности, град/сек (360 / период_сек). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Materials")
	float RotationSpeedDegPerSec = 0.0042f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Materials")
	float SurfaceTemperature = 5778.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Materials")
	float GranulationScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Materials")
	float GranulationContrast = 0.35f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Materials")
	float ChromosphereIntensity = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Materials")
	float ProminenceIntensity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Materials")
	float CoronaIntensity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Materials")
	float CoronaExtent = 2.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Materials")
	float CoronaTemperature = 2000000.0f;

	// ----- PointLight в центре звезды -----
	/**
	 * Интенсивность в candela. Значение подобрано «на глаз» под освещение
	 * последней планеты при MetersPerUU=1 (масштаб AU в UU) — не трогать без нужды.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Light")
	float LightIntensity = 7766279436516720640.0f;

	/** Радиус затухания: большой, чтобы свет доставал до последней планеты. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Light")
	float LightAttenuationRadius = 1.0e20f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Light")
	FLinearColor LightColor = FLinearColor(1.0f, 0.95f, 0.88f, 1.0f);

	/** Тени от звезды выключены по умолчанию: свет стоит ВНУТРИ непрозрачной оболочки. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Light")
	bool bLightCastShadows = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Light")
	bool bEnablePointLight = true;

	// ----- пост-процесс (гало, лучи диафрагмы, гости объектива) -----
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|PostProcess")
	bool bEnablePostProcess = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|PostProcess")
	float GodRayIntensity = 1.0f;

	// ----- ассеты -----
	/** Пакет с материалами M_Sun* / PP_SolarOpticalEffects (генерирует Start.cpp). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun Star|Assets")
	FString MaterialPackagePath = TEXT("/Game/Materials/Sun/");
};

/**
 * Компонент-владелец визуала звезды. Вызывать один раз:
 *   StarVisual->BuildStar(VisualRoot, Config);
 * После BuildStar компонент каждый кадр обновляет CameraPos во всех материалах
 * (корректный viewDir/окклюзия изнутри короны) и SunScreenPos в пост-процессе.
 */
UCLASS(ClassGroup = (RealisticSun), meta = (BlueprintSpawnableComponent))
class REALISTICSUN_API USunStarVisualComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USunStarVisualComponent();

	/** Строит всю структуру звезды под Parent (оболочки + MID + свет + PP). */
	void BuildStar(USceneComponent* Parent, const FSunStarVisualConfig& InConfig);

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UStaticMeshComponent* GetSurfaceMesh() const { return SurfaceMesh; }
	UStaticMeshComponent* GetChromosphereMesh() const { return ChromosphereMesh; }
	UStaticMeshComponent* GetProminenceMesh()   const { return ProminenceMesh; }
	UStaticMeshComponent* GetCoronaMesh()       const { return CoronaMesh; }
	UStaticMeshComponent* GetGlowMesh()         const { return GlowMesh; }
	UStaticMeshComponent* GetFlareMesh()        const { return FlareMesh; }
	UStaticMeshComponent* GetLegacySurfaceMesh()      const { return LegacySurfaceMesh; }
	UStaticMeshComponent* GetLegacyChromosphereMesh() const { return LegacyChromosphereMesh; }
	UStaticMeshComponent* GetLegacyProminenceMesh()   const { return LegacyProminenceMesh; }
	UStaticMeshComponent* GetLegacyCoronaMesh()       const { return LegacyCoronaMesh; }
	UPointLightComponent* GetSunLight() const { return SunLight; }
	const FSunStarVisualConfig& GetConfig() const { return Config; }

	/**
	 * Живое обновление параметра материала: пишет Value во все MID
	 * (поверхность + оболочки + оптика + Glow/Flare/CME/Wind). Если параметра
	 * в графе нет — молча пропускает. Можно звать из тика (ничего не пересоздаёт).
	 */
	void SetMaterialScalar(FName ParamName, float Value);

	/**
	 * Живые масштабы сфер (множители от радиуса звезды): пишет Config и
	 * выставляет локальный Scale мешей (SurfaceMesh не трогает — его Scale
	 * это и есть радиус звезды).
	 */
	void SetShellScales(float SurfaceScale, float ChromosphereScale, float ProminenceScale, float CoronaScale, float GlowScale, float FlareScale);

	/** Вкл/выкл оптического пост-процесса: вес blendable 0.0 / 1.0. */
	void SetPostProcessEnabled(bool bEnabled);

	/** Legacy: пишет параметр только в Legacy-MID (4 оболочки + оптика-old). */
	void SetMaterialLegacyScalar(FName ParamName, float Value);
	/** Legacy: масштабы4 Legacy-оболочек. */
	void SetLegacyShellScales(float SurfaceScale, float ChromosphereScale, float ProminenceScale, float CoronaScale);
	/** Legacy: вкл/выкл отдельного PostProcessVolume со старой оптикой. */
	void SetLegacyPostProcessEnabled(bool bEnabled);

protected:
	UPROPERTY(Transient)
	UPROPERTY()
	UStaticMeshComponent* SurfaceMesh;

	UPROPERTY(Transient)
	UPROPERTY()
	UStaticMeshComponent* ChromosphereMesh;

	UPROPERTY(Transient)
	UPROPERTY()
	UStaticMeshComponent* ProminenceMesh;

	UPROPERTY(Transient)
	UPROPERTY()
	UStaticMeshComponent* CoronaMesh;

	UPROPERTY(Transient)
	UPROPERTY()
	UStaticMeshComponent* GlowMesh;

	UPROPERTY(Transient)
	UPROPERTY()
	UStaticMeshComponent* FlareMesh;

	UPROPERTY(Transient)
	UPROPERTY()
	UMaterialInstanceDynamic* SurfaceMID;

	UPROPERTY(Transient)
	UPROPERTY()
	UMaterialInstanceDynamic* ChromosphereMID;

	UPROPERTY(Transient)
	UPROPERTY()
	UMaterialInstanceDynamic* ProminenceMID;

	UPROPERTY(Transient)
	UPROPERTY()
	UMaterialInstanceDynamic* CoronaMID;

	UPROPERTY(Transient)
	UPROPERTY()
	UMaterialInstanceDynamic* OpticalMID;

	UPROPERTY(Transient)
	UPROPERTY()
	UMaterialInstanceDynamic* GlowMID;

	UPROPERTY(Transient)
	UPROPERTY()
	UMaterialInstanceDynamic* FlareMID;

	UPROPERTY(Transient)
	UPROPERTY()
	UMaterialInstanceDynamic* CMEMID;

	UPROPERTY(Transient)
	UPROPERTY()
	UMaterialInstanceDynamic* SolarWindMID;

	// ---- Legacy-звезда (Custom/*.ush):4 сферы + оптика-old, без физики ----
	UPROPERTY()
	UStaticMeshComponent* LegacySurfaceMesh;
	UPROPERTY()
	UStaticMeshComponent* LegacyChromosphereMesh;
	UPROPERTY()
	UStaticMeshComponent* LegacyProminenceMesh;
	UPROPERTY()
	UStaticMeshComponent* LegacyCoronaMesh;
	UPROPERTY()
	UMaterialInstanceDynamic* LegacySurfaceMID;
	UPROPERTY()
	UMaterialInstanceDynamic* LegacyChromosphereMID;
	UPROPERTY()
	UMaterialInstanceDynamic* LegacyProminenceMID;
	UPROPERTY()
	UMaterialInstanceDynamic* LegacyCoronaMID;
	UPROPERTY()
	UMaterialInstanceDynamic* LegacyOpticalMID;
	UPROPERTY()
	APostProcessVolume* LegacyPPVolume;

	UPROPERTY(Transient)
	UPointLightComponent* SunLight;

	UPROPERTY(Transient)
	UPROPERTY()
	APostProcessVolume* PPVolume;

private:
	UStaticMeshComponent* MakeShell(USceneComponent* Parent, const TCHAR* Name, float ShellScale);
	UMaterialInstanceDynamic* MakeMID(UMaterialInterface* BaseMaterial);
	void SetCameraParam(const FVector& CamLocation);

	FSunStarVisualConfig Config;
	bool bBuilt = false;
};
