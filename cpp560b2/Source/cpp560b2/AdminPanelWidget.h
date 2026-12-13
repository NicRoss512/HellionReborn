// AdminPanelWidget.h — панель админа на экране игры.
//
// Отдельный файл основной сборки (не плагина): задел под полноценную админку.
// Сейчас — ползунки и галочки для ВСЕХ визуальных настроек звезды, применяемые
// в реальном времени (компонент SunStarVisual живёт в плагине, панель только зовёт
// его геттеры и Set-методы).
//
// Управление — двухпозиционный переключатель на F1:
//   F1 — открыть панель: управление переходит указателю (курсор + ввод в
//         Slate для ползунков), игра не получает ни мышь, ни клавиши;
//   F1 — закрыть панель: управление возвращается ракете / обычному режиму.
//   F1 ловится двумя путями: ввод игры (обычный режим) и Slate-перехват
//   непривязанных клавиш (в режиме мыши ввод игры заморожен).
//
// Реализация: чистый Slate внутри RebuildWidget (без бейкенда UMG и без
// контент-виджетов). Опрос состояния — по тику FTSTicker (работает и когда
// панель скрыта Collapsed, не зависит от slate-тиков).

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Containers/Ticker.h"
#include "Input/Events.h"                 // FKeyEvent (SlateCore) — перехват F1
#include "Input/Reply.h"                  // FReply — возврат обработчика клавиш
#include "Templates/SharedPointer.h"
#include "Templates/Function.h"
#include "AdminPanelWidget.generated.h"

class SWidget;
class SBox;
class SSlider;
class SCheckBox;
class STextBlock;
class USunStarVisualComponent;
class ARocketActor;

UCLASS()
class CPP560B2_API UAdminPanelWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	/** Формат значения ползунка. Только литералы: UE5.6 Printf/Sprintf отвергают
	 *  runtime-строки (static_assert на литерал формата). */
	enum class EValueFmt : uint8
	{
		Dec0, // %.0f
		Dec2, // %.2f
		G4,   // %.4g
		Exp3, // %.3e
		G3    // %.3g
	};

	/** Одна строка-ползунок: параметры диапазона, виджеты и что делать при изменении. */
	struct FSliderRow
	{
		float Min = 0.0f;
		float Max = 1.0f;
		bool bLog = false;        // логарифмическая шкала (для порядковых величин)
		EValueFmt Fmt = EValueFmt::Dec2; // формат значения
		FString Unit;             // единица измерения в подписи
		float LastT = 0.0f;       // последнее применённое положение (0..1)
		TSharedPtr<SSlider> Slider;
		TSharedPtr<STextBlock> ValueLabel;
		TFunction<void(float)> Apply;
	};

	/** Одна строка-галочка. */
	struct FCheckRow
	{
		bool bLast = false;
		TSharedPtr<SCheckBox> Box;
		TFunction<void(bool)> Apply;
	};

	// Сборка Slate (вызывается RebuildWidget)
	TSharedRef<SWidget> BuildContent();
	TSharedRef<SWidget> SectionHeader(const FString& Title);
	TSharedRef<SWidget> AddSliderRow(const FString& Label, float InMin, float InMax,
		bool bInLog, float Initial, EValueFmt InFmt, const FString& InUnit,
		TFunction<void(float)> InApply);
	TSharedRef<SWidget> AddCheckRow(const FString& Label, bool bInitial,
		TFunction<void(bool)> InApply);

	// Поиск акторов (звезда — компонент, ракета — актор)
	void FindActors();

	// Периодика (FTSTicker)
	bool TickPanel(float DeltaTime);
	void PollSliders();
	void PollChecks();
	void EnterMouseMode();
	void ExitMouseMode();
	void HandleToggle();

	// Глобальный Slate-перехват непривязанных клавиш: единственный путь
	// увидеть F1, пока ввод игры заморожен (режим мыши / FInputModeUIOnly).
	// FOnKeyEvent (SlateDelegates.h) возвращает FReply.
	FReply OnUnhandledKeyDown(const FKeyEvent& KeyEvent);

	// Помощники диапазонов
	float TToValue(const FSliderRow& R, float T) const;
	float ValueToT(const FSliderRow& R, float V) const;
	FString FormatValue(const FSliderRow& R, float V) const;

	// Акторы
	TWeakObjectPtr<USunStarVisualComponent> Star;
	TWeakObjectPtr<ARocketActor> Rocket;

	// Режим мыши (F1): восстановление прежнего состояния при выходе
	bool bSavedCursorVisible = false;
	bool bWeDisabledRocket = false;

	// Два состояния F1: скрыта ⇄ режим мыши (панель открыта)
	enum class EPanelState : uint8 { Hidden, Mouse };
	EPanelState PanelState = EPanelState::Hidden;
	bool bF1WasDown = false;
	bool bF1SlatePressed = false; // нажатие F1, пойманное Slate-перехватом

	// Масштабы оболочек (члены — переживают пересборку Slate)
	float SurfaceScale = 1.0f;
	float ShellChromo = 1.05f;
	float ShellProm = 1.2f;
	float ShellCorona = 1.5f;
	float ShellGlow = 3.0f;
	float ShellFlare = 1.001f;

	// Собранные строки и корень
	TArray<FSliderRow> Sliders;
	TArray<FCheckRow> Checks;
	TSharedPtr<SWidget> RootPanel;

	// Тик панели
	FTSTicker::FDelegateHandle TickerHandle;
};
