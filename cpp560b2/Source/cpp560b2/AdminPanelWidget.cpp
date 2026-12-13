// AdminPanelWidget.cpp — реализация панели админа (см. AdminPanelWidget.h).

#include "AdminPanelWidget.h"

#include "SunStarVisual.h"          // компонент плагина RealisticSun
#include "RocketActor.h"
#include "Engine/World.h"
#include "EngineUtils.h"            // TActorIterator
#include "UObject/UObjectIterator.h"// TObjectIterator
#include "GameFramework/PlayerController.h"
#include "Framework/Application/SlateApplication.h"
#include "Styling/CoreStyle.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Input/SSlider.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "InputCoreTypes.h"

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
}

// ── Жизненный цикл ───────────────────────────────────────────────────────────

void UAdminPanelWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	FindActors();

	// Перехват непривязанных клавиш: в режиме мыши игра не получает ввод,
	// IsInputKeyDown(F1) замерзает — Slate остаётся единственным путём.
	// CreateUObject: делегат сам отвалится при уничтожении виджета.
	FSlateApplication::Get().SetUnhandledKeyDownEventHandler(
		FOnKeyEvent::CreateUObject(this, &UAdminPanelWidget::OnUnhandledKeyDown));
}

void UAdminPanelWidget::NativeDestruct()
{
	if (TickerHandle.IsValid())
	{
		FTSTicker::GetCoreTicker().RemoveTicker(TickerHandle);
		TickerHandle.Reset();
	}
	// Снять свой перехват (пустой делегат = «не перехватываем ничего»).
	FSlateApplication::Get().SetUnhandledKeyDownEventHandler(FOnKeyEvent());
	Super::NativeDestruct();
}

TSharedRef<SWidget> UAdminPanelWidget::RebuildWidget()
{
	Sliders.Empty();
	Checks.Empty();

	FindActors();

	// Тик вне slate: работает даже при Collapsed (F1 скрыл панель).
	if (!TickerHandle.IsValid())
	{
		TickerHandle = FTSTicker::GetCoreTicker().AddTicker(
			FTickerDelegate::CreateUObject(this, &UAdminPanelWidget::TickPanel));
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

	// Стартовое состояние — панель скрыта (F1 откроет её с режимом мыши).
	if (PanelState == EPanelState::Hidden)
	{
		RootPanel->SetVisibility(EVisibility::Collapsed);
	}

	return RootPanel.ToSharedRef();
}

// ── Поиск акторов ────────────────────────────────────────────────────────────

void UAdminPanelWidget::FindActors()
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

bool UAdminPanelWidget::TickPanel(float /*DeltaTime*/)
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

void UAdminPanelWidget::PollSliders()
{
	USunStarVisualComponent* S = Star.Get();
	if (!S)
	{
		return;
	}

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
		R.Apply(V);

		if (R.ValueLabel.IsValid())
		{
			R.ValueLabel->SetText(FText::FromString(FormatValue(R, V)));
		}
	}
}

void UAdminPanelWidget::PollChecks()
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

// ── Режим мыши (F1): весь ввод — указателю ──────────────────────────────────

void UAdminPanelWidget::EnterMouseMode()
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
	// Весь ввод — указателю: игра (мышь NavCam, клавиши, дельта) не получает
	// ничего, Slate получает всё. SetIgnoreMouseInput в UE5.6 нет.
	PC->SetInputMode(FInputModeUIOnly());
}

void UAdminPanelWidget::ExitMouseMode()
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

void UAdminPanelWidget::HandleToggle()
{
	UWorld* W = GetWorld();
	APlayerController* PC = W ? W->GetFirstPlayerController() : nullptr;

	// Два источника F1:
	//  - ввод игры (обычный режим; в режиме мыши он заморожен);
	//  - Slate-перехват непривязанных клавиш (работает всегда).
	// В режиме мыши IsInputKeyDown НЕ опрашиваем: его состояние заморожено
	// на момент входа (F1 ещё зажата) и сломало бы edge-детект.
	bool bDown = bF1SlatePressed;
	bF1SlatePressed = false;
	if (PanelState != EPanelState::Mouse && PC)
	{
		bDown = bDown || PC->IsInputKeyDown(EKeys::F1);
	}

	const bool bPressed = bDown && !bF1WasDown;
	bF1WasDown = bDown;
	if (!bPressed)
	{
		return;
	}

	switch (PanelState)
	{
	case EPanelState::Hidden: // F1 → открыть панель, управление — указателю
		if (RootPanel.IsValid())
		{
			RootPanel->SetVisibility(EVisibility::Visible);
		}
		EnterMouseMode();
		PanelState = EPanelState::Mouse;
		break;

	case EPanelState::Mouse:  // F1 → закрыть панель, управление — ракете
		ExitMouseMode();
		if (RootPanel.IsValid())
		{
			RootPanel->SetVisibility(EVisibility::Collapsed);
		}
		PanelState = EPanelState::Hidden;
		break;
	}
}

