#include "NavCam_cpp.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "InputModifiers.h"
#include "GameFramework/PlayerController.h"
#include "Engine/Engine.h"
#include "InputCoreTypes.h"

ANavCam_cpp::ANavCam_cpp()
{
    PrimaryActorTick.bCanEverTick = true;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    RootComponent = Camera;
}

void ANavCam_cpp::BeginPlay()
{
    Super::BeginPlay();
 
    // --- Создаём Input Actions и Mapping Context ---
    MoveForwardAction = NewObject<UInputAction>();
    MoveForwardAction->ValueType = EInputActionValueType::Axis1D;

    MoveRightAction = NewObject<UInputAction>();
    MoveRightAction->ValueType = EInputActionValueType::Axis1D;

    LookYawAction = NewObject<UInputAction>();
    LookYawAction->ValueType = EInputActionValueType::Axis1D;

    LookPitchAction = NewObject<UInputAction>();
    LookPitchAction->ValueType = EInputActionValueType::Axis1D;

    UpDownAction = NewObject<UInputAction>();
    UpDownAction->ValueType = EInputActionValueType::Axis1D;

    ActivateAction = NewObject<UInputAction>();
    ActivateAction->ValueType = EInputActionValueType::Boolean;

    SpeedChangeAction = NewObject<UInputAction>();
    SpeedChangeAction->ValueType = EInputActionValueType::Axis1D;

    NavCam_cppMappingContext = NewObject<UInputMappingContext>();

    if (NavCam_cppMappingContext)
    {
        // MoveForward: W/S
        auto& WMap = NavCam_cppMappingContext->MapKey(MoveForwardAction, EKeys::W);
        WMap.Modifiers.Add(NewObject<UInputModifierScalar>(this));
        Cast<UInputModifierScalar>(WMap.Modifiers.Last())->Scalar = FVector(1.f, 0.f, 0.f);

        auto& SMap = NavCam_cppMappingContext->MapKey(MoveForwardAction, EKeys::S);
        SMap.Modifiers.Add(NewObject<UInputModifierScalar>(this));
        Cast<UInputModifierScalar>(SMap.Modifiers.Last())->Scalar = FVector(-1.f, 0.f, 0.f);

        // MoveRight: D/A
        auto& DMap = NavCam_cppMappingContext->MapKey(MoveRightAction, EKeys::D);
        DMap.Modifiers.Add(NewObject<UInputModifierScalar>(this));
        Cast<UInputModifierScalar>(DMap.Modifiers.Last())->Scalar = FVector(1.f, 0.f, 0.f);

        auto& AMap = NavCam_cppMappingContext->MapKey(MoveRightAction, EKeys::A);
        AMap.Modifiers.Add(NewObject<UInputModifierScalar>(this));
        Cast<UInputModifierScalar>(AMap.Modifiers.Last())->Scalar = FVector(-1.f, 0.f, 0.f);

        // LookYaw: MouseX
        auto& MouseXMap = NavCam_cppMappingContext->MapKey(LookYawAction, EKeys::MouseX);
        MouseXMap.Modifiers.Add(NewObject<UInputModifierScalar>(this));
        Cast<UInputModifierScalar>(MouseXMap.Modifiers.Last())->Scalar = FVector(1.f, 0.f, 0.f);

        // LookPitch: MouseY
        auto& MouseYMap = NavCam_cppMappingContext->MapKey(LookPitchAction, EKeys::MouseY);
        MouseYMap.Modifiers.Add(NewObject<UInputModifierScalar>(this));
        Cast<UInputModifierScalar>(MouseYMap.Modifiers.Last())->Scalar = FVector(1.f, 0.f, 0.f);

        // UpDown: E/Q
        auto& UpMap = NavCam_cppMappingContext->MapKey(UpDownAction, EKeys::E);
        UpMap.Modifiers.Add(NewObject<UInputModifierScalar>(this));
        Cast<UInputModifierScalar>(UpMap.Modifiers.Last())->Scalar = FVector(1.f, 0.f, 0.f);

        auto& DownMap = NavCam_cppMappingContext->MapKey(UpDownAction, EKeys::Q);
        DownMap.Modifiers.Add(NewObject<UInputModifierScalar>(this));
        Cast<UInputModifierScalar>(DownMap.Modifiers.Last())->Scalar = FVector(-1.f, 0.f, 0.f);

        // Activate: Mouse Right (Boolean)
        NavCam_cppMappingContext->MapKey(ActivateAction, EKeys::RightMouseButton);

        // SpeedChange: Mouse Wheel Axis (Axis1D)
        auto& WheelMap = NavCam_cppMappingContext->MapKey(SpeedChangeAction, EKeys::MouseWheelAxis);
        WheelMap.Modifiers.Add(NewObject<UInputModifierScalar>(this));
        Cast<UInputModifierScalar>(WheelMap.Modifiers.Last())->Scalar = FVector(1.f, 0.f, 0.f);
    }

    // --- Применяем Mapping Context ---
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            if (NavCam_cppMappingContext)
                Subsystem->AddMappingContext(NavCam_cppMappingContext, 0);
                UE_LOG(LogTemp, Warning, TEXT("NavCam_cpp: MappingContext applied!"));
        }
        PC->bShowMouseCursor = true;
    }

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
{
    UE_LOG(LogTemp, Warning, TEXT("NavCam_cpp: Possessed by PlayerController!"));
}
else
{
    UE_LOG(LogTemp, Error, TEXT("NavCam_cpp: NOT possessed!"));
}

}

