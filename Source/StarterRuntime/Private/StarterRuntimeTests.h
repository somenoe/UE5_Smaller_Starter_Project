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
	bool bToggleFullscreenRequested = false;
	float ZoomDeltaReceived = 0.0f;
	int32 MenuDirectionReceived = 0;
	bool bConfirmMenuRequested = false;
	FIntPoint MoveDeltaReceived = FIntPoint::ZeroValue;

	virtual void RequestQuit() override
	{
		bQuitRequested = true;
	}

	virtual void ToggleFullscreen() override
	{
		bToggleFullscreenRequested = true;
	}

	virtual void AdjustZoom(float ZoomDelta) override
	{
		ZoomDeltaReceived = ZoomDelta;
	}

	virtual void NavigateMenu(int32 Direction) override
	{
		MenuDirectionReceived = Direction;
	}

	virtual void ConfirmMenuSelection() override
	{
		bConfirmMenuRequested = true;
	}

	virtual void MovePlayer(FIntPoint Delta) override
	{
		MoveDeltaReceived = Delta;
	}
};
