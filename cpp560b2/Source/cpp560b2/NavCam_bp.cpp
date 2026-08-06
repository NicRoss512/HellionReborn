#include "NavCam_bp.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "InputModifiers.h"

#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Engine/Engine.h"

ANavCam_bp::ANavCam_bp()
{
    PrimaryActorTick.bCanEverTick = true;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    RootComponent = Camera;

    bUseControllerRotationYaw   = true;
    bUseControllerRotationPitch = true;
    bUseControllerRotationRoll  = false;
}

void ANavCam_bp::BeginPlay()
{
    Super::BeginPlay();

    // Контекст добавляем только при Possess
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        PC->bShowMouseCursor = true;
    }
}

void ANavCam_bp::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);

    EnsureInputAssets();
    ApplyMappingContext(true);

    if (APlayerController* PC = Cast<APlayerController>(NewController))
    {
        PC->bShowMouseCursor = true;
        FInputModeGameAndUI IM;
        PC->SetInputMode(IM);
        EnableInput(PC);
    }
}

void ANavCam_bp::UnPossessed()
{
    ApplyMappingContext(false);
    Super::UnPossessed();
}

void ANavCam_bp::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    ApplyMappingContext(false);
    Super::EndPlay(EndPlayReason);
}

void ANavCam_bp::ApplyMappingContext(bool bAdd)
{
    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC) return;

    if (ULocalPlayer* LP = PC->GetLocalPlayer())
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LP))
        {
            if (NavCam_bpMappingContext)
            {
                if (bAdd)  Subsystem->AddMappingContext(NavCam_bpMappingContext, MappingPriority);
                else       Subsystem->RemoveMappingContext(NavCam_bpMappingContext);
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("NavCam_bp: MappingContext is null!"));
            }
        }
    }
}

void ANavCam_bp::EnsureInputAssets()
{
    // Если всё задано в BP — ничего не делаем
    if (NavCam_bpMappingContext &&
        MoveForwardAction && MoveRightAction && LookYawAction &&
        LookPitchAction && UpDownAction && ActivateAction && SpeedChangeAction)
    {
        return;
    }

    // Создаём экшены при необходимости
    auto EnsureAxis = [&](UInputAction*& Act)
    {
        if (!Act) { Act = NewObject<UInputAction>(this); Act->ValueType = EInputActionValueType::Axis1D; }
    };
    auto EnsureBool = [&](UInputAction*& Act)
    {
        if (!Act) { Act = NewObject<UInputAction>(this); Act->ValueType = EInputActionValueType::Boolean; }
    };

    EnsureAxis(MoveForwardAction);
    EnsureAxis(MoveRightAction);
    EnsureAxis(LookYawAction);
    EnsureAxis(LookPitchAction);
    EnsureAxis(UpDownAction);
    EnsureBool(ActivateAction);
    EnsureAxis(SpeedChangeAction);

    if (!NavCam_bpMappingContext)
        NavCam_bpMappingContext = NewObject<UInputMappingContext>(this);

    auto MapAxis = [&](UInputAction* Action, const FKey& Key, float Scale)
    {
        FEnhancedActionKeyMapping& M = NavCam_bpMappingContext->MapKey(Action, Key);
        UInputModifierScalar* S = NewObject<UInputModifierScalar>(this);
        S->Scalar = FVector(Scale, 0.f, 0.f);
        M.Modifiers.Add(S);
    };

    // Движение: W/S, A/D, E/Q
    MapAxis(MoveForwardAction, EKeys::W, +1.f);
    MapAxis(MoveForwardAction, EKeys::S, -1.f);

    MapAxis(MoveRightAction,   EKeys::D, +1.f);
    MapAxis(MoveRightAction,   EKeys::A, -1.f);

    MapAxis(UpDownAction,      EKeys::E, +1.f);
    MapAxis(UpDownAction,      EKeys::Q, -1.f);

    // Взгляд: мышь
    MapAxis(LookYawAction,     EKeys::MouseX, +1.f);
    MapAxis(LookPitchAction,   EKeys::MouseY, -1.f);

    // Активация нав-режима (зажатие ПКМ)
    NavCam_bpMappingContext->MapKey(ActivateAction, EKeys::RightMouseButton);

    // Скорость: колесо мыши
    MapAxis(SpeedChangeAction, EKeys::MouseWheelAxis, +1.f);

    UE_LOG(LogTemp, Warning, TEXT("NavCam_bp: Built runtime input assets (fallback)."));
}

void ANavCam_bp::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    EnsureInputAssets();

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveForwardAction)
        {
            EIC->BindAction(MoveForwardAction, ETriggerEvent::Triggered, this, &ANavCam_bp::MoveForward);
            EIC->BindAction(MoveForwardAction, ETriggerEvent::Completed, this, &ANavCam_bp::StopMoveForward);
        }
        if (MoveRightAction)
        {
            EIC->BindAction(MoveRightAction, ETriggerEvent::Triggered, this, &ANavCam_bp::MoveRight);
            EIC->BindAction(MoveRightAction, ETriggerEvent::Completed, this, &ANavCam_bp::StopMoveRight);
        }
        if (UpDownAction)
        {
            EIC->BindAction(UpDownAction, ETriggerEvent::Triggered, this, &ANavCam_bp::UpDown);
            EIC->BindAction(UpDownAction, ETriggerEvent::Completed, this, &ANavCam_bp::StopUpDown);
        }
        if (LookYawAction)
            EIC->BindAction(LookYawAction, ETriggerEvent::Triggered, this, &ANavCam_bp::LookYaw);
        if (LookPitchAction)
            EIC->BindAction(LookPitchAction, ETriggerEvent::Triggered, this, &ANavCam_bp::LookPitch);

        if (SpeedChangeAction)
            EIC->BindAction(SpeedChangeAction, ETriggerEvent::Triggered, this, &ANavCam_bp::SpeedChange);

        if (ActivateAction)
        {
            EIC->BindAction(ActivateAction, ETriggerEvent::Started,   this, &ANavCam_bp::ActivateNav);
            EIC->BindAction(ActivateAction, ETriggerEvent::Completed, this, &ANavCam_bp::ActivateNav);
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("NavCam_bp: PlayerInputComponent is not EnhancedInputComponent!"));
    }
}

