#include "RocketActor.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "InputCoreTypes.h"
#include "Engine/Engine.h"

ARocketActor::ARocketActor()
{
    PrimaryActorTick.bCanEverTick = false; // обновляемся через PreSimulate в системе

    // Параллелепипед как корпус корабля
    UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh && MeshComponent)
    {
        MeshComponent->SetStaticMesh(CubeMesh);
        // Условные размеры (визуально)
        MeshComponent->SetWorldScale3D(FVector(5.0f, 2.0f, 2.0f)); // базовый куб 100 UU
    }

    // Камера позади/сверху
    RocketCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("RocketCamera"));
    RocketCamera->SetupAttachment(RootComponent);
    RocketCamera->SetRelativeLocation(FVector(-800.f, 0.f, 300.f));
    RocketCamera->SetRelativeRotation(FRotator(-10.f, 0.f, 0.f));
}

void ARocketActor::BeginPlay()
{
    Super::BeginPlay();

    // Старт игры с камеры ракеты
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        PC->SetViewTarget(this);
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());
    }
}

void ARocketActor::PollInput(bool& bFwd, bool& bBack, bool& bLeft, bool& bRight, bool& bUp, bool& bDown, bool& bRollL, bool& bRollR) const
{
    bFwd = bBack = bLeft = bRight = bUp = bDown = bRollL = bRollR = false;

    if (!bPlayerControlled || !bControlsEnabled) return;

    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        bFwd   = PC->IsInputKeyDown(EKeys::W);
        bBack  = PC->IsInputKeyDown(EKeys::S);
        bLeft  = PC->IsInputKeyDown(EKeys::A);
        bRight = PC->IsInputKeyDown(EKeys::D);
        bUp    = PC->IsInputKeyDown(EKeys::SpaceBar);
        bDown  = PC->IsInputKeyDown(EKeys::LeftControl) || PC->IsInputKeyDown(EKeys::RightControl);
        bRollL = PC->IsInputKeyDown(EKeys::Q);
        bRollR = PC->IsInputKeyDown(EKeys::E);
    }
}

void ARocketActor::PreSimulate(float DeltaTime, float MetersPerUU)
{
    // 1) Опрос ввода (клавиши)
    bool bFwd, bBack, bLeft, bRight, bUp, bDown, bRollL, bRollR;
    PollInput(bFwd, bBack, bLeft, bRight, bUp, bDown, bRollL, bRollR);

    // 2) Опрос мыши (yaw/pitch)
    float MouseX = 0.f, MouseY = 0.f;
    if (bPlayerControlled && bControlsEnabled)
    {
        if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
        {
            PC->GetInputMouseDelta(MouseX, MouseY); // пиксели за кадр
        }
    }

    // 3) Повороты: мышь yaw/pitch (локальные оси), Q/E — roll (локальная ось)
    const float YawDeltaDeg   = MouseX * MouseYawSensitivityDegPerPixel;   // «за кадр»
    const float PitchDeltaDeg = MouseY * MousePitchSensitivityDegPerPixel;

    if (bPlayerControlled && bControlsEnabled)
    {
        if (FMath::Abs(PitchDeltaDeg) > KINDA_SMALL_NUMBER)
        {
            AddActorLocalRotation(FRotator(PitchDeltaDeg, 0.f, 0.f));
        }
        if (FMath::Abs(YawDeltaDeg) > KINDA_SMALL_NUMBER)
        {
            AddActorLocalRotation(FRotator(0.f, YawDeltaDeg, 0.f));
        }

        float RollDeltaDeg = 0.f;
        if (bRollL) RollDeltaDeg -= RollRateDegPerSec * DeltaTime;
        if (bRollR) RollDeltaDeg += RollRateDegPerSec * DeltaTime;
        if (FMath::Abs(RollDeltaDeg) > KINDA_SMALL_NUMBER)
        {
            // Локальный ролл вокруг продольной (Forward)
            AddActorLocalRotation(FRotator(0.f, 0.f, RollDeltaDeg));
        }
    }

    // 4) Суммарная тяга в Ньютонах (локальные оси)
    double FxN = 0.0, FyN = 0.0, FzN = 0.0; // forward/right/up
    if (bFwd)   FxN += MainThrustN;
    if (bBack)  FxN -= MainThrustN;
    if (bRight) FyN += LateralThrustN;
    if (bLeft)  FyN -= LateralThrustN;
    if (bUp)    FzN += VerticalThrustN;
    if (bDown)  FzN -= VerticalThrustN;

    // 5) Вектор тяги в мировых координатах
    const FVector ForceWorldN =
        GetActorForwardVector() * FxN +
        GetActorRightVector()   * FyN +
        GetActorUpVector()      * FzN;

    // 6) Перевод в внешнее ускорение (UU/sec^2)
    FVector AccelUU = FVector::ZeroVector;
    if (BodyData.Mass > 0.0)
    {
        const FVector AccelMPS2 = ForceWorldN / BodyData.Mass; // м/с^2
        AccelUU = AccelMPS2 / MetersPerUU;                    // UU/с^2
    }
    ExternalAcceleration = AccelUU;

    // 7) Сохранить значения для дебага и вывести
    DbgFwd = bFwd; DbgBack = bBack; DbgLeft = bLeft; DbgRight = bRight; DbgUp = bUp; DbgDown = bDown; DbgRollL = bRollL; DbgRollR = bRollR;
    DbgMouseX = MouseX; DbgMouseY = MouseY;
    DbgForceWorldN = ForceWorldN;
    DbgExternalAccelUU = ExternalAcceleration;
    DbgSpeedMS = Velocity.Size() * MetersPerUU; // м/с

    DrawDebugInfo();
}

