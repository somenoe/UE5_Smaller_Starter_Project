// Copyright (c) 2025 Daft Software.

#include "StarterPlayerController.h"

#include "StarterHUD.h"

#include "GameFramework/GameUserSettings.h"
#include "GenericPlatform/GenericWindow.h"
#include "Kismet/KismetSystemLibrary.h"

FKey AStarterPlayerController::GetBackKey()
{
	return EKeys::Escape;
}

FKey AStarterPlayerController::GetExitKey()
{
	return EKeys::Q;
}

const TArray<FKey>& AStarterPlayerController::GetExitModifierKeys()
{
	static const TArray<FKey> Keys = { EKeys::LeftControl, EKeys::RightControl };
	return Keys;
}

bool AStarterPlayerController::IsExitChord(FKey Key, bool bModifierHeld)
{
	return Key == GetExitKey() && bModifierHeld;
}

EStarterBackAction AStarterPlayerController::GetBackAction(EStarterScreen Screen)
{
	switch (Screen)
	{
	case EStarterScreen::GameScene:
		return EStarterBackAction::Pause;
	case EStarterScreen::PauseScene:
		return EStarterBackAction::Resume;
	case EStarterScreen::SettingsScene:
	case EStarterScreen::Help:
	case EStarterScreen::WinScene:
		return EStarterBackAction::MainMenu;
	case EStarterScreen::Menu:
	default:
		return EStarterBackAction::None;
	}
}

FKey AStarterPlayerController::GetToggleFullscreenKey()
{
	return EKeys::F11;
}

const TArray<FKey>& AStarterPlayerController::GetZoomInKeys()
{
	static const TArray<FKey> Keys = { EKeys::Add, EKeys::Equals };
	return Keys;
}

const TArray<FKey>& AStarterPlayerController::GetZoomOutKeys()
{
	static const TArray<FKey> Keys = { EKeys::Subtract, EKeys::Hyphen };
	return Keys;
}

float AStarterPlayerController::GetZoomStep()
{
	return 0.1f;
}

const TArray<FKey>& AStarterPlayerController::GetMenuUpKeys()
{
	static const TArray<FKey> Keys = { EKeys::Up };
	return Keys;
}

const TArray<FKey>& AStarterPlayerController::GetMenuDownKeys()
{
	static const TArray<FKey> Keys = { EKeys::Down };
	return Keys;
}

FKey AStarterPlayerController::GetMenuConfirmKey()
{
	return EKeys::Enter;
}

FKey AStarterPlayerController::GetRestartKey()
{
	return EKeys::R;
}

const TArray<FKey>& AStarterPlayerController::GetMenuShortcutKeys()
{
	static const TArray<FKey> Keys = { EKeys::E, EKeys::S, EKeys::H };
	return Keys;
}

const TArray<FKey>& AStarterPlayerController::GetMoveUpKeys()
{
	static const TArray<FKey> Keys = { EKeys::W, EKeys::Up };
	return Keys;
}

const TArray<FKey>& AStarterPlayerController::GetMoveDownKeys()
{
	static const TArray<FKey> Keys = { EKeys::S, EKeys::Down };
	return Keys;
}

const TArray<FKey>& AStarterPlayerController::GetMoveLeftKeys()
{
	static const TArray<FKey> Keys = { EKeys::A, EKeys::Left };
	return Keys;
}

const TArray<FKey>& AStarterPlayerController::GetMoveRightKeys()
{
	static const TArray<FKey> Keys = { EKeys::D, EKeys::Right };
	return Keys;
}

float AStarterPlayerController::GetMoveInterval()
{
	return 0.12f;
}

FIntPoint AStarterPlayerController::ComputeMovementDirection(bool bUp, bool bDown, bool bLeft, bool bRight)
{
	FIntPoint Direction = FIntPoint::ZeroValue;
	if (bUp)
	{
		Direction.Y -= 1;
	}
	if (bDown)
	{
		Direction.Y += 1;
	}
	if (bLeft)
	{
		Direction.X -= 1;
	}
	if (bRight)
	{
		Direction.X += 1;
	}
	return Direction;
}

void AStarterPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (InputComponent != nullptr)
	{
		InputComponent->BindKey(GetBackKey(), IE_Pressed, this, &AStarterPlayerController::OnBackPressed);
		InputComponent->BindKey(GetExitKey(), IE_Pressed, this, &AStarterPlayerController::OnExitPressed);
		InputComponent->BindKey(GetToggleFullscreenKey(), IE_Pressed, this, &AStarterPlayerController::OnToggleFullscreenPressed);

		for (const FKey& Key : GetZoomInKeys())
		{
			InputComponent->BindKey(Key, IE_Pressed, this, &AStarterPlayerController::OnZoomInPressed);
		}

		for (const FKey& Key : GetZoomOutKeys())
		{
			InputComponent->BindKey(Key, IE_Pressed, this, &AStarterPlayerController::OnZoomOutPressed);
		}

		for (const FKey& Key : GetMenuUpKeys())
		{
			InputComponent->BindKey(Key, IE_Pressed, this, &AStarterPlayerController::OnMenuUpPressed);
		}

		for (const FKey& Key : GetMenuDownKeys())
		{
			InputComponent->BindKey(Key, IE_Pressed, this, &AStarterPlayerController::OnMenuDownPressed);
		}

		InputComponent->BindKey(GetMenuConfirmKey(), IE_Pressed, this, &AStarterPlayerController::OnMenuConfirmPressed);

		InputComponent->BindKey(GetRestartKey(), IE_Pressed, this, &AStarterPlayerController::OnRestartPressed);

		for (const FKey& Key : GetMenuShortcutKeys())
		{
			InputComponent->BindKey(Key, IE_Pressed, this, &AStarterPlayerController::OnMenuShortcutPressed);
		}
	}
}

void AStarterPlayerController::OnBackPressed(FKey Key)
{
	AStarterHUD* StarterHUD = Cast<AStarterHUD>(GetHUD());
	if (StarterHUD == nullptr)
	{
		return;
	}

	switch (GetBackAction(StarterHUD->GetCurrentScreen()))
	{
	case EStarterBackAction::Pause:
		StarterHUD->PauseGame();
		break;
	case EStarterBackAction::Resume:
		StarterHUD->ResumeGame();
		break;
	case EStarterBackAction::MainMenu:
		StarterHUD->ShowMenu();
		break;
	case EStarterBackAction::None:
	default:
		break;
	}
}

void AStarterPlayerController::OnExitPressed(FKey Key)
{
	if (IsExitChord(Key, IsAnyKeyDown(GetExitModifierKeys())))
	{
		RequestQuit();
	}
}

void AStarterPlayerController::OnToggleFullscreenPressed(FKey Key)
{
	ToggleFullscreen();
}

void AStarterPlayerController::OnZoomInPressed(FKey Key)
{
	AdjustZoom(GetZoomStep());
}

void AStarterPlayerController::OnZoomOutPressed(FKey Key)
{
	AdjustZoom(-GetZoomStep());
}

void AStarterPlayerController::OnMenuUpPressed(FKey Key)
{
	NavigateMenu(-1);
}

void AStarterPlayerController::OnMenuDownPressed(FKey Key)
{
	NavigateMenu(1);
}

void AStarterPlayerController::OnMenuConfirmPressed(FKey Key)
{
	ConfirmMenuSelection();
}

void AStarterPlayerController::OnRestartPressed(FKey Key)
{
	RestartGame();
}

void AStarterPlayerController::OnMenuShortcutPressed(FKey Key)
{
	const int32 Index = GetMenuShortcutKeys().IndexOfByKey(Key);
	if (Index == INDEX_NONE)
	{
		return;
	}

	SelectMenuItem(Index);
}

FIntPoint AStarterPlayerController::GetMovementDirection() const
{
	return ComputeMovementDirection(
		IsAnyKeyDown(GetMoveUpKeys()),
		IsAnyKeyDown(GetMoveDownKeys()),
		IsAnyKeyDown(GetMoveLeftKeys()),
		IsAnyKeyDown(GetMoveRightKeys()));
}

