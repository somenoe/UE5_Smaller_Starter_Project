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
	}
}

void AStarterPlayerController::OnEscapePressed(FKey Key)
{
	RequestQuit();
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
