// Copyright (c) 2025 Daft Software.

#include "StarterPlayerController.h"

#include "StarterHUD.h"

#include "GameFramework/GameUserSettings.h"
#include "GenericPlatform/GenericWindow.h"
#include "Kismet/KismetSystemLibrary.h"

FKey AStarterPlayerController::GetQuitKey()
{
	return EKeys::Escape;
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

FKey AStarterPlayerController::GetMoveUpKey()
{
	return EKeys::W;
}

FKey AStarterPlayerController::GetMoveDownKey()
{
	return EKeys::S;
}

FKey AStarterPlayerController::GetMoveLeftKey()
{
	return EKeys::A;
}

FKey AStarterPlayerController::GetMoveRightKey()
{
	return EKeys::D;
}

void AStarterPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (InputComponent != nullptr)
	{
		InputComponent->BindKey(GetQuitKey(), IE_Pressed, this, &AStarterPlayerController::OnEscapePressed);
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

		InputComponent->BindKey(GetMoveUpKey(), IE_Pressed, this, &AStarterPlayerController::OnMoveUpPressed);
		InputComponent->BindKey(GetMoveUpKey(), IE_Repeat, this, &AStarterPlayerController::OnMoveUpPressed);
		InputComponent->BindKey(GetMoveDownKey(), IE_Pressed, this, &AStarterPlayerController::OnMoveDownPressed);
		InputComponent->BindKey(GetMoveDownKey(), IE_Repeat, this, &AStarterPlayerController::OnMoveDownPressed);
		InputComponent->BindKey(GetMoveLeftKey(), IE_Pressed, this, &AStarterPlayerController::OnMoveLeftPressed);
		InputComponent->BindKey(GetMoveLeftKey(), IE_Repeat, this, &AStarterPlayerController::OnMoveLeftPressed);
		InputComponent->BindKey(GetMoveRightKey(), IE_Pressed, this, &AStarterPlayerController::OnMoveRightPressed);
		InputComponent->BindKey(GetMoveRightKey(), IE_Repeat, this, &AStarterPlayerController::OnMoveRightPressed);
	}
}

void AStarterPlayerController::OnEscapePressed(FKey Key)
{
	AStarterHUD* StarterHUD = Cast<AStarterHUD>(GetHUD());
	if (StarterHUD != nullptr && StarterHUD->GetCurrentScreen() != EStarterScreen::Menu)
	{
		StarterHUD->ShowMenu();
	}
	else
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

void AStarterPlayerController::OnMoveUpPressed(FKey Key)
{
	MovePlayer(FIntPoint(0, -1));
}

void AStarterPlayerController::OnMoveDownPressed(FKey Key)
{
	MovePlayer(FIntPoint(0, 1));
}

void AStarterPlayerController::OnMoveLeftPressed(FKey Key)
{
	MovePlayer(FIntPoint(-1, 0));
}

void AStarterPlayerController::OnMoveRightPressed(FKey Key)
{
	MovePlayer(FIntPoint(1, 0));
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

	if (StarterHUD->GetCurrentScreen() != EStarterScreen::Menu)
	{
		return;
	}

	if (StarterHUD->GetMenuSelectedIndex() == AStarterHUD::GetExitMenuItemIndex())
	{
		RequestQuit();
	}
	else
	{
		StarterHUD->SelectMenu();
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
