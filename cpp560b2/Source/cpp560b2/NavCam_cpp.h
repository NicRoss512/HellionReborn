#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Camera/CameraComponent.h"
#include "InputActionValue.h"
#include "NavCam_cpp.generated.h"

class UInputMappingContext;
class UInputAction;

UCLASS()
class ANavCam_cpp : public APawn
{
    GENERATED_BODY()

public:
    ANavCam_cpp();

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void Tick(float DeltaTime) override;
    void DrawDebugInfo();

    void MoveForward(const FInputActionValue& Value);
    void MoveRight(const FInputActionValue& Value);
    void LookYaw(const FInputActionValue& Value);
    void LookPitch(const FInputActionValue& Value);
    void UpDown(const FInputActionValue& Value);
    void ActivateNav(const FInputActionValue& Value);
    void SpeedChange(const FInputActionValue& Value);

    UPROPERTY(VisibleAnywhere)
    UCameraComponent* Camera;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NavCam_cpp")
    float MetersPerUU = 1.0f;

    float MoveForwardInput = 0.0f;
    float MoveRightInput = 0.0f;
    float UpDownInput = 0.0f;
    bool bIsNavActive = false;
    float MoveSpeed = 50000000.0f;
    float LookSpeed = 10000.1f;

    // НЕ UPROPERTY! (чтобы не сериализовались)
    UInputMappingContext* NavCam_cppMappingContext = nullptr;
    UInputAction* MoveForwardAction = nullptr;
    UInputAction* MoveRightAction = nullptr;
    UInputAction* LookYawAction = nullptr;
    UInputAction* LookPitchAction = nullptr;
    UInputAction* UpDownAction = nullptr;
    UInputAction* ActivateAction = nullptr;
    UInputAction* SpeedChangeAction = nullptr;
}; 