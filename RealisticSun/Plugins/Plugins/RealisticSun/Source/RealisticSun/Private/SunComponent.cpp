#include "SunComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Math/UnrealMathUtility.h"
#include "Kismet/KismetMathLibrary.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"
#include "NiagaraFunctionLibrary.h"

USunComponent::USunComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickGroup = TG_PrePhysics;
    bTickInEditor = true;
    bAutoActivate = true;
}

// ============================================================
// Lifecycle
// ============================================================

void USunComponent::OnRegister()
{
    Super::OnRegister();

    // Создаём дочерние компоненты
    if (!PhotosphereMesh)
    {
        PhotosphereMesh = NewObject<UProceduralMeshComponent>(GetOwner(),
            UProceduralMeshComponent::StaticClass(),
            TEXT("PhotosphereMesh"));
        PhotosphereMesh->SetupAttachment(this);
        PhotosphereMesh->RegisterComponent();
        PhotosphereMesh->bUseAsyncCooking = true;
        PhotosphereMesh->SetCastShadow(false);
    }

    if (!CoronaMesh)
    {
        CoronaMesh = NewObject<UProceduralMeshComponent>(GetOwner(),
            UProceduralMeshComponent::StaticClass(),
            TEXT("CoronaMesh"));
        CoronaMesh->SetupAttachment(this);
        CoronaMesh->RegisterComponent();
        CoronaMesh->SetCastShadow(false);
    }

    if (!ChromosphereMesh)
    {
        ChromosphereMesh = NewObject<UProceduralMeshComponent>(GetOwner(),
            UProceduralMeshComponent::StaticClass(),
            TEXT("ChromosphereMesh"));
        ChromosphereMesh->SetupAttachment(this);
        ChromosphereMesh->RegisterComponent();
        ChromosphereMesh->SetCastShadow(false);
    }
}

void USunComponent::BeginPlay()
{
    Super::BeginPlay();

    // Генерация мешей
    GenerateSphereMesh(PhotosphereMesh, Config.Radius, 128, 64);
    GenerateSphereMesh(ChromosphereMesh, Config.Radius * 1.002f, 96, 48);
    GenerateCoronaMesh(Config.Radius * 1.01f, Config.Radius * Config.Corona.Size, 64, 32);

    // Инициализация материалов
    InitializeMaterials();

    // Инициализация начальных солнечных пятен
    GenerateSunspotsFromActivity(Config.ActivityLevel);

    UE_LOG(LogTemp, Log, TEXT("[RealisticSun] SunComponent initialized. Radius: %f, Temp: %f K"),
           Config.Radius, Config.Photosphere.Temperature);
}

void USunComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                   FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (bIsPaused)
        return;

    float ScaledDelta = DeltaTime * Config.TimeScale;
    AccumulatedTime += ScaledDelta;

    // Обновление всех подсистем
    UpdateRotation(ScaledDelta);
    UpdateSunspots(ScaledDelta);
    UpdateProminences(ScaledDelta);
    UpdateFlares(ScaledDelta);
    UpdateCMEs(ScaledDelta);
    UpdateSolarWind(ScaledDelta);

    // Передача параметров в шейдеры
    UpdateShaderParameters(ScaledDelta);
    PushParametersToMaterials();
}

void USunComponent::OnUnregister()
{
    Sunspots.Empty();
    Prominences.Empty();
    ActiveFlares.Empty();
    ActiveCMEs.Empty();

    Super::OnUnregister();
}

// ============================================================
// Генерация мешей
// ============================================================

