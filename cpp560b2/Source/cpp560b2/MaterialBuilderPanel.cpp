// MaterialBuilderPanel.cpp — реализация панели MaterialBuilder (см. MaterialBuilderPanel.h).

#include "MaterialBuilderPanel.h"

#include "SunStarVisual.h"          // компонент плагина RealisticSun
#include "RocketActor.h"
#include "Engine/World.h"
#include "EngineUtils.h"            // TActorIterator
#include "UObject/UObjectIterator.h"// TObjectIterator
#include "GameFramework/PlayerController.h"
#include "Framework/Application/SlateApplication.h"
#include "Styling/CoreStyle.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Input/SSlider.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SNumericEntryBox.h" // SNumericEntryBox<float> (слайдер + числовой ввод)
#include "Widgets/Text/STextBlock.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "InputCoreTypes.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonReader.h"
#include "Policies/CondensedJsonPrintPolicy.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

// ── Мелкие помощники Slate ───────────────────────────────────────────────────

namespace
{
	FSlateFontInfo PanelFont(const TCHAR* Family, int32 Size)
	{
		return FCoreStyle::GetDefaultFontStyle(Family, Size);
	}

	const FLinearColor kAccent(1.0f, 0.85f, 0.4f);
	const FLinearColor kValueColor(0.82f, 0.95f, 0.82f);
	const FLinearColor kSectionColor(0.55f, 0.75f, 1.0f);
	const FLinearColor kDimColor(0.75f, 0.78f, 0.82f);
	const FLinearColor kTreeActive(1.0f, 0.85f, 0.4f);
	const FLinearColor kTreeIdle(0.85f, 0.88f, 0.92f);

	/** Т из значения — та же формула, что UMaterialBuilderPanel::ValueToT (для лямбд). */
	float ValueToTLocal(float V, float Min, float Max, bool bLog)
	{
		V = FMath::Clamp(V, Min, Max);
		if (bLog && Min > 0.0f && Max > 0.0f)
		{
			return FMath::Clamp(FMath::Loge(V / Min) / FMath::Loge(Max / Min), 0.0f, 1.0f);
		}
		return (Max > Min) ? (V - Min) / (Max - Min) : 0.0f;
	}
}

// ── Жизненный цикл ───────────────────────────────────────────────────────────

void UMaterialBuilderPanel::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	FindActors();

	// Перехват непривязанных клавиш: в режиме мыши игра не получает ввод,
	// IsInputKeyDown(F1) замерзает — Slate остаётся единственным путём.
	FSlateApplication::Get().SetUnhandledKeyDownEventHandler(
		FOnKeyEvent::CreateUObject(this, &UMaterialBuilderPanel::OnUnhandledKeyDown));
}

void UMaterialBuilderPanel::NativeDestruct()
{
	if (TickerHandle.IsValid())
	{
		FTSTicker::GetCoreTicker().RemoveTicker(TickerHandle);
		TickerHandle.Reset();
	}
	FSlateApplication::Get().SetUnhandledKeyDownEventHandler(FOnKeyEvent());
	Super::NativeDestruct();
}

TSharedRef<SWidget> UMaterialBuilderPanel::RebuildWidget()
{
	Sliders.Empty();
	Checks.Empty();
	TabPages.Empty();
	TabButtons.Empty();
	TabButtonTexts.Empty();

	FindActors();

	// Тик вне slate: работает даже при Collapsed (P скрыл панель).
	if (!TickerHandle.IsValid())
	{
		TickerHandle = FTSTicker::GetCoreTicker().AddTicker(
			FTickerDelegate::CreateUObject(this, &UMaterialBuilderPanel::TickPanel));
	}

	// Масштабы сфер — из конфига (он же хранит наши живые правки).
	if (USunStarVisualComponent* S = Star.Get())
	{
		SurfaceScale = S->GetConfig().SurfaceShellScale;
		ShellChromo = S->GetConfig().ChromosphereShellScale;
		ShellProm   = S->GetConfig().ProminenceShellScale;
		ShellCorona = S->GetConfig().CoronaShellScale;
		ShellGlow   = S->GetConfig().GlowShellScale;
		ShellFlare  = S->GetConfig().FlareShellScale;
	}

	RootPanel = BuildContent();

	// Стартовое состояние — панель скрыта (P откроет её с режимом мыши).
	if (PanelState == EPanelState::Hidden)
	{
		RootPanel->SetVisibility(EVisibility::Collapsed);
	}

	return RootPanel.ToSharedRef();
}

// ── Поиск акторов ────────────────────────────────────────────────────────────

void UMaterialBuilderPanel::FindActors()
{
	if (!Star.IsValid())
	{
		for (TObjectIterator<USunStarVisualComponent> It; It; ++It)
		{
			if (It->IsRegistered() && It->GetWorld() && It->GetWorld()->IsGameWorld())
			{
				Star = *It;
				break;
			}
		}
	}

	if (!Rocket.IsValid())
	{
		if (UWorld* W = GetWorld())
		{
			for (TActorIterator<ARocketActor> It(W); It; ++It)
			{
				Rocket = *It;
				break;
			}
		}
	}
}

// ── Тик ──────────────────────────────────────────────────────────────────────

bool UMaterialBuilderPanel::TickPanel(float /*DeltaTime*/)
{
	if (!Star.IsValid() || !Rocket.IsValid())
	{
		FindActors();
	}

	HandleToggle();
	PollSliders();
	PollChecks();

	return true; // продолжать тикать
}

void UMaterialBuilderPanel::PollSliders()
{
	for (FSliderRow& R : Sliders)
	{
		if (!R.Slider.IsValid())
		{
			continue;
		}
		const float T = R.Slider->GetValue();
		if (FMath::Abs(T - R.LastT) <= KINDA_SMALL_NUMBER)
		{
			continue;
		}
		R.LastT = T;

		const float V = TToValue(R, T);
		if (R.Value.IsValid())
		{
			*R.Value = V;
		}
		R.Apply(V);

		if (R.ValueLabel.IsValid())
		{
			R.ValueLabel->SetText(FText::FromString(FormatValue(R, V)));
		}
	}
}

void UMaterialBuilderPanel::PollChecks()
{
	for (FCheckRow& R : Checks)
	{
		if (!R.Box.IsValid())
		{
			continue;
		}
		const bool bNow = R.Box->IsChecked();
		if (bNow == R.bLast)
		{
			continue;
		}
		R.bLast = bNow;
		R.Apply(bNow);
	}
}

// ── Режим мыши (P): весь ввод — указателю ──────────────────────────────────

void UMaterialBuilderPanel::EnterMouseMode()
{
	UWorld* W = GetWorld();
	APlayerController* PC = W ? W->GetFirstPlayerController() : nullptr;
	if (!PC)
	{
		return;
	}

	bSavedCursorVisible = PC->bShowMouseCursor;

	ARocketActor* Rk = Rocket.Get();
	bWeDisabledRocket = false;
	if (Rk && Rk->bControlsEnabled)
	{
		Rk->bControlsEnabled = false; // страховка: мышь/клавиши ракеты
		bWeDisabledRocket = true;
	}

	PC->bShowMouseCursor = true;
	PC->SetInputMode(FInputModeUIOnly());
}

void UMaterialBuilderPanel::ExitMouseMode()
{
	UWorld* W = GetWorld();
	APlayerController* PC = W ? W->GetFirstPlayerController() : nullptr;
	if (!PC)
	{
		return;
	}

	if (bWeDisabledRocket)
	{
		if (ARocketActor* Rk = Rocket.Get())
		{
			Rk->bControlsEnabled = true;
		}
		bWeDisabledRocket = false;
	}

	PC->bShowMouseCursor = bSavedCursorVisible;
	if (bSavedCursorVisible)
	{
		FInputModeGameAndUI M;
		M.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		M.SetHideCursorDuringCapture(false);
		PC->SetInputMode(M);
	}
	else
	{
		FInputModeGameOnly M;
		PC->SetInputMode(M);
	}
}

// ── F1: открыть панель (указатель) / закрыть (ракета) ──────────────────────

void UMaterialBuilderPanel::HandleToggle()
{
	UWorld* W = GetWorld();
	APlayerController* PC = W ? W->GetFirstPlayerController() : nullptr;

	bool bDown = bF1SlatePressed;
	bF1SlatePressed = false;
	if (PanelState != EPanelState::Mouse && PC)
	{
		bDown = bDown || PC->IsInputKeyDown(EKeys::P);
	}

	const bool bPressed = bDown && !bF1WasDown;
	bF1WasDown = bDown;
	if (!bPressed)
	{
		return;
	}

	switch (PanelState)
	{
	case EPanelState::Hidden: // P → открыть панель, управление — указателю
		if (RootPanel.IsValid())
		{
			RootPanel->SetVisibility(EVisibility::Visible);
		}
		EnterMouseMode();
		PanelState = EPanelState::Mouse;
		break;

	case EPanelState::Mouse:  // P → закрыть панель, управление — ракете
		ExitMouseMode();
		if (RootPanel.IsValid())
		{
			RootPanel->SetVisibility(EVisibility::Collapsed);
		}
		PanelState = EPanelState::Hidden;
		break;
	}
}

