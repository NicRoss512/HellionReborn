// MaterialBuilderPanel.h — панель MaterialBuilder (админка визуала звезды).
//
// Отдельный файл основной сборки (не плагина). Структура (R2.3a/R3.6a):
//   Объект-селектор (Hellion + заглушки планет) — сверху, рисуется сразу;
//   Дерево слева: MaterialBuilder > Hellion > [10 слоёв + «Система»];
//   Содержимое справа: 2 колонки, слайдер на всю ширину колонки + числовой ввод;
//   Индекс вкладки — член виджета (переживает закрытие/открытие F1).
//
// Управление — двухпозиционный переключатель на P:
//   P — открыть панель: управление переходит указателю;
//   P — закрыть панель: управление возвращается ракете.
//
// Реализация: чистый Slate внутри RebuildWidget (без бейкенда UMG).
// Опрос состояния — по тику FTSTicker (работает и когда панель скрыта).

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Containers/Ticker.h"
#include "Input/Events.h"                 // FKeyEvent (SlateCore) — перехват P
#include "Input/Reply.h"                  // FReply — возврат обработчика клавиш
#include "Templates/SharedPointer.h"
#include "Templates/Function.h"
#include "MaterialBuilderPanel.generated.h"

class SWidget;
class SBox;
class SSlider;
class SCheckBox;
class SButton;
class STextBlock;
template<typename ValueType> class SNumericEntryBox;
class USunStarVisualComponent;
class ARocketActor;