void USunComponent::GenerateSphereMesh(UProceduralMeshComponent* MeshComp,
                                        float Radius, int32 Segments, int32 Rings)
{
    if (!MeshComp) return;

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> VertexColors;
    TArray<FProcMeshTangent> Tangents;

    int32 NumVerts = (Segments + 1) * (Rings + 1);
    Vertices.Reserve(NumVerts);
    Normals.Reserve(NumVerts);
    UVs.Reserve(NumVerts);
    VertexColors.Reserve(NumVerts);
    Tangents.Reserve(NumVerts);

    // Генерация вершин
    for (int32 Ring = 0; Ring <= Rings; ++Ring)
    {
        float Phi = PI * (float)Ring / (float)Rings; // 0 to PI
        float SinPhi = FMath::Sin(Phi);
        float CosPhi = FMath::Cos(Phi);

        for (int32 Seg = 0; Seg <= Segments; ++Seg)
        {
            float Theta = 2.0f * PI * (float)Seg / (float)Segments; // 0 to 2PI
            float SinTheta = FMath::Sin(Theta);
            float CosTheta = FMath::Cos(Theta);

            FVector Normal(SinPhi * CosTheta, SinPhi * SinTheta, CosPhi);
            FVector Position = Normal * Radius;

            Vertices.Add(Position);
            Normals.Add(Normal);
            UVs.Add(FVector2D((float)Seg / (float)Segments, (float)Ring / (float)Rings));
            VertexColors.Add(FLinearColor::White);

            // Tangent (вдоль долготы)
            FVector TangentDir(-SinTheta, CosTheta, 0.0f);
            Tangents.Add(FProcMeshTangent(TangentDir, false));
        }
    }

    // Генерация треугольников
    int32 NumTris = Segments * Rings * 6;
    Triangles.Reserve(NumTris);

    for (int32 Ring = 0; Ring < Rings; ++Ring)
    {
        for (int32 Seg = 0; Seg < Segments; ++Seg)
        {
            int32 Current = Ring * (Segments + 1) + Seg;
            int32 Next = Current + Segments + 1;

            // Первый треугольник
            Triangles.Add(Current);
            Triangles.Add(Next + 1);
            Triangles.Add(Next);

            // Второй треугольник
            Triangles.Add(Current);
            Triangles.Add(Current + 1);
            Triangles.Add(Next + 1);
        }
    }

    MeshComp->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals,
                                              UVs, VertexColors, Tangents, true);
}

void USunComponent::GenerateCoronaMesh(float InnerRadius, float OuterRadius,
                                        int32 Segments, int32 Rings)
{
    // Корона — двусторонняя полупрозрачная сфера
    // Используем ту же логику, но с большим радиусом
    GenerateSphereMesh(CoronaMesh, OuterRadius, Segments, Rings);
}

// ============================================================
// Материалы
// ============================================================

