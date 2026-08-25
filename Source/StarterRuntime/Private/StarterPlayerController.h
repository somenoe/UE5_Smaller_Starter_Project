// Copyright (c) 2025 Daft Software.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Math/IntPoint.h"
#include "StarterPlayerController.generated.h"

UCLASS()
class STARTERRUNTIME_API AStarterPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	static FKey GetQuitKey();
	static FKey GetToggleFullscreenKey();
	static const TArray<FKey>& GetZoomInKeys();
	static const TArray<FKey>& GetZoomOutKeys();
	static float GetZoomStep();

	static const TArray<FKey>& GetMenuUpKeys();
	static const TArray<FKey>& GetMenuDownKeys();
	static FKey GetMenuConfirmKey();

	static FKey GetMoveUpKey();
	static FKey GetMoveDownKey();
	static FKey GetMoveLeftKey();
	static FKey GetMoveRightKey();

	virtual void SetupInputComponent() override;

	void OnEscapePressed(FKey Key);
	void OnToggleFullscreenPressed(FKey Key);
	void OnZoomInPressed(FKey Key);
	void OnZoomOutPressed(FKey Key);
	void OnMenuUpPressed(FKey Key);
	void OnMenuDownPressed(FKey Key);
	void OnMenuConfirmPressed(FKey Key);
	void OnMoveUpPressed(FKey Key);
	void OnMoveDownPressed(FKey Key);
	void OnMoveLeftPressed(FKey Key);
	void OnMoveRightPressed(FKey Key);

	virtual void RequestQuit();
	virtual void ToggleFullscreen();
	virtual void AdjustZoom(float ZoomDelta);
	virtual void NavigateMenu(int32 Direction);
	virtual void ConfirmMenuSelection();
	virtual void MovePlayer(FIntPoint Delta);
};