FReply UMaterialBuilderPanel::OnUnhandledKeyDown(const FKeyEvent& KeyEvent)
{
	if (KeyEvent.GetKey() == EKeys::P)
	{
		bF1SlatePressed = true;
		return FReply::Handled();
	}
	return FReply::Unhandled();
}

// ── Диапазоны: линейный и логарифмический ───────────────────────────────────

float UMaterialBuilderPanel::TToValue(const FSliderRow& R, float T) const
{
	T = FMath::Clamp(T, 0.0f, 1.0f);
	return R.bLog
		? R.Min * FMath::Pow(R.Max / R.Min, T)
		: FMath::Lerp(R.Min, R.Max, T);
}

float UMaterialBuilderPanel::ValueToT(const FSliderRow& R, float V) const
{
	return ValueToTLocal(V, R.Min, R.Max, R.bLog);
}

FString UMaterialBuilderPanel::FormatValue(const FSliderRow& R, float V) const
{
	// Все форматы — литералы: UE5.6 не принимает в Printf/Sprintf runtime-строки.
	switch (R.Fmt)
	{
	case EValueFmt::Dec0: return FString::Printf(TEXT("%.0f"), V) + R.Unit;
	case EValueFmt::Dec2: return FString::Printf(TEXT("%.2f"), V) + R.Unit;
	case EValueFmt::G4:   return FString::Printf(TEXT("%.4g"), V) + R.Unit;
	case EValueFmt::Exp3: return FString::Printf(TEXT("%.3e"), V) + R.Unit;
	case EValueFmt::G3:   return FString::Printf(TEXT("%.3g"), V) + R.Unit;
	}
	return FString();
}

// ── Сборка Slate: общие строки ───────────────────────────────────────────────

TSharedRef<SWidget> UMaterialBuilderPanel::SectionHeader(const FString& Title)
{
	return SNew(STextBlock)
		.Text(FText::FromString(Title))
		.Font(PanelFont(TEXT("Bold"), 12))
		.ColorAndOpacity(kSectionColor);
}

TSharedRef<SWidget> UMaterialBuilderPanel::TwoColumns(TSharedRef<SWidget> Left, TSharedRef<SWidget> Right)
{
	return SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().FillWidth(1.0f).Padding(0, 0, 6, 0)
		[
			Left
		]
		+ SHorizontalBox::Slot().FillWidth(1.0f).Padding(6, 0, 0, 0)
		[
			Right
		];
}

// Строка: подпись+значение сверху, ниже слайдер на всю ширину колонки + числовой ввод.
TSharedRef<SWidget> UMaterialBuilderPanel::AddSliderRow(const FString& Label, float InMin, float InMax,
	bool bInLog, float Initial, EValueFmt InFmt, const FString& InUnit,
	TFunction<void(float)> InApply, const TCHAR* Param)
{
	FSliderRow R;
	R.Min = InMin;
	R.Max = InMax;
	R.bLog = bInLog;
	R.Fmt = InFmt;
	R.Unit = InUnit;
	R.Apply = MoveTemp(InApply);
	R.Param = Param ? FName(Param) : NAME_None;
	R.RowTab = BuildingTab;
	R.LastT = ValueToT(R, Initial);
	R.Value = MakeShared<float>(Initial);

	const TSharedPtr<float> Val = R.Value;

	R.ValueLabel = SNew(STextBlock)
		.Text(FText::FromString(FormatValue(R, Initial)))
		.Font(PanelFont(TEXT("Regular"), 11))
		.ColorAndOpacity(kValueColor);

	R.Slider = SNew(SSlider)
		.Value(R.LastT);

	// Числовой ввод: общий стейт с ползунком (Val). Изменение → clamp → Apply
	// + двигаем ползунок, чтобы визуально было согласовано.
	R.NumBox = SNew(SNumericEntryBox<float>)
		.Value_Lambda([Val]() -> TOptional<float>
		{
			return Val.IsValid() ? TOptional<float>(*Val) : TOptional<float>();
		})
		.OnValueChanged_Lambda([Val, this, R, InMin, InMax, bInLog](float V)
		{
			V = FMath::Clamp(V, InMin, InMax);
			if (Val.IsValid())
			{
				*Val = V;
			}
			// Синхронизируем ползунок, если строка уже в Sliders.
			for (FSliderRow& Row : Sliders)
			{
				if (Row.Value == Val && Row.Slider.IsValid())
				{
					Row.LastT = ValueToTLocal(V, Row.Min, Row.Max, Row.bLog);
					Row.Slider->SetValue(Row.LastT);
					if (Row.ValueLabel.IsValid())
					{
						Row.ValueLabel->SetText(FText::FromString(FormatValue(Row, V)));
					}
					break;
				}
			}
			if (R.Apply)
			{
				R.Apply(V);
			}
		})
		.MinValue(InMin)
		.MaxValue(InMax)
		.Font(PanelFont(TEXT("Regular"), 11));

	const TSharedRef<SSlider> SliderRef = R.Slider.ToSharedRef();
	const TSharedRef<STextBlock> LabelRef = R.ValueLabel.ToSharedRef();
	const TSharedRef<SWidget> NumRef = R.NumBox.ToSharedRef();

	Sliders.Add(R); // копия — виджеты и Value общие (TSharedPtr)

	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 2, 0, 0)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1.0f).VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Text(FText::FromString(Label))
				.Font(PanelFont(TEXT("Regular"), 11))
				.ColorAndOpacity(FLinearColor::White)
			]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(6, 0, 0, 0)
			[
				LabelRef
			]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 1)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1.0f).VAlign(VAlign_Center)
			[
				SliderRef
			]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(8, 0, 0, 0)
			[
				SNew(SBox).WidthOverride(86.0f)
				[
					NumRef
				]
			]
		];
}

TSharedRef<SWidget> UMaterialBuilderPanel::AddCheckRow(const FString& Label, bool bInitial,
	TFunction<void(bool)> InApply)
{
	FCheckRow R;
	R.bLast = bInitial;
	R.Label = Label;
	R.Apply = MoveTemp(InApply);

	R.Box = SNew(SCheckBox)
		.IsChecked(bInitial ? ECheckBoxState::Checked : ECheckBoxState::Unchecked);

	const TSharedRef<SCheckBox> BoxRef = R.Box.ToSharedRef();
	Checks.Add(R);

	return SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
		[
			BoxRef
		]
		+ SHorizontalBox::Slot().FillWidth(1.0f).VAlign(VAlign_Center).Padding(8, 0)
		[
			SNew(STextBlock)
			.Text(FText::FromString(Label))
			.Font(PanelFont(TEXT("Regular"), 11))
			.ColorAndOpacity(FLinearColor::White)
		];
}

// ── Селектор объектов (сверху) ───────────────────────────────────────────────

TSharedRef<SWidget> UMaterialBuilderPanel::BuildObjectBar()
{
	// Hellion — активный объект; пункты-заглушки планет нарисованы сразу, но
	// неактивны (R3.4b) — задел под реестр [объект → слои → параметры].
	auto MakeObjButton = [this](const FString& Name, int32 Index, bool bEnabled)
	{
		return SNew(SButton)
			.IsEnabled(bEnabled)
			.ContentPadding(FMargin(10, 3))
			.OnClicked_Lambda([this, Index]()
			{
				OnObjectChanged(Index);
				return FReply::Handled();
			})
		[
			SNew(STextBlock)
			.Text(FText::FromString(Name))
			.Font(PanelFont(TEXT("Regular"), 11))
			.ColorAndOpacity(bEnabled ? kAccent : kDimColor)
		];
	};

	return SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 6, 0)
		[
			MakeObjButton(TEXT("Hellion"), 0, true)
		]
		+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 6, 0)
		[
			MakeObjButton(TEXT("Hellion Old"), 1, true)
		]
		+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 6, 0)
		[
			MakeObjButton(TEXT("Планета A"), 2, false)
		]
		+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 6, 0)
		[
			MakeObjButton(TEXT("Планета B"), 3, false)
		]
		+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 6, 0)
		[
			MakeObjButton(TEXT("Спутник"), 4, false)
		]
		+ SHorizontalBox::Slot().AutoWidth().Padding(14, 0, 6, 0)
		[
			SNew(SButton)
			.ContentPadding(FMargin(10, 3))
			.OnClicked_Lambda([this]()
			{
				SaveState();
				return FReply::Handled();
			})
			[
				SNew(STextBlock)
				.Text(FText::FromString(TEXT("Сохранить")))
				.Font(PanelFont(TEXT("Regular"), 11))
				.ColorAndOpacity(kAccent)
			]
		]
		+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 6, 0)
		[
			SNew(SButton)
			.ContentPadding(FMargin(10, 3))
			.OnClicked_Lambda([this]()
			{
				LoadState();
				return FReply::Handled();
			})
			[
				SNew(STextBlock)
				.Text(FText::FromString(TEXT("Загрузить")))
				.Font(PanelFont(TEXT("Regular"), 11))
				.ColorAndOpacity(kAccent)
			]
		];
}