void ANavCam_bp::SetNavActive(bool bActive)
{
    bIsNavActive = bActive;

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (bIsNavActive)
        {
            FInputModeGameOnly IM;
            PC->SetInputMode(IM);
            PC->bShowMouseCursor = false;
        }
        else
        {
            FInputModeGameAndUI IM;
            PC->SetInputMode(IM);
            PC->bShowMouseCursor = true;
        }

        if (bIsNavActive) EnableInput(PC);
        else              DisableInput(PC);
    }

    if (!bIsNavActive)
    {
        MoveForwardInput = 0.0;
        MoveRightInput   = 0.0;
        UpDownInput      = 0.0;
        CurrentVelocity  = FVector::ZeroVector;
    }
}

void ANavCam_bp::SetMetersPerUU(double InMetersPerUU)
{
    MetersPerUU = InMetersPerUU;
}

void ANavCam_bp::MoveForward(const FInputActionValue& Value)
{
    if (bIsNavActive) MoveForwardInput = (double)Value.Get<float>();
}
void ANavCam_bp::StopMoveForward(const FInputActionValue&)
{
    MoveForwardInput = 0.0;
}

void ANavCam_bp::MoveRight(const FInputActionValue& Value)
{
    if (bIsNavActive) MoveRightInput = (double)Value.Get<float>();
}
void ANavCam_bp::StopMoveRight(const FInputActionValue&)
{
    MoveRightInput = 0.0;
}

void ANavCam_bp::UpDown(const FInputActionValue& Value)
{
    if (bIsNavActive) UpDownInput = (double)Value.Get<float>();
}
void ANavCam_bp::StopUpDown(const FInputActionValue&)
{
    UpDownInput = 0.0;
}

void ANavCam_bp::LookYaw(const FInputActionValue& Value)
{
    if (bIsNavActive) AddControllerYawInput(Value.Get<float>() * (float)LookSpeed);
}

void ANavCam_bp::LookPitch(const FInputActionValue& Value)
{
    if (bIsNavActive) AddControllerPitchInput(Value.Get<float>() * (float)LookSpeed);
}

void ANavCam_bp::ActivateNav(const FInputActionValue& Value)
{
    const bool bPressed = Value.Get<bool>();
    SetNavActive(bPressed);
}

void ANavCam_bp::SpeedChange(const FInputActionValue& Value)
{
    const double Scroll = (double)Value.Get<float>();
    if (Scroll > 0) MoveSpeed *= 1.2;
    else if (Scroll < 0) MoveSpeed /= 1.2;
    MoveSpeed = FMath::Clamp(MoveSpeed, 1e3, 1e11);
}

void ANavCam_bp::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsNavActive)
    {
        FVector TargetVelocity = FVector::ZeroVector;
        TargetVelocity += GetActorForwardVector() * (float)MoveForwardInput;
        TargetVelocity += GetActorRightVector()   * (float)MoveRightInput;
        TargetVelocity += GetActorUpVector()      * (float)UpDownInput;

        TargetVelocity *= (float)(MoveSpeed / FMath::Max(MetersPerUU, 1e-9));

        CurrentVelocity = FMath::VInterpTo(CurrentVelocity, TargetVelocity, DeltaTime, (float)MovementSmoothness);
        AddActorWorldOffset(CurrentVelocity * DeltaTime, true);
    }

    DrawDebugInfo();
}

void ANavCam_bp::DrawDebugInfo()
{
    if (!GEngine) return;

    FString DebugString;
    DebugString += FString::Printf(TEXT("NavCam_bp Debug Info:\n"));
    DebugString += FString::Printf(TEXT("Location: %s\n"), *GetActorLocation().ToString());
    DebugString += FString::Printf(TEXT("Rotation: %s\n"), *GetActorRotation().ToString());
    DebugString += FString::Printf(TEXT("MetersPerUU: %.6g\n"), MetersPerUU);
    DebugString += FString::Printf(TEXT("MoveSpeed: %.3g UU/s (scaled)\n"), MoveSpeed / FMath::Max(MetersPerUU, 1e-9));
    DebugString += FString::Printf(TEXT("LookSpeed: %.3g\n"), LookSpeed);
    DebugString += FString::Printf(TEXT("bIsNavActive: %s\n"), bIsNavActive ? TEXT("true") : TEXT("false"));
    DebugString += FString::Printf(TEXT("Inp F/R/U: %.3f  %.3f  %.3f\n"),
        (float)MoveForwardInput, (float)MoveRightInput, (float)UpDownInput);

    GEngine->AddOnScreenDebugMessage(
        (uint64)((PTRINT)this),
        0.0f,
        FColor::Cyan,
        DebugString
    );
}