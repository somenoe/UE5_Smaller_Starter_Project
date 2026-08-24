// Copyright (c) 2025 Daft Software.

#include "StarterPlayerController.h"
#include "Kismet/KismetSystemLibrary.h"

FKey AStarterPlayerController::GetQuitKey()
{
	return EKeys::Escape;
}

void AStarterPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (InputComponent != nullptr)
	{
		InputComponent->BindKey(GetQuitKey(), IE_Pressed, this, &AStarterPlayerController::OnEscapePressed);
	}
}

void AStarterPlayerController::OnEscapePressed(FKey Key)
{
	RequestQuit();
}

void AStarterPlayerController::RequestQuit()
{
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}