// ── Дерево вкладок (слева) ───────────────────────────────────────────────────

TSharedRef<SWidget> UMaterialBuilderPanel::BuildTree()
{
	static const TCHAR* TabNames[] = {
		TEXT("Фотосфера"), TEXT("Корона"), TEXT("Хромосфера"), TEXT("Протуберанцы"),
		TEXT("Оптика"), TEXT("Glow"), TEXT("Flare"), TEXT("CME"), TEXT("SolarWind"),
		TEXT("Debug"), TEXT("Система"),
		// Legacy (Hellion Old)
		TEXT("Фотосфера Old"), TEXT("Корона Old"), TEXT("Хромосфера Old"),
		TEXT("Протуберанцы Old"), TEXT("Оптика Old"), TEXT("Система Old")
	};
	static_assert(UE_ARRAY_COUNT(TabNames) == static_cast<int32>(ETab::COUNT),
		"TabNames должен покрывать все вкладки");

	TabButtons.Reset();

	TSharedRef<SVerticalBox> Box = SNew(SVerticalBox);

	// Корень дерева
	Box->AddSlot().AutoHeight().Padding(0, 2)
	[
		SNew(STextBlock)
		.Text(FText::FromString(TEXT("MaterialBuilder")))
		.Font(PanelFont(TEXT("Bold"), 12))
		.ColorAndOpacity(kSectionColor)
	];
	Box->AddSlot().AutoHeight().Padding(8, 2, 0, 2)
	[
		SNew(STextBlock)
		.Text(FText::FromString(TEXT("Hellion")))
		.Font(PanelFont(TEXT("Bold"), 12))
		.ColorAndOpacity(kAccent)
	];

	for (int32 i = 0; i < static_cast<int32>(ETab::COUNT); ++i)
	{
		const ETab Tab = static_cast<ETab>(i);
		const bool bActive = (Tab == ActiveTab);

		TSharedRef<STextBlock> Caption = SNew(STextBlock)
			.Text(FText::FromString(TabNames[i]))
			.Font(PanelFont(TEXT("Regular"), 11))
			.ColorAndOpacity(bActive ? kTreeActive : kTreeIdle);

		TSharedRef<SButton> Btn = SNew(SButton)
			.ContentPadding(FMargin(8, 2))
			.OnClicked_Lambda([this, Tab]()
			{
				SetActiveTab(Tab);
				return FReply::Handled();
			})
		[
			Caption
		];

		TabButtons.Add(Btn);
		TabButtonTexts.Add(Caption);

		Box->AddSlot().AutoHeight().Padding(14, 1, 0, 1)
		[
			Btn
		];
	}

	// видимость кнопок по текущему объекту (Hellion / Hellion Old)
	for (int32 i = 0; i < TabButtons.Num(); ++i)
	{
		if (TabButtons[i].IsValid())
		{
			TabButtons[i]->SetVisibility(
				IsTabForCurrentObject(static_cast<ETab>(i)) ? EVisibility::Visible : EVisibility::Collapsed);
		}
	}

	return SNew(SBox).WidthOverride(190.0f)
	[
		SNew(SScrollBox)
		+ SScrollBox::Slot()
		[
			Box
		]
	];
}

void UMaterialBuilderPanel::RefreshTreeHighlight()
{
	for (int32 i = 0; i < TabButtonTexts.Num() && i < static_cast<int32>(ETab::COUNT); ++i)
	{
		if (TabButtonTexts[i].IsValid())
		{
			TabButtonTexts[i]->SetColorAndOpacity(
				static_cast<ETab>(i) == ActiveTab ? kTreeActive : kTreeIdle);
		}
	}
}

bool UMaterialBuilderPanel::IsTabForCurrentObject(ETab Tab) const
{
	const int32 i = static_cast<int32>(Tab);
	if (ActiveObject == 1) // Hellion Old → Legacy-вкладки
	{
		return i >= static_cast<int32>(ETab::SurfaceOld) && i < static_cast<int32>(ETab::COUNT);
	}
	// Hellion (0) и заглушки планет → только новые вкладки (0..System)
	return i >= static_cast<int32>(ETab::Surface) && i <= static_cast<int32>(ETab::System);
}

void UMaterialBuilderPanel::OnObjectChanged(int32 Index)
{
	if (Index == ActiveObject)
	{
		return;
	}
	ActiveObject = Index;
	// стартовая вкладка нового объекта
	const ETab StartTab = (Index == 1) ? ETab::SurfaceOld : ETab::Surface;
	// видимость кнопок дерева
	for (int32 i = 0; i < TabButtons.Num(); ++i)
	{
		if (TabButtons[i].IsValid())
		{
			TabButtons[i]->SetVisibility(
				IsTabForCurrentObject(static_cast<ETab>(i)) ? EVisibility::Visible : EVisibility::Collapsed);
		}
	}
	SetActiveTab(StartTab);
	RefreshTreeHighlight();
}

void UMaterialBuilderPanel::SetActiveTab(ETab Tab)
{
	ActiveTab = Tab;
	for (int32 i = 0; i < TabPages.Num(); ++i)
	{
		if (TabPages[i].IsValid())
		{
			TabPages[i]->SetVisibility(
				static_cast<ETab>(i) == Tab ? EVisibility::Visible : EVisibility::Collapsed);
		}
	}
	RefreshTreeHighlight();
}

// ── Пресеты (значения — sandbox USunMaterialManager::ApplyPreset) ───────────

