// Copyright (c) 2025 Daft Software.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Math/IntPoint.h"
#include "Math/Vector2D.h"
#include "StarterHUD.generated.h"

class STextBlock;
class SOverlay;

enum class EStarterScreen : uint8
{
	Menu,
	GameScene,
	SettingsScene,
	Help,
};

UCLASS()
class STARTERRUNTIME_API AStarterHUD : public AHUD
{
	GENERATED_BODY()

public:
	static FString GetHintText();

	static float GetHintFontSize(const FVector2D& ViewportSize, float ZoomScale = 1.0f);

	static float GetMinZoomScale();
	static float GetMaxZoomScale();
	static float ClampZoomScale(float ZoomScale);

	static FString GetMenuTitle();
	static const TArray<FString>& GetMenuItems();
	static int32 GetExitMenuItemIndex();
	static EStarterScreen GetScreenForMenuItem(int32 Index);
	static FString GetScreenText(EStarterScreen Screen);

	static FIntPoint GetGridSize();
	static FIntPoint GetPlayerStartPosition();
	static FIntPoint ClampToGrid(const FIntPoint& Position);
	static FIntPoint GetRandomGoalPosition(const FIntPoint& Player, const TArray<bool>& WallGrid);
	static FString RenderGameScene(const FIntPoint& Player, const FIntPoint& Goal, const TArray<bool>& WallGrid);
	static int32 GetScoreIncrement();
	static FString GetScoreText(int32 Score);

	static float GetGridMonospacedWidth();
	static float GetGridLineHeightScale();
	static float GetGridFontSize(const FVector2D& ViewportSize);

	static float GetMinWallFraction();
	static float GetMaxWallFraction();
	static int32 CountWalls(const TArray<bool>& WallGrid);
	static bool IsWallAt(const FIntPoint& Position, const FIntPoint& GridSize, const TArray<bool>& WallGrid);
	static TArray<bool> GenerateWallGrid(const FIntPoint& GridSize, const FIntPoint& PlayerStart);
	static bool AreAllTilesReachable(const TArray<bool>& WallGrid, const FIntPoint& GridSize, const FIntPoint& Start);

	virtual void BeginPlay() override;

	float GetZoomScale() const;
	void SetZoomScale(float InZoomScale);

	EStarterScreen GetCurrentScreen() const;
	int32 GetMenuSelectedIndex() const;
	void NavigateMenu(int32 Direction);
	void SelectMenu();
	void ShowMenu();

	void MovePlayer(const FIntPoint& Delta);
	int32 GetScore() const;
	FIntPoint GetPlayerPosition() const;
	FIntPoint GetGoalPosition() const;
	bool IsWall(const FIntPoint& Position) const;

private:
	void RefreshFontSize();
	void RebuildScreen();
	void RefreshGameScene();
	void GenerateLevel();
	FVector2D GetCurrentViewportSize() const;
	float GetLayoutScale() const;

	float ZoomScale = 1.0f;
	float BaseFontSize = 24.0f;
	FVector2D ViewportSize = FVector2D::ZeroVector;
	EStarterScreen CurrentScreen = EStarterScreen::Menu;
	int32 MenuSelectedIndex = 0;
	FIntPoint PlayerPosition = FIntPoint::ZeroValue;
	FIntPoint GoalPosition = FIntPoint::ZeroValue;
	int32 Score = 0;
	TArray<bool> WallGrid;
	bool bLevelGenerated = false;

	TSharedPtr<STextBlock> TitleTextBlock;
	TSharedPtr<STextBlock> SceneTextBlock;
	TSharedPtr<STextBlock> GameGridTextBlock;
	TSharedPtr<STextBlock> ScoreTextBlock;
	TSharedPtr<SOverlay> RootOverlay;
	TArray<TSharedPtr<STextBlock>> MenuItemBlocks;
};