FReply UAdminPanelWidget::OnUnhandledKeyDown(const FKeyEvent& KeyEvent)
{
	if (KeyEvent.GetKey() == EKeys::F1)
	{
		bF1SlatePressed = true;
		return FReply::Handled(); // F1 перехвачен
	}
	return FReply::Unhandled();   // чужие клавиши — дальше, как есть
}

// ── Диапазоны: линейный и логарифмический ───────────────────────────────────

float UAdminPanelWidget::TToValue(const FSliderRow& R, float T) const
{
	T = FMath::Clamp(T, 0.0f, 1.0f);
	return R.bLog
		? R.Min * FMath::Pow(R.Max / R.Min, T)
		: FMath::Lerp(R.Min, R.Max, T);
}

float UAdminPanelWidget::ValueToT(const FSliderRow& R, float V) const
{
	V = FMath::Clamp(V, R.Min, R.Max);
	if (R.bLog && R.Min > 0.0f && R.Max > 0.0f)
	{
		return FMath::Clamp(FMath::Loge(V / R.Min) / FMath::Loge(R.Max / R.Min), 0.0f, 1.0f);
	}
	return (R.Max > R.Min) ? (V - R.Min) / (R.Max - R.Min) : 0.0f;
}

FString UAdminPanelWidget::FormatValue(const FSliderRow& R, float V) const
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

// ── Сборка Slate ─────────────────────────────────────────────────────────────

TSharedRef<SWidget> UAdminPanelWidget::SectionHeader(const FString& Title)
{
	return SNew(STextBlock)
		.Text(FText::FromString(Title))
		.Font(PanelFont(TEXT("Bold"), 12))
		.ColorAndOpacity(kSectionColor);
}

TSharedRef<SWidget> UAdminPanelWidget::AddSliderRow(const FString& Label, float InMin, float InMax,
	bool bInLog, float Initial, EValueFmt InFmt, const FString& InUnit,
	TFunction<void(float)> InApply)
{
	FSliderRow R;
	R.Min = InMin;
	R.Max = InMax;
	R.bLog = bInLog;
	R.Fmt = InFmt;
	R.Unit = InUnit;
	R.Apply = MoveTemp(InApply);
	R.LastT = ValueToT(R, Initial);

	R.ValueLabel = SNew(STextBlock)
		.Text(FText::FromString(FormatValue(R, Initial)))
		.Font(PanelFont(TEXT("Regular"), 11))
		.ColorAndOpacity(kValueColor);

	R.Slider = SNew(SSlider)
		.Value(R.LastT);

	const TSharedRef<SSlider> SliderRef = R.Slider.ToSharedRef();
	const TSharedRef<STextBlock> LabelRef = R.ValueLabel.ToSharedRef();

	Sliders.Add(R); // копия — виджеты общие (TSharedPtr), состояние общее

	return SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().FillWidth(0.42f).VAlign(VAlign_Center)
		[
			SNew(STextBlock)
			.Text(FText::FromString(Label))
			.Font(PanelFont(TEXT("Regular"), 11))
			.ColorAndOpacity(FLinearColor::White)
		]
		+ SHorizontalBox::Slot().FillWidth(0.38f).VAlign(VAlign_Center).Padding(6, 0)
		[
			SliderRef
		]
		+ SHorizontalBox::Slot().FillWidth(0.20f).VAlign(VAlign_Center).HAlign(HAlign_Right)
		[
			LabelRef
		];
}

