// Copyright (c) 2025 Daft Software.

#include "StarterGameMode.h"
#include "StarterHUD.h"
#include "StarterPlayerController.h"

AStarterGameMode::AStarterGameMode()
{
	PlayerControllerClass = AStarterPlayerController::StaticClass();
	HUDClass = AStarterHUD::StaticClass();
	DefaultPawnClass = nullptr;
}
