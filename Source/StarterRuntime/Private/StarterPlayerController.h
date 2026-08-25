// Copyright (c) 2025 Daft Software.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Math/IntPoint.h"
#include "StarterPlayerController.generated.h"

enum class EStarterScreen : uint8;

enum class EStarterBackAction : uint8
{
	None,
	Pause,
	Resume,
	MainMenu,
};

UCLASS()
class STARTERRUNTIME_API AStarterPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	static FKey GetBackKey();
	static FKey GetExitKey();
	static const TArray<FKey>& GetExitModifierKeys();
	static bool IsExitChord(FKey Key, bool bModifierHeld);
	static EStarterBackAction GetBackAction(EStarterScreen Screen);
	static FKey GetToggleFullscreenKey();
	static const TArray<FKey>& GetZoomInKeys();
	static const TArray<FKey>& GetZoomOutKeys();
	static float GetZoomStep();

	static const TArray<FKey>& GetMenuUpKeys();
	static const TArray<FKey>& GetMenuDownKeys();
	static FKey GetMenuConfirmKey();
	static FKey GetRestartKey();
	static const TArray<FKey>& GetMenuShortcutKeys();

	static const TArray<FKey>& GetMoveUpKeys();
	static const TArray<FKey>& GetMoveDownKeys();
	static const TArray<FKey>& GetMoveLeftKeys();
	static const TArray<FKey>& GetMoveRightKeys();
	static float GetMoveInterval();
	static FIntPoint ComputeMovementDirection(bool bUp, bool bDown, bool bLeft, bool bRight);

	virtual void SetupInputComponent() override;
	virtual void PlayerTick(float DeltaTime) override;

	void OnBackPressed(FKey Key);
	void OnExitPressed(FKey Key);
	void OnToggleFullscreenPressed(FKey Key);
	void OnZoomInPressed(FKey Key);
	void OnZoomOutPressed(FKey Key);
	void OnMenuUpPressed(FKey Key);
	void OnMenuDownPressed(FKey Key);
	void OnMenuConfirmPressed(FKey Key);
	void OnRestartPressed(FKey Key);
	void OnMenuShortcutPressed(FKey Key);

	virtual void RequestQuit();
	virtual void ToggleFullscreen();
	virtual void AdjustZoom(float ZoomDelta);
	virtual void NavigateMenu(int32 Direction);
	virtual void ConfirmMenuSelection();
	virtual void RestartGame();
	virtual void SelectMenuItem(int32 Index);
	virtual void MovePlayer(FIntPoint Delta);

private:
	FIntPoint GetMovementDirection() const;
	bool IsAnyKeyDown(const TArray<FKey>& Keys) const;

	float MoveAccumulator = 0.0f;
	FIntPoint LastMoveDirection = FIntPoint::ZeroValue;
};