TSharedRef<SWidget> UAdminPanelWidget::AddCheckRow(const FString& Label, bool bInitial,
	TFunction<void(bool)> InApply)
{
	FCheckRow R;
	R.bLast = bInitial;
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

TSharedRef<SWidget> UAdminPanelWidget::BuildContent()
{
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

	// Начальные значения — из конфига звезды (она уже построена к этому моменту)
	const bool bLightOn = S && S->GetSunLight() && S->GetSunLight()->IsVisible();
	const bool bSurfV   = S && S->GetSurfaceMesh()     && S->GetSurfaceMesh()->IsVisible();
	const bool bChromoV = S && S->GetChromosphereMesh() && S->GetChromosphereMesh()->IsVisible();
	const bool bPromV   = S && S->GetProminenceMesh()   && S->GetProminenceMesh()->IsVisible();
	const bool bCoronaV = S && S->GetCoronaMesh()       && S->GetCoronaMesh()->IsVisible();

	return SNew(SBox)
		.WidthOverride(470.0f)
		.HeightOverride(760.0f)
	[
		SNew(SBorder)
			.Padding(FMargin(12.0f))
			.BorderBackgroundColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.72f))
		[
			SNew(SVerticalBox)

			// ── шапка ──
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 4)
			[
				SNew(STextBlock)
				.Text(FText::FromString(TEXT("АДМИН-ПАНЕЛЬ")))
				.Font(PanelFont(TEXT("Bold"), 14))
				.ColorAndOpacity(kAccent)
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
			[
				SNew(STextBlock)
				.Text(FText::FromString(TEXT("F1 — открыть панель (указатель) · F1 — закрыть (ракета)")))
				.Font(PanelFont(TEXT("Regular"), 10))
				.ColorAndOpacity(kDimColor)
			]

			// ── прокручиваемое содержимое ──
			+ SVerticalBox::Slot().FillHeight(1.0f)
			[
				SNew(SScrollBox)

				+ SScrollBox::Slot().Padding(0, 0, 0, 4)
				[
					SNew(SVerticalBox)

					// ФОТОСФЕРА
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 2)
					[ SectionHeader(TEXT("ФОТОСФЕРА")) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Температура"), 2500.f, 12000.f, false,
						C.SurfaceTemperature, EValueFmt::Dec0, TEXT(" K"),
						Scalar(TEXT("SurfaceTemperature"))) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Грануляция: масштаб"), 0.2f, 4.0f, true,
						C.GranulationScale, EValueFmt::Dec2, TEXT("×"),
						Scalar(TEXT("GranulationScale"))) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Грануляция: контраст"), 0.0f, 1.0f, false,
						C.GranulationContrast, EValueFmt::Dec2, TEXT(""),
						Scalar(TEXT("GranulationContrast"))) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Вращение"), 1.0e-4f, 10.0f, true,
						C.RotationSpeedDegPerSec, EValueFmt::G4,   TEXT(" °/с"),
						Scalar(TEXT("RotationSpeed"))) ]

					// СЛОИ
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 10, 0, 2)
					[ SectionHeader(TEXT("СЛОИ")) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Хромосфера: яркость"), 0.0f, 3.0f, false,
						C.ChromosphereIntensity, EValueFmt::Dec2, TEXT(""),
						Scalar(TEXT("ChromosphereIntensity"))) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Протуберанцы: яркость"), 0.0f, 3.0f, false,
						C.ProminenceIntensity, EValueFmt::Dec2, TEXT(""),
						Scalar(TEXT("ProminenceIntensity"))) ]

					// КОРОНА
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 10, 0, 2)
					[ SectionHeader(TEXT("КОРОНА")) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Корона: яркость"), 0.0f, 3.0f, false,
						C.CoronaIntensity, EValueFmt::Dec2, TEXT(""),
						Scalar(TEXT("CoronaIntensity"))) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Корона: охват"), 1.0f, 6.0f, false,
						C.CoronaExtent, EValueFmt::Dec2, TEXT("×"),
						Scalar(TEXT("CoronaSize"))) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Корона: температура"), 1.0e4f, 1.0e8f, true,
						C.CoronaTemperature, EValueFmt::G3,   TEXT(" K"),
						Scalar(TEXT("CoronaTemperature"))) ]

					// СФЕРЫ (масштаб от радиуса)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 10, 0, 2)
					[ SectionHeader(TEXT("СФЕРЫ (МАСШТАБ ОТ РАДИУСА)")) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Фотосфера: масштаб"), 0.1f, 2.0f, false,
						SurfaceScale, EValueFmt::Dec2, TEXT("×"),
						[this, W](float V)
						{
							SurfaceScale = V;
							if (USunStarVisualComponent* Comp = W.Get())
							{
								Comp->SetShellScales(SurfaceScale, ShellChromo, ShellProm, ShellCorona, ShellGlow, ShellFlare);
							}
						}) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Хромосфера"), 1.0f, 1.35f, false,
						ShellChromo, EValueFmt::Dec2, TEXT("×"),
						[this, W](float V)
						{
							ShellChromo = V;
							if (USunStarVisualComponent* Comp = W.Get())
							{
								Comp->SetShellScales(SurfaceScale, ShellChromo, ShellProm, ShellCorona, ShellGlow, ShellFlare);
							}
						}) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Протуберанцы"), 1.0f, 2.5f, false,
						ShellProm, EValueFmt::Dec2, TEXT("×"),
						[this, W](float V)
						{
							ShellProm = V;
							if (USunStarVisualComponent* Comp = W.Get())
							{
								Comp->SetShellScales(SurfaceScale, ShellChromo, ShellProm, ShellCorona, ShellGlow, ShellFlare);
							}
						}) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Корона"), 1.1f, 4.0f, false,
						ShellCorona, EValueFmt::Dec2, TEXT("×"),
						[this, W](float V)
						{
							ShellCorona = V;
							if (USunStarVisualComponent* Comp = W.Get())
							{
								Comp->SetShellScales(SurfaceScale, ShellChromo, ShellProm, ShellCorona, ShellGlow, ShellFlare);
							}
						}) ]

					// СВЕТ
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 10, 0, 2)
					[ SectionHeader(TEXT("СВЕТ")) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Интенсивность"), 1.0e12f, 1.0e22f, true,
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
						}) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("Радиус затухания"), 1.0e6f, 1.0e22f, true,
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
						}) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 2)
					[ AddCheckRow(TEXT("Свет включён"), bLightOn,
						[W](bool b)
						{
							if (USunStarVisualComponent* Comp = W.Get())
							{
								if (UPointLightComponent* L = Comp->GetSunLight())
								{
									L->SetVisibility(b);
								}
							}
						}) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddCheckRow(TEXT("Тени от света"), C.bLightCastShadows,
						[W](bool b)
						{
							if (USunStarVisualComponent* Comp = W.Get())
							{
								if (UPointLightComponent* L = Comp->GetSunLight())
								{
									L->SetCastShadows(b);
								}
							}
						}) ]

					// ЭФФЕКТЫ
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 10, 0, 2)
					[ SectionHeader(TEXT("ЭФФЕКТЫ")) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddSliderRow(TEXT("GodRay (лучи)"), 0.0f, 3.0f, false,
						C.GodRayIntensity, EValueFmt::Dec2, TEXT(""),
						Scalar(TEXT("GodRayIntensity"))) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 2)
					[ AddCheckRow(TEXT("Пост-процесс солнца"), C.bEnablePostProcess,
						[W](bool b)
						{
							if (USunStarVisualComponent* Comp = W.Get())
							{
								Comp->SetPostProcessEnabled(b);
							}
						}) ]

					// ВИДИМОСТЬ ОБОЛОЧЕК
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 10, 0, 2)
					[ SectionHeader(TEXT("ВИДИМОСТЬ ОБОЛОЧЕК")) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 2)
					[ AddCheckRow(TEXT("Фотосфера"), bSurfV,
						[W](bool b)
						{
							if (USunStarVisualComponent* Comp = W.Get())
							{
								if (UStaticMeshComponent* M = Comp->GetSurfaceMesh())
								{
									M->SetVisibility(b);
								}
							}
						}) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddCheckRow(TEXT("Хромосфера"), bChromoV,
						[W](bool b)
						{
							if (USunStarVisualComponent* Comp = W.Get())
							{
								if (UStaticMeshComponent* M = Comp->GetChromosphereMesh())
								{
									M->SetVisibility(b);
								}
							}
						}) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddCheckRow(TEXT("Протуберанцы"), bPromV,
						[W](bool b)
						{
							if (USunStarVisualComponent* Comp = W.Get())
							{
								if (UStaticMeshComponent* M = Comp->GetProminenceMesh())
								{
									M->SetVisibility(b);
								}
							}
						}) ]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)
					[ AddCheckRow(TEXT("Корона"), bCoronaV,
						[W](bool b)
						{
							if (USunStarVisualComponent* Comp = W.Get())
							{
								if (UStaticMeshComponent* M = Comp->GetCoronaMesh())
								{
									M->SetVisibility(b);
								}
							}
						}) ]

					// запас высоты снизу, чтобы последний ряд не обрезался
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 12)
					[
						SNew(SBox).HeightOverride(8.0f)
					]
				]
			]
		]
	];
}
