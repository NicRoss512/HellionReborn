#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Camera/CameraComponent.h"
#include "InputActionValue.h"
#include "NavCam_bp.generated.h"

class UInputMappingContext;
class UInputAction;

UCLASS()
class ANavCam_bp : public APawn
{
    GENERATED_BODY()

public:
    ANavCam_bp();

    // Управление владением и контекстом ввода
    virtual void PossessedBy(AController* NewController) override;
    virtual void UnPossessed() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    // Вкл/выкл управление нав-камерой
    UFUNCTION(BlueprintCallable, Category="NavCam")
    void SetNavActive(bool bActive);

    // Задать масштаб
    UFUNCTION(BlueprintCallable, Category="NavCam")
    void SetMetersPerUU(double InMetersPerUU);

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void Tick(float DeltaTime) override;

    void DrawDebugInfo();

    // Enhanced Input
    void EnsureInputAssets();      // Резервное создание экшенов/контекста
    void ApplyMappingContext(bool bAdd);

    // Хэндлеры ввода
    void MoveForward(const FInputActionValue& Value);
    void StopMoveForward(const FInputActionValue& Value);
    void MoveRight(const FInputActionValue& Value);
    void StopMoveRight(const FInputActionValue& Value);
    void UpDown(const FInputActionValue& Value);
    void StopUpDown(const FInputActionValue& Value);
    void LookYaw(const FInputActionValue& Value);
    void LookPitch(const FInputActionValue& Value);
    void ActivateNav(const FInputActionValue& Value);
    void SpeedChange(const FInputActionValue& Value);

    // Компоненты
    UPROPERTY(VisibleAnywhere)
    UCameraComponent* Camera;

    // Параметры движения (double)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NavCam")
    double MetersPerUU = 1.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NavCam")
    double MoveSpeed = 5.0e7;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NavCam")
    double LookSpeed = 0.5;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NavCam")
    double MovementSmoothness = 8.0;

    // Состояние
    double MoveForwardInput = 0.0;
    double MoveRightInput   = 0.0;
    double UpDownInput      = 0.0;
    bool   bIsNavActive     = false;

    FVector CurrentVelocity = FVector::ZeroVector;

    // Enhanced Input — можно назначить в BP, либо создастся в рантайме
    UPROPERTY(EditDefaultsOnly, Category="NavCam|Input")
    UInputMappingContext* NavCam_bpMappingContext = nullptr;

    UPROPERTY(EditDefaultsOnly, Category="NavCam|Input")
    UInputAction* MoveForwardAction = nullptr;

    UPROPERTY(EditDefaultsOnly, Category="NavCam|Input")
    UInputAction* MoveRightAction = nullptr;

    UPROPERTY(EditDefaultsOnly, Category="NavCam|Input")
    UInputAction* LookYawAction = nullptr;

    UPROPERTY(EditDefaultsOnly, Category="NavCam|Input")
    UInputAction* LookPitchAction = nullptr;

    UPROPERTY(EditDefaultsOnly, Category="NavCam|Input")
    UInputAction* UpDownAction = nullptr;

    UPROPERTY(EditDefaultsOnly, Category="NavCam|Input")
    UInputAction* ActivateAction = nullptr;

    UPROPERTY(EditDefaultsOnly, Category="NavCam|Input")
    UInputAction* SpeedChangeAction = nullptr;

    // Приоритет контекста
    UPROPERTY(EditDefaultsOnly, Category="NavCam|Input")
    int32 MappingPriority = 100;
};