void UMaterialBuilderPanel::ApplySunPreset(int32 Index)
{
	// Таблица: {параметр, значение} — маппинг sandbox-имён на имена наших MID.
	// SetCoronaParameters(Size, Intensity, Streamers); Count = Activity × 20
	// (sandbox: SunspotCount × Activity × 2 при базовом SunspotCount ≈ 10).
	struct FEntry { const TCHAR* Param; float Value; };
	static const TCHAR* PresetNames[6] = {
		TEXT("CalmSun"), TEXT("ActiveSun"), TEXT("SolarMaximum"),
		TEXT("RedDwarf"), TEXT("BlueGiant"), TEXT("RedGiant")
	};
	static const FEntry Presets[6][10] = {
		// CalmSun: T=5778, A=0.1, Corona(2.0, 5.0, 2)
		{ {TEXT("SurfaceTemperature"), 5778.f}, {TEXT("Activity"), 0.1f}, {TEXT("Count"), 2.f},
		  {TEXT("CoronaSize"), 2.f}, {TEXT("CoronaIntensity"), 5.f}, {TEXT("StreamerCount"), 2.f},
		  {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0} },
		// ActiveSun: T=5778, A=0.9, Corona(4.0, 12.0, 6)
		{ {TEXT("SurfaceTemperature"), 5778.f}, {TEXT("Activity"), 0.9f}, {TEXT("Count"), 18.f},
		  {TEXT("CoronaSize"), 4.f}, {TEXT("CoronaIntensity"), 12.f}, {TEXT("StreamerCount"), 6.f},
		  {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0} },
		// SolarMaximum: T=5800, A=1.0, Corona(5.0, 15.0, 8)
		{ {TEXT("SurfaceTemperature"), 5800.f}, {TEXT("Activity"), 1.f}, {TEXT("Count"), 20.f},
		  {TEXT("CoronaSize"), 5.f}, {TEXT("CoronaIntensity"), 15.f}, {TEXT("StreamerCount"), 8.f},
		  {nullptr, 0}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0} },
		// RedDwarf: T=3200, A=0.7, Corona(1.5, 3.0, 1), Emissive=15
		{ {TEXT("SurfaceTemperature"), 3200.f}, {TEXT("Activity"), 0.7f}, {TEXT("Count"), 14.f},
		  {TEXT("CoronaSize"), 1.5f}, {TEXT("CoronaIntensity"), 3.f}, {TEXT("StreamerCount"), 1.f},
		  {TEXT("EmissiveIntensity"), 15.f}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0} },
		// BlueGiant: T=25000, A=0.3, Corona(6.0, 20.0, 4), Emissive=150
		{ {TEXT("SurfaceTemperature"), 25000.f}, {TEXT("Activity"), 0.3f}, {TEXT("Count"), 6.f},
		  {TEXT("CoronaSize"), 6.f}, {TEXT("CoronaIntensity"), 20.f}, {TEXT("StreamerCount"), 4.f},
		  {TEXT("EmissiveIntensity"), 150.f}, {nullptr, 0}, {nullptr, 0}, {nullptr, 0} },
		// RedGiant: T=3500, A=0.2, Corona(8.0, 4.0, 2), Emissive=30, GranulationScale=15
		{ {TEXT("SurfaceTemperature"), 3500.f}, {TEXT("Activity"), 0.2f}, {TEXT("Count"), 4.f},
		  {TEXT("CoronaSize"), 8.f}, {TEXT("CoronaIntensity"), 4.f}, {TEXT("StreamerCount"), 2.f},
		  {TEXT("EmissiveIntensity"), 30.f}, {TEXT("GranulationScale"), 15.f}, {nullptr, 0}, {nullptr, 0} },
	};

	if (Index < 0 || Index >= 6)
	{
		return;
	}

	USunStarVisualComponent* Comp = Star.Get();
	for (const FEntry& E : Presets[Index])
	{
		if (!E.Param)
		{
			continue;
		}
		const FName P(E.Param);

		// шаг 1: во все MID звезды
		if (Comp)
		{
			Comp->SetMaterialScalar(P, E.Value);
		}

		// шаг 2: синхронизация слайдера (если параметр отображается в панели)
		for (FSliderRow& Row : Sliders)
		{
			if (Row.Param == P && static_cast<int32>(Row.RowTab) < static_cast<int32>(ETab::SurfaceOld) && Row.Value.IsValid())
			{
				*Row.Value = E.Value;
				Row.LastT = ValueToT(Row, E.Value);
				if (Row.Slider.IsValid())
				{
					Row.Slider->SetValue(Row.LastT);
				}
				if (Row.ValueLabel.IsValid())
				{
					Row.ValueLabel->SetText(FText::FromString(FormatValue(Row, E.Value)));
				}
				break;
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("[MaterialBuilder] Preset applied: %s"), PresetNames[Index]);
}

// ── Save/Load состояния (JSON, фиксированный файл) ───────────────────────────

FString UMaterialBuilderPanel::GetStatePath() const
{
	return FPaths::ProjectDir() / TEXT("SunState.json");
}

FString UMaterialBuilderPanel::StateKey(const FSliderRow& R)
{
	const FString P = R.Param.ToString();
	// legacy-строки (Hellion Old) — свой неймспейс: имена MID совпадают с новыми
	return static_cast<int32>(R.RowTab) >= static_cast<int32>(ETab::SurfaceOld)
		? FString(TEXT("Old.")) + P : P;
}

void UMaterialBuilderPanel::SaveState()
{
	TSharedRef<FJsonObject> Root = MakeShared<FJsonObject>();
	Root->SetNumberField(TEXT("v"), 1);

	TSharedRef<FJsonObject> Params = MakeShared<FJsonObject>();
	int32 NumParams = 0;
	for (const FSliderRow& R : Sliders)
	{
		if (R.Param.IsNone() || !R.Value.IsValid())
		{
			continue;
		}
		Params->SetNumberField(StateKey(R), (double)*R.Value);
		++NumParams;
	}
	Root->SetObjectField(TEXT("params"), Params);

	TSharedRef<FJsonObject> CheckObj = MakeShared<FJsonObject>();
	int32 NumChecks = 0;
	for (const FCheckRow& C : Checks)
	{
		if (!C.Label.IsEmpty())
		{
			CheckObj->SetBoolField(C.Label, C.bLast);
			++NumChecks;
		}
	}
	Root->SetObjectField(TEXT("checks"), CheckObj);

	FString Out;
	const TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> Writer =
		TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&Out);
	FJsonSerializer::Serialize(Root, Writer);

	const FString Path = GetStatePath();
	if (FFileHelper::SaveStringToFile(Out, *Path))
	{
		UE_LOG(LogTemp, Log, TEXT("[MaterialBuilder] Saved %d params, %d checks -> %s"),
			NumParams, NumChecks, *Path);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("[MaterialBuilder] Save failed: %s"), *Path);
	}
}

