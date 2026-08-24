// Copyright (c) 2025 Daft Software.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "StarterPlayerController.generated.h"

UCLASS()
class STARTERRUNTIME_API AStarterPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	static FKey GetQuitKey();

	virtual void SetupInputComponent() override;

	void OnEscapePressed(FKey Key);

	virtual void RequestQuit();
};