void USunComponent::InitializeMaterials()
{
    // Загрузка базовых материалов (должны быть созданы в Content)
    // Альтернативно — создаём программно через MPC (Material Parameter Collection)

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> PhotosphereMat(
        TEXT("/RealisticSun/Materials/M_SunPhotosphere"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> CoronaMat(
        TEXT("/RealisticSun/Materials/M_SunCorona"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> ChromosphereMat(
        TEXT("/RealisticSun/Materials/M_SunChromosphere"));

    if (PhotosphereMat.Succeeded())
    {
        PhotosphereMID = UMaterialInstanceDynamic::Create(
            PhotosphereMat.Object, this, TEXT("PhotosphereMID"));
        PhotosphereMesh->SetMaterial(0, PhotosphereMID);
    }

    if (CoronaMat.Succeeded())
    {
        CoronaMID = UMaterialInstanceDynamic::Create(
            CoronaMat.Object, this, TEXT("CoronaMID"));
        CoronaMesh->SetMaterial(0, CoronaMID);
    }

    if (ChromosphereMat.Succeeded())
    {
        ChromosphereMID = UMaterialInstanceDynamic::Create(
            ChromosphereMat.Object, this, TEXT("ChromosphereMID"));
        ChromosphereMesh->SetMaterial(0, ChromosphereMID);
    }
}

// ============================================================
// Обновление параметров шейдера
// ============================================================

void USunComponent::UpdateShaderParameters(float DeltaTime)
{
    // Заполнение uniform buffer
    // (передаётся через Material Parameter Collection или MID)
}

void USunComponent::PushParametersToMaterials()
{
    if (!PhotosphereMID) return;

    // === Фотосфера ===
    PhotosphereMID->SetScalarParameterValue(TEXT("Temperature"), Config.Photosphere.Temperature);
    PhotosphereMID->SetScalarParameterValue(TEXT("GranulationIntensity"), Config.Photosphere.GranulationIntensity);
    PhotosphereMID->SetScalarParameterValue(TEXT("GranulationScale"), Config.Photosphere.GranulationScale);
    PhotosphereMID->SetScalarParameterValue(TEXT("ConvectionSpeed"), Config.Photosphere.ConvectionSpeed);
    PhotosphereMID->SetScalarParameterValue(TEXT("LimbDarkeningCoeff"), Config.Photosphere.LimbDarkeningCoeff);
    PhotosphereMID->SetScalarParameterValue(TEXT("FaculaeIntensity"), Config.Photosphere.FaculaeIntensity);
    PhotosphereMID->SetScalarParameterValue(TEXT("EmissiveIntensity"), Config.Photosphere.EmissiveIntensity);
    PhotosphereMID->SetScalarParameterValue(TEXT("Time"), AccumulatedTime);
    PhotosphereMID->SetScalarParameterValue(TEXT("RotationAngle"), CurrentRotationAngle);
    PhotosphereMID->SetScalarParameterValue(TEXT("ActivityLevel"), Config.ActivityLevel);

    // Цвет поверхности из температуры
    FLinearColor SurfaceColor = TemperatureToColor(Config.Photosphere.Temperature);
    PhotosphereMID->SetVectorParameterValue(TEXT("SurfaceColor"), SurfaceColor);

    // Солнечные пятна — передаём через массив Vector параметров
    PhotosphereMID->SetScalarParameterValue(TEXT("SunspotCount"), (float)Sunspots.Num());
    for (int32 i = 0; i < FMath::Min(Sunspots.Num(), 16); ++i)
    {
        FString ParamPos = FString::Printf(TEXT("SunspotPos_%d"), i);
        FString ParamData = FString::Printf(TEXT("SunspotData_%d"), i);

        FLinearColor PosVec(
            Sunspots[i].SphericalPosition.X,
            Sunspots[i].SphericalPosition.Y,
            Sunspots[i].UmbraRadius,
            Sunspots[i].PenumbraRadius
        );
        FLinearColor DataVec(
            Sunspots[i].UmbraTemperature,
            Sunspots[i].MagneticFieldStrength,
            Sunspots[i].CurrentAge / FMath::Max(Sunspots[i].Lifetime, 0.001f),
            Sunspots[i].bIsActive ? 1.0f : 0.0f
        );

        PhotosphereMID->SetVectorParameterValue(FName(*ParamPos), PosVec);
        PhotosphereMID->SetVectorParameterValue(FName(*ParamData), DataVec);
    }

    // === Корона ===
    if (CoronaMID)
    {
        CoronaMID->SetScalarParameterValue(TEXT("CoronaIntensity"), Config.Corona.Intensity);
        CoronaMID->SetScalarParameterValue(TEXT("CoronaSize"), Config.Corona.Size);
        CoronaMID->SetScalarParameterValue(TEXT("CoronaTemperature"), Config.Corona.Temperature);
        CoronaMID->SetScalarParameterValue(TEXT("StreamerCount"), (float)Config.Corona.StreamerCount);
        CoronaMID->SetScalarParameterValue(TEXT("StreamerLength"), Config.Corona.StreamerLength);
        CoronaMID->SetScalarParameterValue(TEXT("Time"), AccumulatedTime);
        CoronaMID->SetScalarParameterValue(TEXT("ActivityLevel"), Config.ActivityLevel);

        FLinearColor CoronaColor = TemperatureToColor(Config.Corona.Temperature);
        CoronaMID->SetVectorParameterValue(TEXT("CoronaColor"), CoronaColor);

        // Протуберанцы
        CoronaMID->SetScalarParameterValue(TEXT("ProminenceCount"), (float)Prominences.Num());
        for (int32 i = 0; i < FMath::Min(Prominences.Num(), 8); ++i)
        {
            FString ParamName = FString::Printf(TEXT("Prominence_%d"), i);
            FLinearColor PromVec(
                Prominences[i].LimbAngle,
                Prominences[i].Height,
                Prominences[i].BaseWidth,
                (float)Prominences[i].Type
            );
            CoronaMID->SetVectorParameterValue(FName(*ParamName), PromVec);

            FString AnimName = FString::Printf(TEXT("ProminenceAnim_%d"), i);
            FLinearColor AnimVec(
                Prominences[i].CurrentPhase,
                Prominences[i].AnimationSpeed,
                Prominences[i].Temperature,
                Prominences[i].bIsActive ? 1.0f : 0.0f
            );
            CoronaMID->SetVectorParameterValue(FName(*AnimName), AnimVec);
        }

        // Вспышки
        CoronaMID->SetScalarParameterValue(TEXT("FlareCount"), (float)ActiveFlares.Num());
        for (int32 i = 0; i < FMath::Min(ActiveFlares.Num(), 4); ++i)
        {
            FString ParamName = FString::Printf(TEXT("Flare_%d"), i);
            float Progress = ActiveFlares[i].ElapsedTime / FMath::Max(ActiveFlares[i].Duration, 0.001f);
            float IntensityMult = (ActiveFlares[i].FlareClass == 0) ? 1.0f :
                                  (ActiveFlares[i].FlareClass == 1) ? 10.0f : 100.0f;
            FLinearColor FlareVec(
                ActiveFlares[i].Position.X,
                ActiveFlares[i].Position.Y,
                ActiveFlares[i].Intensity * IntensityMult,
                Progress
            );
            CoronaMID->SetVectorParameterValue(FName(*ParamName), FlareVec);
        }
    }

    // === Хромосфера ===
    if (ChromosphereMID)
    {
        ChromosphereMID->SetScalarParameterValue(TEXT("Time"), AccumulatedTime);
        ChromosphereMID->SetScalarParameterValue(TEXT("Temperature"), 10000.0f); // Хромосфера ~10000K
        ChromosphereMID->SetVectorParameterValue(TEXT("ChromoColor"),
            FLinearColor(1.0f, 0.1f, 0.05f, 0.3f));
    }
}

// ============================================================
// Подсистемы обновления
// ============================================================

void USunComponent::UpdateRotation(float DeltaTime)
{
    if (Config.RotationPeriod > 0.0f)
    {
        float AngularVelocity = (2.0f * PI) / Config.RotationPeriod;
        CurrentRotationAngle += AngularVelocity * DeltaTime;
        CurrentRotationAngle = FMath::Fmod(CurrentRotationAngle, 2.0f * PI);
    }
}

void USunComponent::UpdateSunspots(float DeltaTime)
{
    for (int32 i = Sunspots.Num() - 1; i >= 0; --i)
    {
        Sunspots[i].CurrentAge += DeltaTime;

        // Дифференциальное вращение: пятна ближе к экватору движутся быстрее
        if (Config.bDifferentialRotation)
        {
            float Lat = FMath::Abs(Sunspots[i].SphericalPosition.X);
            float DiffFactor = 1.0f - Config.DifferentialRotationFactor * FMath::Sin(Lat) * FMath::Sin(Lat);
            float RotSpeed = (2.0f * PI) / Config.RotationPeriod * DiffFactor;
            Sunspots[i].SphericalPosition.Y += RotSpeed * DeltaTime;
        }

        // Время жизни
        if (Sunspots[i].CurrentAge >= Sunspots[i].Lifetime)
        {
            Sunspots[i].bIsActive = false;
            OnSunspotDestroyed.Broadcast(i);
            Sunspots.RemoveAt(i);
        }
    }
}

void USunComponent::UpdateProminences(float DeltaTime)
{
    for (int32 i = Prominences.Num() - 1; i >= 0; --i)
    {
        Prominences[i].CurrentPhase += Prominences[i].AnimationSpeed * DeltaTime;

        // Извергающийся протуберанец — конечное время жизни
        if (Prominences[i].Type == 2 && Prominences[i].CurrentPhase > PI)
        {
            Prominences[i].bIsActive = false;
            Prominences.RemoveAt(i);
        }
    }
}

void USunComponent::UpdateFlares(float DeltaTime)
{
    for (int32 i = ActiveFlares.Num() - 1; i >= 0; --i)
    {
        ActiveFlares[i].ElapsedTime += DeltaTime;
        if (ActiveFlares[i].ElapsedTime >= ActiveFlares[i].Duration)
        {
            ActiveFlares[i].bIsActive = false;
            ActiveFlares.RemoveAt(i);
        }
    }
}

void USunComponent::UpdateCMEs(float DeltaTime)
{
    for (int32 i = ActiveCMEs.Num() - 1; i >= 0; --i)
    {
        ActiveCMEs[i].ElapsedTime += DeltaTime;

        // CME расширяется и затухает
        float MaxLifetime = 15.0f; // секунд
        if (ActiveCMEs[i].ElapsedTime >= MaxLifetime)
        {
            ActiveCMEs[i].bIsActive = false;
            ActiveCMEs.RemoveAt(i);
        }
    }

    // Обновляем Niagara систему CME
    if (CMENiagara && ActiveCMEs.Num() > 0)
    {
        const FSunCMEEvent& LatestCME = ActiveCMEs.Last();
        CMENiagara->SetVariableVec3(TEXT("CMEDirection"), LatestCME.Direction);
        CMENiagara->SetVariableFloat(TEXT("CMESpeed"), LatestCME.Speed);
        CMENiagara->SetVariableFloat(TEXT("CMEWidth"), LatestCME.AngularWidth);
        CMENiagara->SetVariableFloat(TEXT("CMEProgress"),
            LatestCME.ElapsedTime / 15.0f);
    }
}

void USunComponent::UpdateSolarWind(float DeltaTime)
{
    if (!Config.SolarWind.bEnabled || !SolarWindNiagara)
        return;

    SolarWindNiagara->SetVariableFloat(TEXT("WindSpeed"), Config.SolarWind.Speed);
    SolarWindNiagara->SetVariableFloat(TEXT("WindDensity"), Config.SolarWind.Density);
    SolarWindNiagara->SetVariableFloat(TEXT("MaxDistance"), Config.SolarWind.MaxDistance);
    SolarWindNiagara->SetVariableInt(TEXT("ParticleCount"), Config.SolarWind.ParticleCount);
}

// ============================================================
// API Implementations
// ============================================================

void USunComponent::SetSurfaceTemperature(float TemperatureKelvin)
{
    Config.Photosphere.Temperature = FMath::Clamp(TemperatureKelvin, 2500.0f, 50000.0f);
}

void USunComponent::SetGranulationIntensity(float Intensity)
{
    Config.Photosphere.GranulationIntensity = FMath::Clamp(Intensity, 0.0f, 2.0f);
}

void USunComponent::SetGranulationScale(float Scale)
{
    Config.Photosphere.GranulationScale = FMath::Clamp(Scale, 10.0f, 200.0f);
}

void USunComponent::SetLimbDarkening(float Coefficient)
{
    Config.Photosphere.LimbDarkeningCoeff = FMath::Clamp(Coefficient, 0.0f, 2.0f);
}

void USunComponent::SetEmissiveIntensity(float Intensity)
{
    Config.Photosphere.EmissiveIntensity = FMath::Clamp(Intensity, 1.0f, 100.0f);
}

int32 USunComponent::AddSunspot(const FSunspot& Sunspot)
{
    if (Sunspots.Num() >= 16)
    {
        UE_LOG(LogTemp, Warning, TEXT("[RealisticSun] Maximum sunspot count (16) reached."));
        return -1;
    }

    int32 Index = Sunspots.Add(Sunspot);
    OnSunspotCreated.Broadcast(Index, Sunspot);
    return Index;
}

void USunComponent::RemoveSunspot(int32 Index)
{
    if (Sunspots.IsValidIndex(Index))
    {
        OnSunspotDestroyed.Broadcast(Index);
        Sunspots.RemoveAt(Index);
    }
}

void USunComponent::ClearAllSunspots()
{
    Sunspots.Empty();
}

void USunComponent::GenerateSunspotsFromActivity(float Activity, int32 MaxSpots)
{
    ClearAllSunspots();

    // Количество пятен коррелирует с активностью
    int32 SpotCount = FMath::RoundToInt(Activity * MaxSpots);

    for (int32 i = 0; i < SpotCount; ++i)
    {
        FSunspot Spot;
        Spot.SphericalPosition = GenerateRandomSunspotPosition();
        Spot.UmbraRadius = FMath::FRandRange(0.005f, 0.05f);
        Spot.PenumbraRadius = Spot.UmbraRadius * FMath::FRandRange(2.0f, 3.5f);
        Spot.UmbraTemperature = FMath::FRandRange(3200.0f, 4200.0f);
        Spot.MagneticFieldStrength = FMath::FRandRange(1500.0f, 5000.0f);
        Spot.Lifetime = FMath::FRandRange(30.0f, 300.0f);
        Spot.CurrentAge = FMath::FRandRange(0.0f, Spot.Lifetime * 0.5f);

        AddSunspot(Spot);
    }
}

FVector2D USunComponent::GenerateRandomSunspotPosition() const
{
    // Реальные пятна появляются в зонах активности: ±5° до ±35° широты
    float Latitude = FMath::FRandRange(5.0f, 35.0f);
    if (FMath::RandBool()) Latitude = -Latitude;
    Latitude = FMath::DegreesToRadians(Latitude);

    float Longitude = FMath::FRandRange(0.0f, 2.0f * PI);

    return FVector2D(Latitude, Longitude);
}

void USunComponent::SetCoronaParameters(const FCoronaParameters& Params)
{
    Config.Corona = Params;
}

void USunComponent::SetCoronaIntensity(float Intensity)
{
    Config.Corona.Intensity = FMath::Clamp(Intensity, 0.0f, 10.0f);
}

void USunComponent::SetCoronaSize(float Size)
{
    Config.Corona.Size = FMath::Clamp(Size, 1.0f, 5.0f);
    // Перестроить меш короны
    GenerateCoronaMesh(Config.Radius * 1.01f,
                       Config.Radius * Config.Corona.Size, 64, 32);
}

int32 USunComponent::AddProminence(const FSunProminence& Prominence)
{
    if (Prominences.Num() >= 8)
    {
        UE_LOG(LogTemp, Warning, TEXT("[RealisticSun] Maximum prominence count (8) reached."));
        return -1;
    }
    return Prominences.Add(Prominence);
}

void USunComponent::RemoveProminence(int32 Index)
{
    if (Prominences.IsValidIndex(Index))
    {
        Prominences.RemoveAt(Index);
    }
}

void USunComponent::ClearAllProminences()
{
    Prominences.Empty();
}

void USunComponent::TriggerFlare(const FSunFlareEvent& FlareEvent)
{
    if (ActiveFlares.Num() >= 4)
    {
        // Удаляем самую старую
        ActiveFlares.RemoveAt(0);
    }

    FSunFlareEvent NewFlare = FlareEvent;
    NewFlare.bIsActive = true;
    NewFlare.ElapsedTime = 0.0f;
    ActiveFlares.Add(NewFlare);

    OnSolarFlare.Broadcast(NewFlare);

    UE_LOG(LogTemp, Log, TEXT("[RealisticSun] Solar flare triggered! Class: %s%.1f"),
           (NewFlare.FlareClass == 0) ? TEXT("C") :
           (NewFlare.FlareClass == 1) ? TEXT("M") : TEXT("X"),
           NewFlare.Intensity);
}

void USunComponent::TriggerRandomFlare(uint8 FlareClass)
{
    FSunFlareEvent Flare;
    Flare.Position = FVector2D(
        FMath::FRandRange(-0.5f, 0.5f),
        FMath::FRandRange(-0.5f, 0.5f)
    );
    Flare.FlareClass = FlareClass;
    Flare.Intensity = FMath::FRandRange(1.0f, 9.9f);
    Flare.Duration = FMath::FRandRange(2.0f, 10.0f);

    TriggerFlare(Flare);
}

void USunComponent::TriggerCME(const FSunCMEEvent& CMEEvent)
{
    FSunCMEEvent NewCME = CMEEvent;
    NewCME.bIsActive = true;
    NewCME.ElapsedTime = 0.0f;
    ActiveCMEs.Add(NewCME);

    OnCME.Broadcast(NewCME);

    // Активируем Niagara CME
    if (CMENiagara)
    {
        CMENiagara->Activate(true);
    }

    UE_LOG(LogTemp, Log, TEXT("[RealisticSun] CME triggered! Speed: %.0f km/s, Width: %.0f deg"),
           NewCME.Speed, NewCME.AngularWidth);
}

void USunComponent::TriggerCMEInDirection(FVector Direction, float Speed, float AngularWidth)
{
    FSunCMEEvent CME;
    CME.Direction = Direction.GetSafeNormal();
    CME.Speed = Speed;
    CME.AngularWidth = AngularWidth;
    CME.Mass = 1.0f;
    CME.ParticleCount = 5000;

    TriggerCME(CME);
}

void USunComponent::SetSolarWindParameters(const FSolarWindParameters& Params)
{
    Config.SolarWind = Params;
}

void USunComponent::SetSolarWindEnabled(bool bEnabled)
{
    Config.SolarWind.bEnabled = bEnabled;

    if (SolarWindNiagara)
    {
        if (bEnabled)
            SolarWindNiagara->Activate();
        else
            SolarWindNiagara->Deactivate();
    }
}

void USunComponent::SetActivityLevel(float Level)
{
    float OldLevel = Config.ActivityLevel;
    Config.ActivityLevel = FMath::Clamp(Level, 0.0f, 1.0f);

    if (!FMath::IsNearlyEqual(OldLevel, Config.ActivityLevel, 0.01f))
    {
        OnActivityChanged.Broadcast(Config.ActivityLevel);
    }
}

void USunComponent::SetActivityPhase(ESunActivityPhase Phase)
{
    Config.ActivityPhase = Phase;

    switch (Phase)
    {
    case ESunActivityPhase::SolarMinimum:
        SetActivityLevel(0.1f);
        break;
    case ESunActivityPhase::Rising:
        SetActivityLevel(0.4f);
        break;
    case ESunActivityPhase::SolarMaximum:
        SetActivityLevel(0.9f);
        break;
    case ESunActivityPhase::Declining:
        SetActivityLevel(0.5f);
        break;
    default:
        break;
    }
}

void USunComponent::SetSpectralClass(ESunSpectralClass SpectralClass)
{
    Config.SpectralClass = SpectralClass;

    // Автоматическая настройка температуры по классу
    switch (SpectralClass)
    {
    case ESunSpectralClass::O_BlueSupergiant:
        Config.Photosphere.Temperature = 40000.0f;
        Config.Photosphere.EmissiveIntensity = 80.0f;
        Config.Corona.Intensity = 3.0f;
        break;
    case ESunSpectralClass::B_BlueGiant:
        Config.Photosphere.Temperature = 20000.0f;
        Config.Photosphere.EmissiveIntensity = 50.0f;
        Config.Corona.Intensity = 2.5f;
        break;
    case ESunSpectralClass::A_White:
        Config.Photosphere.Temperature = 9000.0f;
        Config.Photosphere.EmissiveIntensity = 30.0f;
        Config.Corona.Intensity = 2.0f;
        break;
    case ESunSpectralClass::F_YellowWhite:
        Config.Photosphere.Temperature = 7000.0f;
        Config.Photosphere.EmissiveIntensity = 25.0f;
        Config.Corona.Intensity = 1.8f;
        break;
    case ESunSpectralClass::G_Yellow:
        Config.Photosphere.Temperature = 5778.0f;
        Config.Photosphere.EmissiveIntensity = 20.0f;
        Config.Corona.Intensity = 1.5f;
        break;
    case ESunSpectralClass::K_Orange:
        Config.Photosphere.Temperature = 4500.0f;
        Config.Photosphere.EmissiveIntensity = 15.0f;
        Config.Corona.Intensity = 1.0f;
        break;
    case ESunSpectralClass::M_RedDwarf:
        Config.Photosphere.Temperature = 3200.0f;
        Config.Photosphere.EmissiveIntensity = 10.0f;
        Config.Corona.Intensity = 0.5f;
        break;
    }
}

void USunComponent::SetRadius(float NewRadius)
{
    Config.Radius = FMath::Clamp(NewRadius, 100.0f, 100000.0f);

    // Перестроить все меши
    GenerateSphereMesh(PhotosphereMesh, Config.Radius, 128, 64);
    GenerateSphereMesh(ChromosphereMesh, Config.Radius * 1.002f, 96, 48);
    GenerateCoronaMesh(Config.Radius * 1.01f,
                       Config.Radius * Config.Corona.Size, 64, 32);
}

void USunComponent::SetTimeScale(float Scale)
{
    Config.TimeScale = FMath::Clamp(Scale, 0.01f, 100.0f);
}

void USunComponent::SetPaused(bool bPause)
{
    bIsPaused = bPause;
}

void USunComponent::ResetToDefaults()
{
    Config = FSunConfiguration();
    ClearAllSunspots();
    ClearAllProminences();
    ActiveFlares.Empty();
    ActiveCMEs.Empty();
    AccumulatedTime = 0.0f;
    CurrentRotationAngle = 0.0f;

    GenerateSunspotsFromActivity(Config.ActivityLevel);
}

void USunComponent::ApplyPreset(ESunSpectralClass Preset)
{
    SetSpectralClass(Preset);
    GenerateSunspotsFromActivity(Config.ActivityLevel);
}

void USunComponent::SetConfiguration(const FSunConfiguration& NewConfig)
{
    Config = NewConfig;
    SetRadius(Config.Radius);
    GenerateSunspotsFromActivity(Config.ActivityLevel);
}

// ============================================================
// Утилиты
// ============================================================

FLinearColor USunComponent::TemperatureToColor(float TemperatureK) const
{
    // Алгоритм Planckian locus (CIE 1931) для blackbody radiation
    // Упрощённая аппроксимация Tanner Helland

    float Temp = TemperatureK / 100.0f;
    float R, G, B;

    // Red
    if (Temp <= 66.0f)
    {
        R = 255.0f;
    }
    else
    {
        R = Temp - 60.0f;
        R = 329.698727446f * FMath::Pow(R, -0.1332047592f);
        R = FMath::Clamp(R, 0.0f, 255.0f);
    }

    // Green
    if (Temp <= 66.0f)
    {
        G = Temp;
        G = 99.4708025861f * FMath::Loge(G) - 161.1195681661f;
        G = FMath::Clamp(G, 0.0f, 255.0f);
    }
    else
    {
        G = Temp - 60.0f;
        G = 288.1221695283f * FMath::Pow(G, -0.0755148492f);
        G = FMath::Clamp(G, 0.0f, 255.0f);
    }

    // Blue
    if (Temp >= 66.0f)
    {
        B = 255.0f;
    }
    else if (Temp <= 19.0f)
    {
        B = 0.0f;
    }
    else
    {
        B = Temp - 10.0f;
        B = 138.5177312231f * FMath::Loge(B) - 305.0447927307f;
        B = FMath::Clamp(B, 0.0f, 255.0f);
    }

    return FLinearColor(R / 255.0f, G / 255.0f, B / 255.0f, 1.0f);
}