void UMaterialBuilderPanel::LoadState()
{
	const FString Path = GetStatePath();
	FString In;
	if (!FFileHelper::LoadFileToString(In, *Path))
	{
		UE_LOG(LogTemp, Warning, TEXT("[MaterialBuilder] Load: file not found: %s"), *Path);
		return;
	}

	TSharedPtr<FJsonObject> Root;
	const TSharedRef<TJsonReader<TCHAR>> Reader = TJsonReaderFactory<TCHAR>::Create(In);
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("[MaterialBuilder] Load: JSON parse failed: %s"), *Path);
		return;
	}

	int32 NumParams = 0;
	if (Root->HasTypedField<EJson::Object>(TEXT("params")))
	{
		const TSharedPtr<FJsonObject> Params = Root->GetObjectField(TEXT("params"));
		for (const TPair<FString, TSharedPtr<FJsonValue>>& KV : Params->Values)
		{
			double V = 0.0;
			if (!KV.Value.IsValid() || !KV.Value->TryGetNumber(V))
			{
				continue;
			}
			for (FSliderRow& R : Sliders)
			{
				if (R.Param.IsNone() || !R.Value.IsValid() || StateKey(R) != KV.Key)
				{
					continue;
				}
				*R.Value = (float)V;
				R.LastT = ValueToT(R, (float)V);
				if (R.Slider.IsValid())
				{
					R.Slider->SetValue(R.LastT);
				}
				if (R.ValueLabel.IsValid())
				{
					R.ValueLabel->SetText(FText::FromString(FormatValue(R, (float)V)));
				}
				R.Apply((float)V);
				++NumParams;
				break;
			}
		}
	}

	int32 NumChecks = 0;
	if (Root->HasTypedField<EJson::Object>(TEXT("checks")))
	{
		const TSharedPtr<FJsonObject> CheckObj = Root->GetObjectField(TEXT("checks"));
		for (const TPair<FString, TSharedPtr<FJsonValue>>& KV : CheckObj->Values)
		{
			bool bV = false;
			if (!KV.Value.IsValid() || !KV.Value->TryGetBool(bV))
			{
				continue;
			}
			for (FCheckRow& C : Checks)
			{
				if (C.Label != KV.Key)
				{
					continue;
				}
				C.bLast = bV;
				if (C.Box.IsValid())
				{
					C.Box->SetIsChecked(bV);
				}
				C.Apply(bV);
				++NumChecks;
				break;
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("[MaterialBuilder] Loaded %d params, %d checks from %s"),
		NumParams, NumChecks, *Path);
}

// ── Страницы вкладок ─────────────────────────────────────────────────────────

TSharedRef<SWidget> UMaterialBuilderPanel::BuildTabPage(ETab Tab)
{
	BuildingTab = Tab;
	USunStarVisualComponent* S = Star.Get();
	const FSunStarVisualConfig C = S ? S->GetConfig() : FSunStarVisualConfig();

	TWeakObjectPtr<USunStarVisualComponent> W = Star;

	// Писатель одного scalar-параметра во все MID звезды
	auto Scalar = [W](const TCHAR* Param)
	{
		return [W, Param](float V)
		{
			if (USunStarVisualComponent* Comp = W.Get())
			{
				Comp->SetMaterialScalar(FName(Param), V);
			}
		};
	};

	// Колонки страницы
	TSharedRef<SVerticalBox> L = SNew(SVerticalBox);
	TSharedRef<SVerticalBox> R = SNew(SVerticalBox);
	auto AddL = [&L](TSharedRef<SWidget> Wg) { L->AddSlot().AutoHeight().Padding(0, 2)[Wg]; };
	auto AddR = [&R](TSharedRef<SWidget> Wg) { R->AddSlot().AutoHeight().Padding(0, 2)[Wg]; };

	switch (Tab)
	{
	// ── Фотосфера: Mat_Granulation + Sunspots + LimbDarkening + Blackbody ──
	case ETab::Surface:
		AddL(SectionHeader(TEXT("ФОТОСФЕРА (Mat_Granulation…)")));
		AddL(AddSliderRow(TEXT("Температура"), 2500.f, 12000.f, false,
			C.SurfaceTemperature, EValueFmt::Dec0, TEXT(" K"),
			Scalar(TEXT("SurfaceTemperature")), TEXT("SurfaceTemperature")));
		AddL(AddSliderRow(TEXT("Грануляция: масштаб"), 0.2f, 4.0f, true,
			C.GranulationScale, EValueFmt::Dec2, TEXT("×"),
			Scalar(TEXT("GranulationScale")), TEXT("GranulationScale")));
		AddL(AddSliderRow(TEXT("Грануляция: контраст"), 0.0f, 1.0f, false,
			C.GranulationContrast, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("GranulationContrast")), TEXT("GranulationContrast")));
		AddL(AddSliderRow(TEXT("Грануляция: скорость"), 0.0f, 5.0f, false,
			0.8f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("GranulationSpeed")), TEXT("GranulationSpeed")));
		AddL(AddSliderRow(TEXT("Пятен на диске"), 0.0f, 50.0f, false,
			5.0f, EValueFmt::Dec0, TEXT(""),
			Scalar(TEXT("Count")), TEXT("Count")));
		AddL(AddSliderRow(TEXT("Размер пятен"), 0.0f, 1.0f, false,
			0.03f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("Size")), TEXT("Size")));
		AddL(AddSliderRow(TEXT("Темнота пятен"), 0.0f, 1.0f, false,
			1.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("Darkness")), TEXT("Darkness")));

		AddR(AddSliderRow(TEXT("Факулы"), 0.0f, 2.0f, false,
			0.5f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("FaculaeIntensity")), TEXT("FaculaeIntensity")));
		AddR(AddSliderRow(TEXT("Пенумбра (доля)"), 0.0f, 4.0f, false,
			1.5f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("PenumbraRatio")), TEXT("PenumbraRatio")));
		AddR(AddSliderRow(TEXT("Затемнение края"), 0.0f, 1.0f, false,
			0.6f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("LimbDarkeningStrength")), TEXT("LimbDarkeningStrength")));
		AddR(AddSliderRow(TEXT("Активность (сол. пятна)"), 0.0f, 1.0f, false,
			0.5f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("Activity")), TEXT("Activity")));
		AddR(AddSliderRow(TEXT("Яркость (Emissive)"), 0.0f, 5.0f, false,
			1.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("EmissiveIntensity")), TEXT("EmissiveIntensity")));
		AddR(AddSliderRow(TEXT("Вращение"), 1.0e-4f, 10.0f, true,
			C.RotationSpeedDegPerSec, EValueFmt::G4, TEXT(" °/с"),
			Scalar(TEXT("RotationSpeed")), TEXT("RotationSpeed")));
		break;

	// ── Корона: Mat_Corona ──
	case ETab::Corona:
		AddL(SectionHeader(TEXT("КОРОНА (Mat_Corona)")));
		AddL(AddSliderRow(TEXT("Яркость"), 0.0f, 3.0f, false,
			C.CoronaIntensity, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("CoronaIntensity")), TEXT("CoronaIntensity")));
		AddL(AddSliderRow(TEXT("Охват (радиусы)"), 1.0f, 6.0f, false,
			C.CoronaExtent, EValueFmt::Dec2, TEXT("×"),
			Scalar(TEXT("CoronaSize")), TEXT("CoronaSize")));
		AddL(AddSliderRow(TEXT("Потоки (streamers)"), 0.0f, 50.0f, false,
			8.0f, EValueFmt::Dec0, TEXT(""),
			Scalar(TEXT("StreamerCount")), TEXT("StreamerCount")));
		AddL(AddSliderRow(TEXT("Длина потоков"), 0.0f, 4.0f, false,
			2.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("StreamerLength")), TEXT("StreamerLength")));
		AddL(AddSliderRow(TEXT("Ширина потоков"), 0.0f, 2.0f, false,
			0.3f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("StreamerWidth")), TEXT("StreamerWidth")));
		AddL(AddSliderRow(TEXT("Петли (loops)"), 0.0f, 20.0f, false,
			6.0f, EValueFmt::Dec0, TEXT(""),
			Scalar(TEXT("LoopCount")), TEXT("LoopCount")));

		AddR(AddSliderRow(TEXT("Высота петель"), 0.0f, 4.0f, false,
			0.5f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("LoopHeight")), TEXT("LoopHeight")));
		AddR(AddSliderRow(TEXT("Спад K (KFalloff)"), 0.0f, 5.0f, false,
			2.5f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("KFalloff")), TEXT("KFalloff")));
		AddR(AddSliderRow(TEXT("Спад F (FFalloff)"), 0.0f, 5.0f, false,
			3.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("FFalloff")), TEXT("FFalloff")));
		AddR(AddSliderRow(TEXT("Турбулентность"), 0.0f, 1.0f, false,
			0.5f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("Turbulence")), TEXT("Turbulence")));
		AddR(AddSliderRow(TEXT("Активность"), 0.0f, 1.0f, false,
			0.5f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("Activity")), TEXT("Activity")));
		break;

	// ── Хромосфера: Mat_Chromosphere ──
	case ETab::Chromosphere:
		AddL(SectionHeader(TEXT("ХРОМОСФЕРА (Mat_Chromosphere)")));
		AddL(AddSliderRow(TEXT("Яркость"), 0.0f, 30.0f, false,
			C.ChromosphereIntensity, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("ChromosphereIntensity")), TEXT("ChromosphereIntensity")));
		AddL(AddSliderRow(TEXT("Шкала спикул"), 0.0f, 300.0f, false,
			80.0f, EValueFmt::Dec0, TEXT(""),
			Scalar(TEXT("SpiculeScale")), TEXT("SpiculeScale")));

		AddR(AddSliderRow(TEXT("Высота спикул"), 0.0f, 1.0f, false,
			0.03f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("SpiculeHeight")), TEXT("SpiculeHeight")));
		break;

	// ── Протуберанцы: Mat_Prominences ──
	case ETab::Prominence:
		AddL(SectionHeader(TEXT("ПРОТУБЕРАНЦЫ (Mat_Prominences)")));
		AddL(AddSliderRow(TEXT("Яркость"), 0.0f, 30.0f, false,
			C.ProminenceIntensity, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("ProminenceIntensity")), TEXT("ProminenceIntensity")));
		AddL(AddSliderRow(TEXT("Скорость плазмы"), 0.0f, 5.0f, false,
			0.1f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("PlasmaSpeed")), TEXT("PlasmaSpeed")));
		AddL(AddSliderRow(TEXT("Шкала (PlasmaScale)"), 0.0f, 100.0f, false,
			5.0f, EValueFmt::Dec0, TEXT(""),
			Scalar(TEXT("PlasmaScale")), TEXT("PlasmaScale")));

		AddR(AddSliderRow(TEXT("Толщина"), 0.0f, 1.0f, false,
			0.3f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("Thickness")), TEXT("Thickness")));
		AddR(AddSliderRow(TEXT("Турбулентность"), 0.0f, 1.0f, false,
			0.4f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("Turbulence")), TEXT("Turbulence")));
		break;

	// ── Оптика: Mat_GodRays + Mat_LensFlare ──
	case ETab::Optical:
		AddL(SectionHeader(TEXT("ОПТИКА (Mat_GodRays + Mat_LensFlare)")));
		AddL(AddSliderRow(TEXT("GodRay (лучи)"), 0.0f, 3.0f, false,
			C.GodRayIntensity, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("GodRayIntensity")), TEXT("GodRayIntensity")));
		AddL(AddSliderRow(TEXT("Яркость блика"), 0.0f, 300.0f, false,
			1.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("FlareIntensity")), TEXT("FlareIntensity")));
		AddL(AddSliderRow(TEXT("Призраки (Ghost)"), 0.0f, 10.0f, false,
			4.0f, EValueFmt::Dec0, TEXT(""),
			Scalar(TEXT("GhostCount")), TEXT("GhostCount")));
		AddL(AddSliderRow(TEXT("Шаг призраков"), 0.0f, 1.0f, false,
			0.6f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("GhostSpacing")), TEXT("GhostSpacing")));
		AddL(AddSliderRow(TEXT("Гало: радиус"), 0.0f, 3.0f, false,
			0.35f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("HaloRadius")), TEXT("HaloRadius")));

		AddR(AddSliderRow(TEXT("Гало: толщина"), 0.0f, 1.0f, false,
			0.1f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("HaloThickness")), TEXT("HaloThickness")));
		AddR(AddSliderRow(TEXT("Хроматика"), 0.0f, 0.5f, false,
			0.01f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("ChromaticAberration")), TEXT("ChromaticAberration")));
		AddR(AddSliderRow(TEXT("Лучи: затухание"), 0.0f, 1.0f, false,
			0.96f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("RayDecay")), TEXT("RayDecay")));
		AddR(AddSliderRow(TEXT("Лучи: плотность"), 0.0f, 3.0f, false,
			0.9f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("RayDensity")), TEXT("RayDensity")));
		AddR(AddSliderRow(TEXT("Лучи: выборок"), 0.0f, 100.0f, false,
			48.0f, EValueFmt::Dec0, TEXT(""),
			Scalar(TEXT("RaySamples")), TEXT("RaySamples")));
		break;

	// ── Glow: Mat_Glow (5-я сфера) ──
	case ETab::Glow:
		AddL(SectionHeader(TEXT("GLOW (Mat_Glow, 5-я сфера)")));
		AddL(AddSliderRow(TEXT("Яркость"), 0.0f, 30.0f, false,
			10.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("GlowIntensity")), TEXT("GlowIntensity")));

		AddR(AddSliderRow(TEXT("Спад (Falloff)"), 0.0f, 10.0f, false,
			3.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("GlowFalloff")), TEXT("GlowFalloff")));
		break;

	// ── Flare: Mat_Flare (сфера ~1.001×) ──
	case ETab::Flare:
		AddL(SectionHeader(TEXT("FLARE (Mat_Flare, сфера 1.001×)")));
		AddL(AddSliderRow(TEXT("Яркость"), 0.0f, 300.0f, false,
			1.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("FlareIntensity")), TEXT("FlareIntensity")));
		AddL(AddSliderRow(TEXT("Размер"), 0.0f, 0.5f, false,
			0.05f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("FlareSize")), TEXT("FlareSize")));

		AddR(AddSliderRow(TEXT("Фаза"), 0.0f, 1.0f, false,
			0.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("FlarePhase")), TEXT("FlarePhase")));
		AddR(AddSliderRow(TEXT("Лента (Ribbon)"), 0.0f, 2.0f, false,
			0.15f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("FlareRibbonLength")), TEXT("FlareRibbonLength")));
		break;

	// ── CME: Mat_CME (без меша, частицы Niagara) ──
	case ETab::CME:
		AddL(SectionHeader(TEXT("CME (Mat_CME, без меша)")));
		AddL(AddSliderRow(TEXT("Яркость"), 0.0f, 100.0f, false,
			25.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("CMEIntensity")), TEXT("CMEIntensity")));
		AddL(AddSliderRow(TEXT("Скорость"), 0.0f, 5.0f, false,
			1.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("CMESpeed")), TEXT("CMESpeed")));
		AddL(AddSliderRow(TEXT("Разброс"), 0.0f, 3.0f, false,
			0.5f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("CMESpread")), TEXT("CMESpread")));

		AddR(AddSliderRow(TEXT("Фаза"), 0.0f, 1.0f, false,
			0.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("CMEPhase")), TEXT("CMEPhase")));
		AddR(AddSliderRow(TEXT("Фронт ударной волны"), 0.0f, 10.0f, false,
			2.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("ShockFrontIntensity")), TEXT("ShockFrontIntensity")));
		AddR(AddSliderRow(TEXT("Канат (FluxRope)"), 0.0f, 1.0f, false,
			1.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("FluxRopeVisibility")), TEXT("FluxRopeVisibility")));
		break;

	// ── SolarWind: Mat_SolarWind (материал частиц) ──
	case ETab::SolarWind:
		AddL(SectionHeader(TEXT("SOLARWIND (Mat_SolarWind, частицы)")));
		AddL(AddSliderRow(TEXT("Яркость"), 0.0f, 5.0f, false,
			1.0f, EValueFmt::Dec2, TEXT(""),
			Scalar(TEXT("Intensity")), TEXT("Intensity")));
		break;

	// ── Debug: Mat_Debug + DistanceLOD ──
	case ETab::Debug:
	{
		AddL(SectionHeader(TEXT("DEBUG (Mat_Debug)")));
		AddL(AddSliderRow(TEXT("Режим (0–6)"), 0.0f, 6.0f, false,
			0.0f, EValueFmt::Dec0, TEXT(""),
			Scalar(TEXT("DebugMode")), TEXT("DebugMode")));
		AddL(SNew(STextBlock)
			.Text(FText::FromString(TEXT("0 нет · 1 деталь · 2 октавы · 3 UV\n4 шум · 5 грануляция · 6 прочерк")))
			.Font(PanelFont(TEXT("Regular"), 10))
			.ColorAndOpacity(kDimColor));

		AddR(SectionHeader(TEXT("DISTANCE LOD")));
		AddR(AddSliderRow(TEXT("LOD: ближе (м)"), 1.0e6f, 1.0e12f, true,
			1.0e10f, EValueFmt::Exp3, TEXT(""),
			Scalar(TEXT("LODNear")), TEXT("LODNear")));
		AddR(AddSliderRow(TEXT("LOD: дальше (м)"), 1.0e7f, 1.0e13f, true,
			1.0e11f, EValueFmt::Exp3, TEXT(""),
			Scalar(TEXT("LODFar")), TEXT("LODFar")));
		break;
	}

	// ── Система: свет, геометрия, PP, видимость (R3.6a) ──
	case ETab::System:
	{
		// Пресеты (sandbox USunMaterialManager::ApplyPreset) — сверху слева.
		AddL(SectionHeader(TEXT("ПРЕСЕТЫ (песочница)")));
		AddL(SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().FillWidth(1.0f).Padding(0, 0, 4, 0)
				[
					SNew(SButton).ContentPadding(FMargin(6, 3))
					.OnClicked_Lambda([this]() { ApplySunPreset(0); return FReply::Handled(); })
					[SNew(STextBlock).Text(FText::FromString(TEXT("CalmSun")))
						.Font(PanelFont(TEXT("Regular"), 10))]
				]
				+ SHorizontalBox::Slot().FillWidth(1.0f).Padding(0, 0, 4, 0)
				[
					SNew(SButton).ContentPadding(FMargin(6, 3))
					.OnClicked_Lambda([this]() { ApplySunPreset(1); return FReply::Handled(); })
					[SNew(STextBlock).Text(FText::FromString(TEXT("ActiveSun")))
						.Font(PanelFont(TEXT("Regular"), 10))]
				]
				+ SHorizontalBox::Slot().FillWidth(1.0f)
				[
					SNew(SButton).ContentPadding(FMargin(6, 3))
					.OnClicked_Lambda([this]() { ApplySunPreset(2); return FReply::Handled(); })
					[SNew(STextBlock).Text(FText::FromString(TEXT("SolarMaximum")))
						.Font(PanelFont(TEXT("Regular"), 10))]
				]
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().FillWidth(1.0f).Padding(0, 0, 4, 0)
				[
					SNew(SButton).ContentPadding(FMargin(6, 3))
					.OnClicked_Lambda([this]() { ApplySunPreset(3); return FReply::Handled(); })
					[SNew(STextBlock).Text(FText::FromString(TEXT("RedDwarf")))
						.Font(PanelFont(TEXT("Regular"), 10))]
				]
				+ SHorizontalBox::Slot().FillWidth(1.0f).Padding(0, 0, 4, 0)
				[
					SNew(SButton).ContentPadding(FMargin(6, 3))
					.OnClicked_Lambda([this]() { ApplySunPreset(4); return FReply::Handled(); })
					[SNew(STextBlock).Text(FText::FromString(TEXT("BlueGiant")))
						.Font(PanelFont(TEXT("Regular"), 10))]
				]
				+ SHorizontalBox::Slot().FillWidth(1.0f)
				[
					SNew(SButton).ContentPadding(FMargin(6, 3))
					.OnClicked_Lambda([this]() { ApplySunPreset(5); return FReply::Handled(); })
					[SNew(STextBlock).Text(FText::FromString(TEXT("RedGiant")))
						.Font(PanelFont(TEXT("Regular"), 10))]
				]
			]);

		const bool bLightOn = S && S->GetSunLight() && S->GetSunLight()->IsVisible();
		const bool bSurfV   = S && S->GetSurfaceMesh()     && S->GetSurfaceMesh()->IsVisible();
		const bool bChromoV = S && S->GetChromosphereMesh() && S->GetChromosphereMesh()->IsVisible();
		const bool bPromV   = S && S->GetProminenceMesh()   && S->GetProminenceMesh()->IsVisible();
		const bool bCoronaV = S && S->GetCoronaMesh()       && S->GetCoronaMesh()->IsVisible();
		const bool bGlowV   = S && S->GetGlowMesh()         && S->GetGlowMesh()->IsVisible();
		const bool bFlareV  = S && S->GetFlareMesh()        && S->GetFlareMesh()->IsVisible();

		// Геометрия: общий вызов SetShellScales со всеми шестью значениями
		auto ApplyShells = [this, W]()
		{
			if (USunStarVisualComponent* Comp = W.Get())
			{
				Comp->SetShellScales(SurfaceScale, ShellChromo, ShellProm, ShellCorona, ShellGlow, ShellFlare);
			}
		};

		AddL(SectionHeader(TEXT("СВЕТ")));
		AddL(AddSliderRow(TEXT("Интенсивность"), 1.0e12f, 1.0e22f, true,
			(float)C.LightIntensity, EValueFmt::Exp3, TEXT(" cd"),
			[W](float V)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UPointLightComponent* L = Comp->GetSunLight())
					{
						L->SetIntensity(V);
					}
				}
			}, TEXT("LightIntensity")));
		AddL(AddSliderRow(TEXT("Радиус затухания"), 1.0e6f, 1.0e22f, true,
			(float)C.LightAttenuationRadius, EValueFmt::Exp3, TEXT(""),
			[W](float V)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UPointLightComponent* L = Comp->GetSunLight())
					{
						L->SetAttenuationRadius(V);
					}
				}
			}, TEXT("LightAttenuationRadius")));
		AddL(AddCheckRow(TEXT("Свет включён"), bLightOn,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UPointLightComponent* L = Comp->GetSunLight())
					{
						L->SetVisibility(b);
					}
				}
			}));
		AddL(AddCheckRow(TEXT("Тени от света"), C.bLightCastShadows,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UPointLightComponent* L = Comp->GetSunLight())
					{
						L->SetCastShadows(b);
					}
				}
			}));

		AddL(SectionHeader(TEXT("ГЕОМЕТРИЯ (масштабы оболочек)")));
		AddL(AddSliderRow(TEXT("Фотосфера"), 0.1f, 2.0f, false,
			SurfaceScale, EValueFmt::Dec2, TEXT("×"),
			[this, ApplyShells](float V)
			{
				SurfaceScale = V;
				ApplyShells();
			}, TEXT("ShellSurface")));
		AddL(AddSliderRow(TEXT("Хромосфера"), 1.0f, 1.35f, false,
			ShellChromo, EValueFmt::Dec2, TEXT("×"),
			[this, ApplyShells](float V)
			{
				ShellChromo = V;
				ApplyShells();
			}, TEXT("ShellChromo")));
		AddL(AddSliderRow(TEXT("Протуберанцы"), 1.0f, 2.5f, false,
			ShellProm, EValueFmt::Dec2, TEXT("×"),
			[this, ApplyShells](float V)
			{
				ShellProm = V;
				ApplyShells();
			}, TEXT("ShellProm")));
		AddL(AddSliderRow(TEXT("Корона"), 1.1f, 4.0f, false,
			ShellCorona, EValueFmt::Dec2, TEXT("×"),
			[this, ApplyShells](float V)
			{
				ShellCorona = V;
				ApplyShells();
			}, TEXT("ShellCorona")));
		AddL(AddSliderRow(TEXT("Glow"), 1.5f, 5.0f, false,
			ShellGlow, EValueFmt::Dec2, TEXT("×"),
			[this, ApplyShells](float V)
			{
				ShellGlow = V;
				ApplyShells();
			}, TEXT("ShellGlow")));
		AddL(AddSliderRow(TEXT("Flare"), 0.99f, 1.05f, false,
			ShellFlare, EValueFmt::Dec2, TEXT("×"),
			[this, ApplyShells](float V)
			{
				ShellFlare = V;
				ApplyShells();
			}, TEXT("ShellFlare")));

		AddR(SectionHeader(TEXT("ПОСТ-ПРОЦЕСС")));
		AddR(AddCheckRow(TEXT("Пост-процесс солнца"), C.bEnablePostProcess,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					Comp->SetPostProcessEnabled(b);
				}
			}));

		AddR(SectionHeader(TEXT("ВИДИМОСТЬ ОБОЛОЧЕК")));
		AddR(AddCheckRow(TEXT("Фотосфера"), bSurfV,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UStaticMeshComponent* M = Comp->GetSurfaceMesh())
					{
						M->SetVisibility(b);
					}
				}
			}));
		AddR(AddCheckRow(TEXT("Хромосфера"), bChromoV,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UStaticMeshComponent* M = Comp->GetChromosphereMesh())
					{
						M->SetVisibility(b);
					}
				}
			}));
		AddR(AddCheckRow(TEXT("Протуберанцы"), bPromV,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UStaticMeshComponent* M = Comp->GetProminenceMesh())
					{
						M->SetVisibility(b);
					}
				}
			}));
		AddR(AddCheckRow(TEXT("Корона"), bCoronaV,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UStaticMeshComponent* M = Comp->GetCoronaMesh())
					{
						M->SetVisibility(b);
					}
				}
			}));
		AddR(AddCheckRow(TEXT("Glow"), bGlowV,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UStaticMeshComponent* M = Comp->GetGlowMesh())
					{
						M->SetVisibility(b);
					}
				}
			}));
		AddR(AddCheckRow(TEXT("Flare"), bFlareV,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UStaticMeshComponent* M = Comp->GetFlareMesh())
					{
						M->SetVisibility(b);
					}
				}
			}));
		break;
	}

	// ══ Legacy-страницы (Hellion Old) — пишут только в Legacy-MID ══

	case ETab::SurfaceOld:
	{
		auto LegacyScalar = [W](const TCHAR* Param)
		{
			return [W, Param](float V)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					Comp->SetMaterialLegacyScalar(FName(Param), V);
				}
			};
		};
		AddL(SectionHeader(TEXT("ФОТОСФЕРА OLD (Custom/Surface.ush)")));
		AddL(AddSliderRow(TEXT("Температура"), 2500.f, 12000.f, false,
			(float)C.SurfaceTemperature, EValueFmt::Dec0, TEXT(" K"),
			LegacyScalar(TEXT("SurfaceTemperature")), TEXT("SurfaceTemperature")));
		AddL(AddSliderRow(TEXT("Грануляция: масштаб"), 0.2f, 4.0f, true,
			(float)C.GranulationScale, EValueFmt::Dec2, TEXT(""),
			LegacyScalar(TEXT("GranulationScale")), TEXT("GranulationScale")));
		AddL(AddSliderRow(TEXT("Грануляция: контраст"), 0.0f, 1.0f, false,
			(float)C.GranulationContrast, EValueFmt::Dec2, TEXT(""),
			LegacyScalar(TEXT("GranulationContrast")), TEXT("GranulationContrast")));
		AddL(AddSliderRow(TEXT("Вращение"), 1.0e-4f, 10.0f, true,
			(float)C.RotationSpeedDegPerSec, EValueFmt::G4, TEXT(" °/s"),
			LegacyScalar(TEXT("RotationSpeed")), TEXT("RotationSpeed")));
		AddL(AddSliderRow(TEXT("Гранулы: скорость жизни"), 0.0f, 0.5f, false,
			0.05f, EValueFmt::Dec2, TEXT("/s"),
			LegacyScalar(TEXT("GranSpeed")), TEXT("GranSpeed")));
		break;
	}

	case ETab::CoronaOld:
	{
		auto LegacyScalar = [W](const TCHAR* Param)
		{
			return [W, Param](float V)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					Comp->SetMaterialLegacyScalar(FName(Param), V);
				}
			};
		};
		AddL(SectionHeader(TEXT("КОРОНА OLD (Custom/Corona.ush)")));
		AddL(AddSliderRow(TEXT("Яркость"), 0.0f, 3.0f, false,
			(float)C.CoronaIntensity, EValueFmt::Dec2, TEXT(""),
			LegacyScalar(TEXT("CoronaIntensity")), TEXT("CoronaIntensity")));
		AddL(AddSliderRow(TEXT("Охват (радиусы)"), 1.0f, 6.0f, false,
			(float)C.CoronaExtent, EValueFmt::Dec2, TEXT(""),
			LegacyScalar(TEXT("CoronaExtent")), TEXT("CoronaExtent")));
		AddL(AddSliderRow(TEXT("Температура короны"), 1.0e5f, 1.0e7f, true,
			(float)C.CoronaTemperature, EValueFmt::Exp3, TEXT(" K"),
			LegacyScalar(TEXT("CoronaTemperature")), TEXT("CoronaTemperature")));
		break;
	}

	case ETab::ChromosphereOld:
	{
		auto LegacyScalar = [W](const TCHAR* Param)
		{
			return [W, Param](float V)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					Comp->SetMaterialLegacyScalar(FName(Param), V);
				}
			};
		};
		AddL(SectionHeader(TEXT("ХРОМОСФЕРА OLD (Custom/Chromosphere.ush)")));
		AddL(AddSliderRow(TEXT("Яркость"), 0.0f, 30.0f, false,
			(float)C.ChromosphereIntensity, EValueFmt::Dec2, TEXT(""),
			LegacyScalar(TEXT("ChromosphereIntensity")), TEXT("ChromosphereIntensity")));
		break;
	}

	case ETab::ProminenceOld:
	{
		auto LegacyScalar = [W](const TCHAR* Param)
		{
			return [W, Param](float V)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					Comp->SetMaterialLegacyScalar(FName(Param), V);
				}
			};
		};
		AddL(SectionHeader(TEXT("ПРОТУБЕРАНЦЫ OLD (Custom/Prominence.ush)")));
		AddL(AddSliderRow(TEXT("Яркость"), 0.0f, 30.0f, false,
			(float)C.ProminenceIntensity, EValueFmt::Dec2, TEXT(""),
			LegacyScalar(TEXT("ProminenceIntensity")), TEXT("ProminenceIntensity")));
		break;
	}

	case ETab::OpticalOld:
	{
		auto LegacyScalar = [W](const TCHAR* Param)
		{
			return [W, Param](float V)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					Comp->SetMaterialLegacyScalar(FName(Param), V);
				}
			};
		};
		AddL(SectionHeader(TEXT("ОПТИКА OLD (Custom/Optical.ush)")));
		AddL(AddSliderRow(TEXT("GodRay (лучи)"), 0.0f, 3.0f, false,
			(float)C.GodRayIntensity, EValueFmt::Dec2, TEXT(""),
			LegacyScalar(TEXT("GodRayIntensity")), TEXT("GodRayIntensity")));
		break;
	}

	case ETab::SystemOld:
	{
		// Legacy-масштабы оболочек (обычные 1x, отдельное управление)
		auto ApplyLegacyShells = [this, W]()
		{
			if (USunStarVisualComponent* Comp = W.Get())
			{
				Comp->SetLegacyShellScales(LegacySurfaceScale, LegacyChromosphereScale,
					LegacyProminenceScale, LegacyCoronaScale);
			}
		};
		const bool bLPP = C.bEnableLegacyPostProcess;
		USunStarVisualComponent* S0 = W.Get();
		const bool bLSurfV = S0 && S0->GetLegacySurfaceMesh()     && S0->GetLegacySurfaceMesh()->IsVisible();
		const bool bLChromoV = S0 && S0->GetLegacyChromosphereMesh() && S0->GetLegacyChromosphereMesh()->IsVisible();
		const bool bLPromV  = S0 && S0->GetLegacyProminenceMesh() && S0->GetLegacyProminenceMesh()->IsVisible();
		const bool bLCoronaV = S0 && S0->GetLegacyCoronaMesh()     && S0->GetLegacyCoronaMesh()->IsVisible();

		AddL(SectionHeader(TEXT("ГЕОМЕТРИЯ OLD (масштабы оболочек)")));
		AddL(AddSliderRow(TEXT("Фотосфера"), 0.1f, 2.0f, false,
			LegacySurfaceScale, EValueFmt::Dec2, TEXT("×"),
			[this, ApplyLegacyShells](float V)
			{
				LegacySurfaceScale = V;
				ApplyLegacyShells();
			}, TEXT("ShellSurface")));
		AddL(AddSliderRow(TEXT("Хромосфера"), 1.0f, 1.35f, false,
			LegacyChromosphereScale, EValueFmt::Dec2, TEXT("×"),
			[this, ApplyLegacyShells](float V)
			{
				LegacyChromosphereScale = V;
				ApplyLegacyShells();
			}, TEXT("ShellChromo")));
		AddL(AddSliderRow(TEXT("Протуберанцы"), 1.0f, 2.5f, false,
			LegacyProminenceScale, EValueFmt::Dec2, TEXT("×"),
			[this, ApplyLegacyShells](float V)
			{
				LegacyProminenceScale = V;
				ApplyLegacyShells();
			}, TEXT("ShellProm")));
		AddL(AddSliderRow(TEXT("Корона"), 1.1f, 4.0f, false,
			LegacyCoronaScale, EValueFmt::Dec2, TEXT("×"),
			[this, ApplyLegacyShells](float V)
			{
				LegacyCoronaScale = V;
				ApplyLegacyShells();
			}, TEXT("ShellCorona")));

		AddR(SectionHeader(TEXT("ПОСТ-ПРОЦЕСС OLD")));
		AddR(AddCheckRow(TEXT("Старая оптика (PP-old)"), bLPP,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					Comp->SetLegacyPostProcessEnabled(b);
				}
			}));

		AddR(SectionHeader(TEXT("ВИДИМОСТЬ OLD-ОБОЛОЧЕК")));
		AddR(AddCheckRow(TEXT("Фотосфера Old"), bLSurfV,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UStaticMeshComponent* M = Comp->GetLegacySurfaceMesh())
					{
						M->SetVisibility(b);
					}
				}
			}));
		AddR(AddCheckRow(TEXT("Хромосфера Old"), bLChromoV,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UStaticMeshComponent* M = Comp->GetLegacyChromosphereMesh())
					{
						M->SetVisibility(b);
					}
				}
			}));
		AddR(AddCheckRow(TEXT("Протуберанцы Old"), bLPromV,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UStaticMeshComponent* M = Comp->GetLegacyProminenceMesh())
					{
						M->SetVisibility(b);
					}
				}
			}));
		AddR(AddCheckRow(TEXT("Корона Old"), bLCoronaV,
			[W](bool b)
			{
				if (USunStarVisualComponent* Comp = W.Get())
				{
					if (UStaticMeshComponent* M = Comp->GetLegacyCoronaMesh())
					{
						M->SetVisibility(b);
					}
				}
			}));
		break;
	}

	case ETab::COUNT:
	default:
		break;
	}

	return TwoColumns(L, R);
}

