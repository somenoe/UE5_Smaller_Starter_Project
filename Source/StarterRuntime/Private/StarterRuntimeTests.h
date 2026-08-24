// Copyright (c) 2025 Daft Software.

#pragma once

#include "CoreMinimal.h"
#include "StarterPlayerController.h"
#include "StarterRuntimeTests.generated.h"

UCLASS()
class AStarterTestPlayerController : public AStarterPlayerController
{
	GENERATED_BODY()

public:
	bool bQuitRequested = false;

	virtual void RequestQuit() override
	{
		bQuitRequested = true;
	}
};
