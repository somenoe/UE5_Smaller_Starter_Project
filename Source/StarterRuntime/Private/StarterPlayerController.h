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
	static FKey GetToggleFullscreenKey();
	static const TArray<FKey>& GetZoomInKeys();
	static const TArray<FKey>& GetZoomOutKeys();
	static float GetZoomStep();

	virtual void SetupInputComponent() override;

	void OnEscapePressed(FKey Key);
	void OnToggleFullscreenPressed(FKey Key);
	void OnZoomInPressed(FKey Key);
	void OnZoomOutPressed(FKey Key);

	virtual void RequestQuit();
	virtual void ToggleFullscreen();
	virtual void AdjustZoom(float ZoomDelta);
};