void ANavCam_cpp::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveForwardAction)
            EIC->BindAction(MoveForwardAction, ETriggerEvent::Triggered, this, &ANavCam_cpp::MoveForward);
        if (MoveRightAction)
            EIC->BindAction(MoveRightAction, ETriggerEvent::Triggered, this, &ANavCam_cpp::MoveRight);
        if (LookYawAction)
            EIC->BindAction(LookYawAction, ETriggerEvent::Triggered, this, &ANavCam_cpp::LookYaw);
        if (LookPitchAction)
            EIC->BindAction(LookPitchAction, ETriggerEvent::Triggered, this, &ANavCam_cpp::LookPitch);
        if (UpDownAction)
            EIC->BindAction(UpDownAction, ETriggerEvent::Triggered, this, &ANavCam_cpp::UpDown);
        if (ActivateAction)
        {
            EIC->BindAction(ActivateAction, ETriggerEvent::Started, this, &ANavCam_cpp::ActivateNav);
            EIC->BindAction(ActivateAction, ETriggerEvent::Completed, this, &ANavCam_cpp::ActivateNav);
        }
        if (SpeedChangeAction)
            EIC->BindAction(SpeedChangeAction, ETriggerEvent::Triggered, this, &ANavCam_cpp::SpeedChange);
    }
}

void ANavCam_cpp::MoveForward(const FInputActionValue& Value)
{
    if (bIsNavActive)
    {
        MoveForwardInput = Value.Get<float>();
        UE_LOG(LogTemp, Warning, TEXT("MoveForward: %.2f"), Value.Get<float>());
    }
}

void ANavCam_cpp::MoveRight(const FInputActionValue& Value)
{
    if (bIsNavActive)
        MoveRightInput = Value.Get<float>();
}

void ANavCam_cpp::LookYaw(const FInputActionValue& Value)
{
    if (bIsNavActive)
        AddControllerYawInput(Value.Get<float>() * LookSpeed);
}

void ANavCam_cpp::LookPitch(const FInputActionValue& Value)
{
    if (bIsNavActive)
        AddControllerPitchInput(Value.Get<float>() * LookSpeed);
}

void ANavCam_cpp::UpDown(const FInputActionValue& Value)
{
    if (bIsNavActive)
        UpDownInput = Value.Get<float>();
}

void ANavCam_cpp::ActivateNav(const FInputActionValue& Value)
{
    bool bPressed = Value.Get<bool>();
    bIsNavActive = bPressed;
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        PC->bShowMouseCursor = !bIsNavActive;
        if (bIsNavActive)
            PC->SetInputMode(FInputModeGameOnly());
        else
            PC->SetInputMode(FInputModeGameAndUI());
    }
    if (!bIsNavActive)
    {
        MoveForwardInput = 0.0f;
        MoveRightInput = 0.0f;
        UpDownInput = 0.0f;
    }
    UE_LOG(LogTemp, Warning, TEXT("ActivateNav: %s"), bPressed ? TEXT("Pressed") : TEXT("Released"));
}

void ANavCam_cpp::SpeedChange(const FInputActionValue& Value)
{
    float Scroll = Value.Get<float>();
    if (Scroll > 0)
        MoveSpeed *= 1.2f;
    else if (Scroll < 0)
        MoveSpeed /= 1.2f;
    MoveSpeed = FMath::Clamp(MoveSpeed, 10.0f, 1e9f); // Можно уменьшить минимальное значение
}

void ANavCam_cpp::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsNavActive)
    {
        FVector Move = FVector::ZeroVector;
        Move += GetActorForwardVector() * MoveForwardInput;
        Move += GetActorRightVector() * MoveRightInput;
        Move += GetActorUpVector() * UpDownInput;
        // Умножаем на MetersPerUU!
        AddActorWorldOffset(Move * MoveSpeed * DeltaTime / MetersPerUU, true);
    }

    DrawDebugInfo();
}

void ANavCam_cpp::DrawDebugInfo()
{
    FString DebugString;
    DebugString += FString::Printf(TEXT("NavCam_cpp Debug Info:\n"));
    DebugString += FString::Printf(TEXT("Location: %s\n"), *GetActorLocation().ToString());
    DebugString += FString::Printf(TEXT("Rotation: %s\n"), *GetActorRotation().ToString());
    DebugString += FString::Printf(TEXT("MoveSpeed: %.2f\n"), MoveSpeed);
    DebugString += FString::Printf(TEXT("LookSpeed: %.2f\n"), LookSpeed);
    DebugString += FString::Printf(TEXT("bIsNavActive: %s\n"), bIsNavActive ? TEXT("true") : TEXT("false"));
    DebugString += FString::Printf(TEXT("MoveForwardInput: %.2f\n"), MoveForwardInput);
    DebugString += FString::Printf(TEXT("MoveRightInput: %.2f\n"), MoveRightInput);
    DebugString += FString::Printf(TEXT("UpDownInput: %.2f\n"), UpDownInput);

    // Вывести на экран (на 0-й экран, 0.0f - на 1 кадр, FColor::Cyan)
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            (uint64)((PTRINT)this), // уникальный ключ для камеры
            0.0f,
            FColor::Cyan,
            DebugString
        );
    }
}