// ── Корневая сборка ──────────────────────────────────────────────────────────

TSharedRef<SWidget> UMaterialBuilderPanel::BuildContent()
{
	// Страницы: все построены заранее, переключаются Visibility (индекс вкладки
	// живёт в ActiveTab — переживает F1).
	for (int32 i = 0; i < static_cast<int32>(ETab::COUNT); ++i)
	{
		TSharedRef<SWidget> Page = BuildTabPage(static_cast<ETab>(i));
		TabPages.Add(Page);
		Page->SetVisibility(
			static_cast<ETab>(i) == ActiveTab ? EVisibility::Visible : EVisibility::Collapsed);
	}

	TSharedRef<SVerticalBox> RightV = SNew(SVerticalBox);
	for (const TSharedPtr<SWidget>& Page : TabPages)
	{
		RightV->AddSlot().AutoHeight()[Page.ToSharedRef()];
	}

	return SNew(SBox)
		.WidthOverride(920.0f)
		.HeightOverride(780.0f)
	[
		SNew(SBorder)
			.Padding(FMargin(12.0f))
			.BorderBackgroundColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.72f))
		[
			SNew(SVerticalBox)

			// ── шапка ──
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 4)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().FillWidth(1.0f)
				[
					SNew(STextBlock)
					.Text(FText::FromString(TEXT("MATERIAL BUILDER")))
					.Font(PanelFont(TEXT("Bold"), 14))
					.ColorAndOpacity(kAccent)
				]
				+ SHorizontalBox::Slot().AutoWidth()
				[
					SNew(STextBlock)
					.Text(FText::FromString(TEXT("P — закрыть")))
					.Font(PanelFont(TEXT("Regular"), 10))
					.ColorAndOpacity(kDimColor)
				]
			]

			// ── селектор объектов (рисуется сразу; планеты — заглушки) ──
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 6)
			[
				BuildObjectBar()
			]

			// ── дерево слева + содержимое справа ──
			+ SVerticalBox::Slot().FillHeight(1.0f)
			[
				SNew(SHorizontalBox)

				// левая колонка: дерево
				+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 8, 0)
				[
					BuildTree()
				]

				// правая колонка: страницы вкладок (прокрутка)
				+ SHorizontalBox::Slot().FillWidth(1.0f)
				[
					SNew(SBorder)
						.BorderBackgroundColor(FLinearColor(0.08f, 0.09f, 0.11f, 0.6f))
						.Padding(FMargin(8.0f))
					[
						SNew(SScrollBox)
						+ SScrollBox::Slot()
						[
							RightV
						]
					]
				]
			]
		]
	];
}