UCLASS()
class CPP560B2_API UMaterialBuilderPanel : public UUserWidget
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

	/** Вкладки панели — порядок = порядок в дереве слева. */
	enum class ETab : uint8
	{
		Surface = 0,   // Фотосфера (Mat_Granulation+Sunspots+LimbDarkening+Blackbody)
		Corona,        // Корона (Mat_Corona)
		Chromosphere,  // Хромосфера (Mat_Chromosphere)
		Prominence,    // Протуберанцы (Mat_Prominences)
		Optical,       // Оптика (Mat_GodRays + Mat_LensFlare)
		Glow,          // Glow (Mat_Glow, 5-я сфера)
		Flare,         // Flare (Mat_Flare, сфера ~1.001×)
		CME,           // CME (Mat_CME, без меша)
		SolarWind,     // SolarWind (Mat_SolarWind, материал частиц)
		Debug,         // Debug (Mat_Debug, режимы 0–6 + LOD)
		System,        // «Система»: свет, геометрия, PP, видимость

		// ── Legacy (объект Hellion Old, Custom/*.ush): старые настройки ──
		SurfaceOld,       // Фотосфера Old
		CoronaOld,        // Корона Old
		ChromosphereOld,  // Хромосфера Old
		ProminenceOld,    // Протуберанцы Old
		OpticalOld,       // Оптика Old (старый PP)
		SystemOld,        // Система Old (Legacy-масштабы, PP-old, видимость)
		COUNT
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
		FName Param;              // имя MID-параметра (для пресетов; NAME_None если не scalar)
		ETab RowTab = ETab::Surface;   // страница построения (ключ Save/Load, Old.-префикс)
		/** Общее текущее значение (слайдер ↔ числовой ввод). */
		TSharedPtr<float> Value;
		TSharedPtr<SSlider> Slider;
		TSharedPtr<STextBlock> ValueLabel;
		TSharedPtr<class SNumericEntryBox<float>> NumBox;
		TFunction<void(float)> Apply;
	};

	/** Одна строка-галочка. */
	struct FCheckRow
	{
		bool bLast = false;
		FString Label;             // подпись строки — ключ Save/Load
		TSharedPtr<SCheckBox> Box;
		TFunction<void(bool)> Apply;
	};

	// ── Сборка Slate ────────────────────────────────────────────────────────
	TSharedRef<SWidget> BuildContent();
	TSharedRef<SWidget> BuildObjectBar();          // селектор объектов (сверху)
	TSharedRef<SWidget> BuildTree();               // дерево вкладок (слева)
	TSharedRef<SWidget> BuildTabPage(ETab Tab);    // содержимое вкладки (справа)
	TSharedRef<SWidget> SectionHeader(const FString& Title);

	/** Строка «подпись+значение над слайдером, справа числовой ввод» (2 колонки). */
	TSharedRef<SWidget> AddSliderRow(const FString& Label, float InMin, float InMax,
		bool bInLog, float Initial, EValueFmt InFmt, const FString& InUnit,
		TFunction<void(float)> InApply, const TCHAR* Param = nullptr);
	TSharedRef<SWidget> AddCheckRow(const FString& Label, bool bInitial,
		TFunction<void(bool)> InApply);

	/** Две колонки: левая/правая. */
	static TSharedRef<SWidget> TwoColumns(TSharedRef<SWidget> Left, TSharedRef<SWidget> Right);

	// Пресеты (§sandbox USunMaterialManager::ApplyPreset):0..5 = CalmSun, ActiveSun,
	// SolarMaximum, RedDwarf, BlueGiant, RedGiant. Пишет MID + синхронизирует слайдеры.
	void ApplySunPreset(int32 Index);

	// Save/Load состояния панели: фиксированный JSON-файл (2 кнопки в верхней панели)
	FString GetStatePath() const;
	static FString StateKey(const FSliderRow& R);
	void SaveState();
	void LoadState();

	// Вкладки
	void SetActiveTab(ETab Tab);
	/** Вкладка принадлежит текущему объекту (Hellion → новые, Hellion Old → Legacy). */
	bool IsTabForCurrentObject(ETab Tab) const;
	/** Смена объекта: перестроить дерево вкладок и открыть стартовую. */
	void OnObjectChanged(int32 Index);
	void RefreshTreeHighlight();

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
	// увидеть P, пока ввод игры заморожен (режим мыши / FInputModeUIOnly).
	FReply OnUnhandledKeyDown(const FKeyEvent& KeyEvent);

	// Помощники диапазонов
	float TToValue(const FSliderRow& R, float T) const;
	float ValueToT(const FSliderRow& R, float V) const;
	FString FormatValue(const FSliderRow& R, float V) const;

	// Акторы
	TWeakObjectPtr<USunStarVisualComponent> Star;
	TWeakObjectPtr<ARocketActor> Rocket;

	// Режим мыши (P): восстановление прежнего состояния при выходе
	bool bSavedCursorVisible = false;
	bool bWeDisabledRocket = false;

	// Два состояния P: скрыта ⇄ режим мыши (панель открыта)
	enum class EPanelState : uint8 { Hidden, Mouse };
	EPanelState PanelState = EPanelState::Hidden;
	bool bF1WasDown = false;
	bool bF1SlatePressed = false; // нажатие P, пойманное Slate-перехватом

	// Масштабы оболочек (члены — переживают пересборку Slate)
	float SurfaceScale = 1.0f;
	float ShellChromo = 1.05f;
	float ShellProm = 1.2f;
	float ShellCorona = 1.5f;
	float ShellGlow = 3.0f;
	float ShellFlare = 1.001f;

	// Legacy-звезда (Hellion Old): обычные масштабы (1x).
	float LegacySurfaceScale = 1.0f;
	float LegacyChromosphereScale = 1.05f;
	float LegacyProminenceScale = 1.4f;
	float LegacyCoronaScale = 2.6f;
	bool bLegacyPostProcess = false;

	// Вкладка и объект (переживают F1 — члены, не пересоздаются)
	ETab ActiveTab = ETab::Surface;
	ETab BuildingTab = ETab::Surface; // страница, строящаяся прямо сейчас (тег строк)
	int32 ActiveObject = 0;      // 0 = Hellion, далее — заглушки планет
	TSharedPtr<class SWidget> ObjectBar;
	TSharedPtr<class SWidget> TreeBox;
	TSharedPtr<class SWidget> RightPane;           // контейнер страниц
	TArray<TSharedPtr<SWidget>> TabPages;          // [COUNT] — все страницы построены
	TArray<TSharedPtr<SButton>> TabButtons;        // кнопки дерева (для подсветки)
	TArray<TSharedPtr<STextBlock>> TabButtonTexts; // их подписи — цвет активной вкладки

	// Собранные строки и корень
	TArray<FSliderRow> Sliders;
	TArray<FCheckRow> Checks;
	TSharedPtr<SWidget> RootPanel;

	// Тик панели
	FTSTicker::FDelegateHandle TickerHandle;
};