bool AStarterPlayerController::IsAnyKeyDown(const TArray<FKey>& Keys) const
{
	for (const FKey& Key : Keys)
	{
		if (IsInputKeyDown(Key))
		{
			return true;
		}
	}
	return false;
}

void AStarterPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	AStarterHUD* StarterHUD = Cast<AStarterHUD>(GetHUD());
	if (StarterHUD == nullptr || StarterHUD->GetCurrentScreen() != EStarterScreen::GameScene)
	{
		MoveAccumulator = 0.0f;
		LastMoveDirection = FIntPoint::ZeroValue;
		return;
	}

	const FIntPoint Direction = GetMovementDirection();
	if (Direction == FIntPoint::ZeroValue)
	{
		MoveAccumulator = 0.0f;
		LastMoveDirection = FIntPoint::ZeroValue;
		return;
	}

	if (Direction != LastMoveDirection)
	{
		LastMoveDirection = Direction;
		MoveAccumulator = 0.0f;
		MovePlayer(Direction);
		return;
	}

	MoveAccumulator += DeltaTime;
	while (MoveAccumulator >= GetMoveInterval())
	{
		MoveAccumulator -= GetMoveInterval();
		MovePlayer(Direction);
	}
}

void AStarterPlayerController::RequestQuit()
{
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}

void AStarterPlayerController::ToggleFullscreen()
{
	UGameUserSettings* Settings = UGameUserSettings::GetGameUserSettings();
	if (Settings == nullptr)
	{
		return;
	}

	const EWindowMode::Type CurrentMode = Settings->GetFullscreenMode();
	const EWindowMode::Type NewMode =
		(CurrentMode == EWindowMode::Fullscreen || CurrentMode == EWindowMode::WindowedFullscreen)
		? EWindowMode::Windowed
		: EWindowMode::WindowedFullscreen;

	Settings->SetFullscreenMode(NewMode);
	Settings->ApplySettings(false);
}

void AStarterPlayerController::AdjustZoom(float ZoomDelta)
{
	AStarterHUD* StarterHUD = Cast<AStarterHUD>(GetHUD());
	if (StarterHUD != nullptr)
	{
		StarterHUD->SetZoomScale(StarterHUD->GetZoomScale() + ZoomDelta);
	}
}

void AStarterPlayerController::NavigateMenu(int32 Direction)
{
	AStarterHUD* StarterHUD = Cast<AStarterHUD>(GetHUD());
	if (StarterHUD != nullptr)
	{
		StarterHUD->NavigateMenu(Direction);
	}
}

void AStarterPlayerController::ConfirmMenuSelection()
{
	AStarterHUD* StarterHUD = Cast<AStarterHUD>(GetHUD());
	if (StarterHUD == nullptr)
	{
		return;
	}

	const EStarterScreen Screen = StarterHUD->GetCurrentScreen();
	if (Screen == EStarterScreen::Menu)
	{
		if (StarterHUD->GetMenuSelectedIndex() == AStarterHUD::GetExitMenuItemIndex())
		{
			RequestQuit();
		}
		else
		{
			StarterHUD->SelectMenu();
		}
	}
	else if (Screen == EStarterScreen::PauseScene)
	{
		StarterHUD->SelectMenu();
	}
}

void AStarterPlayerController::RestartGame()
{
	AStarterHUD* StarterHUD = Cast<AStarterHUD>(GetHUD());
	if (StarterHUD != nullptr)
	{
		StarterHUD->RestartGame();
	}
}

void AStarterPlayerController::SelectMenuItem(int32 Index)
{
	AStarterHUD* StarterHUD = Cast<AStarterHUD>(GetHUD());
	if (StarterHUD != nullptr)
	{
		StarterHUD->SelectMenuItem(Index);
	}
}

void AStarterPlayerController::MovePlayer(FIntPoint Delta)
{
	AStarterHUD* StarterHUD = Cast<AStarterHUD>(GetHUD());
	if (StarterHUD != nullptr)
	{
		StarterHUD->MovePlayer(Delta);
	}
}