void ARocketActor::DrawDebugInfo() const
{
    if (!bShowDebug || !GEngine) return;

    const double Fx = DbgForceWorldN.X;
    const double Fy = DbgForceWorldN.Y;
    const double Fz = DbgForceWorldN.Z;
    const double Fmag = FMath::Sqrt(Fx*Fx + Fy*Fy + Fz*Fz);

    FString Buttons;
    Buttons += FString::Printf(TEXT("W:%d S:%d  A:%d D:%d  Space:%d Ctrl:%d  Q(rollL):%d E(rollR):%d\n"),
        DbgFwd?1:0, DbgBack?1:0, DbgLeft?1:0, DbgRight?1:0, DbgUp?1:0, DbgDown?1:0, DbgRollL?1:0, DbgRollR?1:0);

    FString Thrust;
    Thrust += FString::Printf(TEXT("Thrust N: [%.2e, %.2e, %.2e], |F|=%.2e N\n"), Fx, Fy, Fz, Fmag);
    Thrust += FString::Printf(TEXT("External Accel: %s UU/s^2\n"), *DbgExternalAccelUU.ToString());

    FString MouseStr = FString::Printf(TEXT("Mouse dX=%.2f dY=%.2f (deg/pix: yaw=%.3f, pitch=%.3f)\n"),
        DbgMouseX, DbgMouseY, MouseYawSensitivityDegPerPixel, MousePitchSensitivityDegPerPixel);

    FString State;
    State += FString::Printf(TEXT("Rocket: %s\n"), *BodyData.Name);
    State += FString::Printf(TEXT("Location: %s\n"), *GetActorLocation().ToString());
    State += FString::Printf(TEXT("Velocity: %s UU/s  |V|=%.3f UU/s  |V|=%.3f m/s\n"),
        *Velocity.ToString(), Velocity.Size(), DbgSpeedMS);

    FString Out = State + Buttons + MouseStr + Thrust;

    GEngine->AddOnScreenDebugMessage(
        (uint64)((PTRINT)this),
        0.0f,
        FColor::Green,
        Out
    );
}