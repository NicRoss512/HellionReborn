#pragma once

#include "CoreMinimal.h"
#include "CelestialBodyActor.h"
#include "Camera/CameraComponent.h"
#include "RocketActor.generated.h"

UCLASS()
class CPP560B2_API ARocketActor : public ACelestialBodyActor
{
    GENERATED_BODY()

public:
    ARocketActor();

    virtual void BeginPlay() override;

    // Хук перед интеграцией (вызовется из GravitySystem): считаем тягу и внешний аксель
    virtual void PreSimulate(float DeltaTime, float MetersPerUU) override;

    // Управляется игроком (опрашиваем клавиши)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rocket")
    bool bPlayerControlled = true;

    // Разрешить/запретить управление (для переключения на NavCam)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rocket")
    bool bControlsEnabled = true;

    // ТТХ по тяге — Ньютоновские значения
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rocket|Thrusters")
    double MainThrustN = 2.0e13;      // W/S по локальному Forward
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rocket|Thrusters")
    double LateralThrustN = 5.0e11;   // A/D по локальному Right
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rocket|Thrusters")
    double VerticalThrustN = 5.0e11;  // Space/Ctrl по локальному Up

    // Вращение: мышь — yaw/pitch; Q/E — roll
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rocket|Control")
    float MouseYawSensitivityDegPerPixel = 0.12f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rocket|Control")
    float MousePitchSensitivityDegPerPixel = 0.12f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rocket|Control")
    float RollRateDegPerSec = 45.0f;

    // Камера прицеплена к кораблю
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Rocket|Camera")
    UCameraComponent* RocketCamera;

    // Онскрин вывод (как у NavCam)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rocket|Debug")
    bool bShowDebug = true;

private:
    // Опрос клавиш
    void PollInput(bool& bFwd, bool& bBack, bool& bLeft, bool& bRight, bool& bUp, bool& bDown, bool& bRollL, bool& bRollR) const;

    // Дебаг отрисовка
    void DrawDebugInfo() const;

    // Значения для дебага за последний кадр
    mutable bool DbgFwd=false, DbgBack=false, DbgLeft=false, DbgRight=false, DbgUp=false, DbgDown=false, DbgRollL=false, DbgRollR=false;
    mutable float DbgMouseX=0.f, DbgMouseY=0.f;
    mutable FVector DbgForceWorldN = FVector::ZeroVector;
    mutable FVector DbgExternalAccelUU = FVector::ZeroVector;
    mutable double DbgSpeedMS = 0.0; // скорость в м/с
};