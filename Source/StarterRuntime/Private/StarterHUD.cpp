// Copyright (c) 2025 Daft Software.

#include "StarterHUD.h"

#include "StarterPlayerController.h"

#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Framework/Text/TextLayout.h"
#include "GameFramework/GameUserSettings.h"
#include "HAL/PlatformTime.h"
#include "Math/Color.h"
#include "Math/IntPoint.h"
#include "Math/UnrealMathUtility.h"
#include "Styling/CoreStyle.h"
#include "Styling/SlateStyle.h"
#include "UnrealClient.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/SRichTextBlock.h"
#include "Widgets/Text/STextBlock.h"

namespace
{
	int32 GridCellIndex(const FIntPoint& Position, const FIntPoint& GridSize)
	{
		return Position.Y * GridSize.X + Position.X;
	}
}

FString AStarterHUD::GetHintText()
{
	return TEXT("hello!\n\nwasd / arrows - move\nup / down - navigate\nenter - select\nesc - back\nctrl+q - quit\nf11 - toggle fullscreen\n+ / - - zoom");
}

float AStarterHUD::GetHintFontSize(const FVector2D& ViewportSize, float ZoomScale)
{
	return FMath::Max(24.0f, ViewportSize.Y * 0.045f) * ZoomScale;
}

float AStarterHUD::GetMinZoomScale()
{
	return 0.5f;
}

float AStarterHUD::GetMaxZoomScale()
{
	return 2.0f;
}

float AStarterHUD::ClampZoomScale(float ZoomScale)
{
	return FMath::Clamp(ZoomScale, GetMinZoomScale(), GetMaxZoomScale());
}

FString AStarterHUD::GetMenuTitle()
{
	return TEXT("Main Menu");
}

const TArray<FString>& AStarterHUD::GetMenuItems()
{
	static const TArray<FString> Items = { TEXT("Enter Game"), TEXT("Settings"), TEXT("Hints/Help"), TEXT("Exit") };
	return Items;
}

int32 AStarterHUD::GetExitMenuItemIndex()
{
	return GetMenuItems().Num() - 1;
}

FString AStarterHUD::GetShortcutText(FKey Key)
{
	return FString::Printf(TEXT("[%s]"), *Key.ToString().ToLower());
}

FString AStarterHUD::GetMenuLabel(int32 Index)
{
	const TArray<FString>& Items = GetMenuItems();
	if (!Items.IsValidIndex(Index))
	{
		return TEXT("");
	}

	if (Index == GetExitMenuItemIndex())
	{
		return Items[Index] + TEXT(" ") + GetExitShortcutText();
	}

	const TArray<FKey>& ShortcutKeys = AStarterPlayerController::GetMenuShortcutKeys();
	if (ShortcutKeys.IsValidIndex(Index))
	{
		return Items[Index] + TEXT(" ") + GetShortcutText(ShortcutKeys[Index]);
	}

	return Items[Index];
}

FString AStarterHUD::GetRestartLabel()
{
	return TEXT("Restart ") + GetShortcutText(AStarterPlayerController::GetRestartKey());
}

FString AStarterHUD::GetExitShortcutText()
{
	return FString::Printf(TEXT("[ctrl+%s]"), *AStarterPlayerController::GetExitKey().ToString().ToLower());
}

FString AStarterHUD::GetPauseMenuTitle()
{
	return TEXT("Paused");
}

const TArray<FString>& AStarterHUD::GetPauseMenuItems()
{
	static const TArray<FString> Items = { TEXT("Continue"), TEXT("Main Menu") };
	return Items;
}

EStarterScreen AStarterHUD::GetScreenForPauseMenuItem(int32 Index)
{
	switch (Index)
	{
	case 0:
		return EStarterScreen::GameScene;
	case 1:
		return EStarterScreen::Menu;
	default:
		return EStarterScreen::PauseScene;
	}
}

float AStarterHUD::ResumeLevelTimer(float LevelStartTimeSeconds, float PauseStartTimeSeconds, float ResumeTimeSeconds)
{
	return LevelStartTimeSeconds + (ResumeTimeSeconds - PauseStartTimeSeconds);
}

EStarterScreen AStarterHUD::GetScreenForMenuItem(int32 Index)
{
	switch (Index)
	{
	case 0:
		return EStarterScreen::GameScene;
	case 1:
		return EStarterScreen::SettingsScene;
	case 2:
		return EStarterScreen::Help;
	default:
		return EStarterScreen::Menu;
	}
}

FString AStarterHUD::GetScreenText(EStarterScreen Screen)
{
	switch (Screen)
	{
	case EStarterScreen::GameScene:
		return TEXT("Game Scene");
	case EStarterScreen::SettingsScene:
		return TEXT("Setting Scene");
	case EStarterScreen::Help:
		return GetHintText();
	case EStarterScreen::Menu:
	default:
		return TEXT("");
	}
}

FIntPoint AStarterHUD::GetGridSize()
{
	return FIntPoint(20, 12);
}

FIntPoint AStarterHUD::GetPlayerStartPosition()
{
	const FIntPoint GridSize = GetGridSize();
	return FIntPoint(GridSize.X / 2, GridSize.Y / 2);
}

FIntPoint AStarterHUD::ClampToGrid(const FIntPoint& Position)
{
	const FIntPoint GridSize = GetGridSize();
	return FIntPoint(
		FMath::Clamp(Position.X, 0, GridSize.X - 1),
		FMath::Clamp(Position.Y, 0, GridSize.Y - 1));
}

FIntPoint AStarterHUD::GetRandomGoalPosition(const FIntPoint& Player, const TArray<bool>& WallGrid)
{
	const FIntPoint GridSize = GetGridSize();
	TArray<FIntPoint> FloorCells;

	for (int32 Y = 0; Y < GridSize.Y; ++Y)
	{
		for (int32 X = 0; X < GridSize.X; ++X)
		{
			const FIntPoint Cell(X, Y);
			if (Cell == Player)
			{
				continue;
			}

			const int32 Index = GridCellIndex(Cell, GridSize);
			if (!WallGrid.IsValidIndex(Index) || !WallGrid[Index])
			{
				FloorCells.Add(Cell);
			}
		}
	}

	if (FloorCells.Num() == 0)
	{
		return Player;
	}

	return FloorCells[FMath::RandRange(0, FloorCells.Num() - 1)];
}

FString AStarterHUD::RenderGameScene(const FIntPoint& Player, const FIntPoint& Goal, const TArray<bool>& WallGrid)
{
	const FIntPoint GridSize = GetGridSize();
	FString Scene;
	Scene.Reserve((GridSize.X + 1) * GridSize.Y);

	for (int32 Y = 0; Y < GridSize.Y; ++Y)
	{
		for (int32 X = 0; X < GridSize.X; ++X)
		{
			const FIntPoint Cell(X, Y);
			const int32 Index = GridCellIndex(Cell, GridSize);
			if (Cell == Player)
			{
				Scene.AppendChar(TEXT('P'));
			}
			else if (Cell == Goal)
			{
				Scene.AppendChar(TEXT('O'));
			}
			else if (WallGrid.IsValidIndex(Index) && WallGrid[Index])
			{
				Scene.AppendChar(TEXT('X'));
			}
			else
			{
				Scene.AppendChar(TEXT('.'));
			}
		}

		if (Y < GridSize.Y - 1)
		{
			Scene.AppendChar(TEXT('\n'));
		}
	}

	return Scene;
}

FString AStarterHUD::RenderGameSceneMarkup(const FIntPoint& Player, const FIntPoint& Goal, const TArray<bool>& WallGrid)
{
	const FIntPoint GridSize = GetGridSize();
	FString Scene;

	for (int32 Y = 0; Y < GridSize.Y; ++Y)
	{
		for (int32 X = 0; X < GridSize.X; ++X)
		{
			const FIntPoint Cell(X, Y);
			const int32 Index = GridCellIndex(Cell, GridSize);
			if (Cell == Player)
			{
				Scene += TEXT("<Player>P</>");
			}
			else if (Cell == Goal)
			{
				Scene += TEXT("<Goal>O</>");
			}
			else if (WallGrid.IsValidIndex(Index) && WallGrid[Index])
			{
				Scene += TEXT("<Wall>X</>");
			}
			else
			{
				Scene += TEXT("<Floor>.</>");
			}
		}

		if (Y < GridSize.Y - 1)
		{
			Scene.AppendChar(TEXT('\n'));
		}
	}

	return Scene;
}

FLinearColor AStarterHUD::GetFloorColor()
{
	return FLinearColor(0.35f, 0.35f, 0.35f);
}

FLinearColor AStarterHUD::GetPlayerColor()
{
	return FLinearColor(0.22f, 1.0f, 0.08f);
}

FLinearColor AStarterHUD::GetWallColor()
{
	return FLinearColor(1.0f, 1.0f, 1.0f);
}

FLinearColor AStarterHUD::GetGoalColor()
{
	return FLinearColor(1.0f, 0.84f, 0.0f);
}

int32 AStarterHUD::GetScoreIncrement()
{
	return 1;
}

FString AStarterHUD::GetScoreText(int32 Score)
{
	return FString::Printf(TEXT("Score: %d"), Score);
}

int32 AStarterHUD::GetScoreToWin()
{
	return 10;
}

int32 AStarterHUD::GetMaxLeaderboardEntries()
{
	return 10;
}

void AStarterHUD::AddLeaderboardTime(TArray<float>& Leaderboard, float TimeSeconds)
{
	Leaderboard.Add(TimeSeconds);
	Leaderboard.Sort();

	const int32 MaxEntries = GetMaxLeaderboardEntries();
	if (Leaderboard.Num() > MaxEntries)
	{
		Leaderboard.SetNum(MaxEntries);
	}
}

FString AStarterHUD::FormatTime(float Seconds)
{
	return FString::Printf(TEXT("%.2fs"), Seconds);
}

FString AStarterHUD::GetWinText(float CompletionTime)
{
	return FString::Printf(TEXT("You Win!\n\nTime: %s"), *FormatTime(CompletionTime));
}

FString AStarterHUD::GetWinSceneInfoText(float CompletionTime)
{
	return GetWinText(CompletionTime) + TEXT("\n\n") + GetRestartLabel();
}

FString AStarterHUD::GetLeaderboardText(const TArray<float>& Leaderboard)
{
	const int32 MaxEntries = GetMaxLeaderboardEntries();

	FString Text;
	for (int32 Index = 0; Index < MaxEntries; ++Index)
	{
		if (Index < Leaderboard.Num())
		{
			Text += FString::Printf(TEXT("%d. %s"), Index + 1, *FormatTime(Leaderboard[Index]));
		}
		else
		{
			Text += FString::Printf(TEXT("%d. -"), Index + 1);
		}

		if (Index < MaxEntries - 1)
		{
			Text += TEXT("\n");
		}
	}

	return Text;
}

int32 AStarterHUD::GetWinSceneLineCount()
{
	return 1 + GetMaxLeaderboardEntries();
}

float AStarterHUD::GetWinSceneLineHeightScale()
{
	return 1.5f;
}

float AStarterHUD::GetWinSceneFontSize(const FVector2D& ViewportSize)
{
	const float MarginFraction = 0.9f;
	const float FontSize = ViewportSize.Y * MarginFraction / (static_cast<float>(GetWinSceneLineCount()) * GetWinSceneLineHeightScale());
	return FMath::Max(1.0f, FontSize);
}

float AStarterHUD::GetMinWallFraction()
{
	return 0.10f;
}

float AStarterHUD::GetMaxWallFraction()
{
	return 0.25f;
}

int32 AStarterHUD::CountWalls(const TArray<bool>& WallGrid)
{
	int32 Count = 0;
	for (const bool bWall : WallGrid)
	{
		if (bWall)
		{
			++Count;
		}
	}
	return Count;
}

bool AStarterHUD::IsWallAt(const FIntPoint& Position, const FIntPoint& GridSize, const TArray<bool>& WallGrid)
{
	if (Position.X < 0 || Position.X >= GridSize.X || Position.Y < 0 || Position.Y >= GridSize.Y)
	{
		return true;
	}

	const int32 Index = GridCellIndex(Position, GridSize);
	return WallGrid.IsValidIndex(Index) && WallGrid[Index];
}

bool AStarterHUD::AreAllTilesReachable(const TArray<bool>& WallGrid, const FIntPoint& GridSize, const FIntPoint& Start)
{
	const int32 TotalTiles = GridSize.X * GridSize.Y;
	TArray<bool> Visited;
	Visited.Init(false, TotalTiles);

	const FIntPoint Directions[] = {
		FIntPoint(1, 0),
		FIntPoint(-1, 0),
		FIntPoint(0, 1),
		FIntPoint(0, -1),
	};

	TArray<FIntPoint> Stack;
	const int32 StartIndex = GridCellIndex(Start, GridSize);
	Visited[StartIndex] = true;
	Stack.Add(Start);

	while (Stack.Num() > 0)
	{
		const FIntPoint Current = Stack.Pop();
		for (const FIntPoint& Direction : Directions)
		{
			const FIntPoint Next = Current + Direction;
			if (Next.X < 0 || Next.X >= GridSize.X || Next.Y < 0 || Next.Y >= GridSize.Y)
			{
				continue;
			}

			const int32 NextIndex = GridCellIndex(Next, GridSize);
			if (Visited[NextIndex] || WallGrid[NextIndex])
			{
				continue;
			}

			Visited[NextIndex] = true;
			Stack.Add(Next);
		}
	}

	for (int32 Index = 0; Index < TotalTiles; ++Index)
	{
		if (!WallGrid[Index] && !Visited[Index])
		{
			return false;
		}
	}

	return true;
}

TArray<bool> AStarterHUD::GenerateWallGrid(const FIntPoint& GridSize, const FIntPoint& PlayerStart)
{
	const int32 TotalTiles = GridSize.X * GridSize.Y;
	TArray<bool> WallGrid;
	WallGrid.Init(false, TotalTiles);

	const int32 MinWalls = FMath::Clamp(FMath::RoundToInt(TotalTiles * GetMinWallFraction()), 0, TotalTiles - 1);
	const int32 MaxWalls = FMath::Clamp(FMath::RoundToInt(TotalTiles * GetMaxWallFraction()), MinWalls, TotalTiles - 1);
	const int32 TargetWalls = FMath::RandRange(MinWalls, MaxWalls);

	const int32 PlayerIndex = GridCellIndex(PlayerStart, GridSize);

	const FIntPoint Directions[] = {
		FIntPoint(1, 0),
		FIntPoint(-1, 0),
		FIntPoint(0, 1),
		FIntPoint(0, -1),
	};

	auto TryPlaceWall = [&](const int32 Index) -> bool
	{
		if (Index < 0 || Index >= TotalTiles || Index == PlayerIndex || WallGrid[Index])
		{
			return false;
		}

		WallGrid[Index] = true;
		if (!AreAllTilesReachable(WallGrid, GridSize, PlayerStart))
		{
			WallGrid[Index] = false;
			return false;
		}

		return true;
	};

	int32 PlacedWalls = 0;
	int32 Guard = 0;
	const int32 MaxGuard = TotalTiles * TotalTiles;

	while (PlacedWalls < TargetWalls && Guard < MaxGuard)
	{
		++Guard;

		const int32 Seed = FMath::RandRange(0, TotalTiles - 1);
		if (!TryPlaceWall(Seed))
		{
			continue;
		}
		++PlacedWalls;

		const int32 ClusterTarget = FMath::RandRange(2, 8);

		TArray<int32> Frontier;
		Frontier.Add(Seed);
		int32 ClusterSize = 1;

		while (PlacedWalls < TargetWalls && ClusterSize < ClusterTarget && Frontier.Num() > 0)
		{
			const int32 FrontierIndex = FMath::RandRange(0, Frontier.Num() - 1);
			const int32 Current = Frontier[FrontierIndex];
			Frontier.RemoveAtSwap(FrontierIndex);

			const FIntPoint Position(Current % GridSize.X, Current / GridSize.X);

			int32 Order[4] = { 0, 1, 2, 3 };
			for (int32 I = 3; I > 0; --I)
			{
				const int32 J = FMath::RandRange(0, I);
				const int32 Temp = Order[I];
				Order[I] = Order[J];
				Order[J] = Temp;
			}

			for (const int32 DirectionIndex : Order)
			{
				if (PlacedWalls >= TargetWalls || ClusterSize >= ClusterTarget)
				{
					break;
				}

				const FIntPoint NextPosition = Position + Directions[DirectionIndex];
				if (NextPosition.X < 0 || NextPosition.X >= GridSize.X || NextPosition.Y < 0 || NextPosition.Y >= GridSize.Y)
				{
					continue;
				}

				const int32 Next = GridCellIndex(NextPosition, GridSize);
				if (!TryPlaceWall(Next))
				{
					continue;
				}

				++PlacedWalls;
				++ClusterSize;
				Frontier.Add(Next);
			}
		}
	}

	return WallGrid;
}

float AStarterHUD::GetGridMonospacedWidth()
{
	return 0.6f;
}

float AStarterHUD::GetGridLineHeightScale()
{
	return 1.6f;
}

float AStarterHUD::GetGridFontSize(const FVector2D& ViewportSize)
{
	const FIntPoint GridSize = GetGridSize();
	const float MarginFraction = 0.9f;

	const float FontForWidth = ViewportSize.X * MarginFraction / (GridSize.X * GetGridMonospacedWidth());
	const float FontForHeight = ViewportSize.Y * MarginFraction / (GridSize.Y * GetGridLineHeightScale());
	const float FontSize = FMath::Min(FontForWidth, FontForHeight);

	return FMath::Max(1.0f, FontSize);
}

void AStarterHUD::BeginPlay()
{
	Super::BeginPlay();

	FVector2D ReferenceSize = FVector2D::ZeroVector;

	if (const UGameUserSettings* Settings = UGameUserSettings::GetGameUserSettings())
	{
		const FIntPoint Desktop = Settings->GetDesktopResolution();
		if (Desktop.X > 0 && Desktop.Y > 0)
		{
			ReferenceSize = FVector2D(Desktop.X, Desktop.Y);
		}
	}

	if (ReferenceSize.X <= 0.0f || ReferenceSize.Y <= 0.0f)
	{
		if (GEngine != nullptr && GEngine->GameViewport != nullptr && GEngine->GameViewport->Viewport != nullptr)
		{
			const FIntPoint LiveViewport = GEngine->GameViewport->Viewport->GetSizeXY();
			ReferenceSize = FVector2D(LiveViewport.X, LiveViewport.Y);
		}
	}

	if (ReferenceSize.X <= 0.0f || ReferenceSize.Y <= 0.0f)
	{
		ReferenceSize = FVector2D(1920.0f, 1080.0f);
	}

	BaseFontSize = GetHintFontSize(ReferenceSize, 1.0f);
	ViewportSize = ReferenceSize;

	PlayerPosition = GetPlayerStartPosition();
	GoalPosition = FIntPoint::ZeroValue;
	Score = 0;
	WallGrid.Reset();
	Leaderboard.Reset();

	const TArray<FString>& MenuItems = GetMenuItems();

	TSharedRef<SVerticalBox> ContentBox = SNew(SVerticalBox);

	TitleTextBlock = SNew(STextBlock)
		.Text(FText::FromString(GetMenuTitle()))
		.ColorAndOpacity(FLinearColor::White)
		.Justification(ETextJustify::Center);
	ContentBox->AddSlot()
		.HAlign(HAlign_Center)
		.Padding(0.0f, 8.0f)
		[ TitleTextBlock.ToSharedRef() ];

	MenuItemBlocks.Reserve(MenuItems.Num());
	for (int32 Index = 0; Index < MenuItems.Num(); ++Index)
	{
		TSharedPtr<STextBlock> ItemBlock = SNew(STextBlock)
			.Text(FText::FromString(MenuItems[Index]))
			.ColorAndOpacity(FLinearColor::White)
			.Justification(ETextJustify::Center);
		MenuItemBlocks.Add(ItemBlock);
		ContentBox->AddSlot()
			.HAlign(HAlign_Center)
			.Padding(0.0f, 4.0f)
			[ ItemBlock.ToSharedRef() ];
	}

	const TArray<FString>& PauseItems = GetPauseMenuItems();
	PauseItemBlocks.Reserve(PauseItems.Num());
	for (int32 Index = 0; Index < PauseItems.Num(); ++Index)
	{
		TSharedPtr<STextBlock> ItemBlock = SNew(STextBlock)
			.Text(FText::FromString(PauseItems[Index]))
			.ColorAndOpacity(FLinearColor::White)
			.Justification(ETextJustify::Center);
		PauseItemBlocks.Add(ItemBlock);
		ContentBox->AddSlot()
			.HAlign(HAlign_Center)
			.Padding(0.0f, 4.0f)
			[ ItemBlock.ToSharedRef() ];
	}

	SceneTextBlock = SNew(STextBlock)
		.Text(FText::GetEmpty())
		.ColorAndOpacity(FLinearColor::White)
		.Justification(ETextJustify::Center);
	ContentBox->AddSlot()
		.HAlign(HAlign_Center)
		.Padding(0.0f, 16.0f)
		[ SceneTextBlock.ToSharedRef() ];

	MapStyleSet = MakeShareable(new FSlateStyleSet(TEXT("StarterMapStyles")));

	GameGridTextBlock = SNew(SRichTextBlock)
		.Text(FText::GetEmpty())
		.DecoratorStyleSet(MapStyleSet.Get())
		.Justification(ETextJustify::Center);

	ScoreTextBlock = SNew(STextBlock)
		.Text(FText::FromString(GetScoreText(Score)))
		.ColorAndOpacity(FLinearColor::White);

	WinInfoTextBlock = SNew(STextBlock)
		.Text(FText::GetEmpty())
		.ColorAndOpacity(FLinearColor::White)
		.Justification(ETextJustify::Left);

	WinLeaderboardTextBlock = SNew(STextBlock)
		.Text(FText::GetEmpty())
		.ColorAndOpacity(FLinearColor::White)
		.Justification(ETextJustify::Left);

	TSharedRef<SOverlay> Overlay = SNew(SOverlay);
	Overlay->AddSlot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			ContentBox
		];
	Overlay->AddSlot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			GameGridTextBlock.ToSharedRef()
		];
	Overlay->AddSlot()
		.HAlign(HAlign_Right)
		.VAlign(VAlign_Top)
		.Padding(24.0f)
		[
			ScoreTextBlock.ToSharedRef()
		];
	Overlay->AddSlot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			SNew(SHorizontalBox)
				+ SHorizontalBox::Slot()
				.HAlign(HAlign_Right)
				.VAlign(VAlign_Center)
				.Padding(0.0f, 0.0f, 48.0f, 0.0f)
				[ WinInfoTextBlock.ToSharedRef() ]
				+ SHorizontalBox::Slot()
				.HAlign(HAlign_Left)
				.VAlign(VAlign_Center)
				.Padding(48.0f, 0.0f, 0.0f, 0.0f)
				[ WinLeaderboardTextBlock.ToSharedRef() ]
		];

	RootOverlay = Overlay;
	GEngine->GameViewport->AddViewportWidgetContent(Overlay);

	RefreshFontSize();
	RebuildScreen();
}

float AStarterHUD::GetZoomScale() const
{
	return ZoomScale;
}

void AStarterHUD::SetZoomScale(float InZoomScale)
{
	ZoomScale = ClampZoomScale(InZoomScale);
	RefreshFontSize();
}

EStarterScreen AStarterHUD::GetCurrentScreen() const
{
	return CurrentScreen;
}

int32 AStarterHUD::GetMenuSelectedIndex() const
{
	return MenuSelectedIndex;
}

int32 AStarterHUD::GetPauseSelectedIndex() const
{
	return PauseSelectedIndex;
}

void AStarterHUD::NavigateMenu(int32 Direction)
{
	int32 NumItems = 0;
	if (CurrentScreen == EStarterScreen::Menu)
	{
		NumItems = GetMenuItems().Num();
	}
	else if (CurrentScreen == EStarterScreen::PauseScene)
	{
		NumItems = GetPauseMenuItems().Num();
	}
	else
	{
		return;
	}

	if (NumItems <= 0)
	{
		return;
	}

	int32& SelectedIndex = (CurrentScreen == EStarterScreen::Menu) ? MenuSelectedIndex : PauseSelectedIndex;
	SelectedIndex = (SelectedIndex + Direction + NumItems) % NumItems;
	RebuildScreen();
}

void AStarterHUD::SelectMenu()
{
	if (CurrentScreen == EStarterScreen::Menu)
	{
		SelectMenuItem(MenuSelectedIndex);
	}
	else if (CurrentScreen == EStarterScreen::PauseScene)
	{
		SelectPauseMenuItem(PauseSelectedIndex);
	}
}

void AStarterHUD::SelectMenuItem(int32 Index)
{
	if (CurrentScreen != EStarterScreen::Menu)
	{
		return;
	}

	const TArray<FString>& Items = GetMenuItems();
	if (!Items.IsValidIndex(Index))
	{
		return;
	}

	MenuSelectedIndex = Index;
	CurrentScreen = GetScreenForMenuItem(Index);
	if (CurrentScreen == EStarterScreen::GameScene)
	{
		GenerateLevel();
		RefreshFontSize();
	}
	RebuildScreen();
}

void AStarterHUD::SelectPauseMenuItem(int32 Index)
{
	const EStarterScreen Target = GetScreenForPauseMenuItem(Index);
	if (Target == EStarterScreen::GameScene)
	{
		ResumeGame();
	}
	else if (Target == EStarterScreen::Menu)
	{
		ShowMenu();
	}
}

void AStarterHUD::ShowMenu()
{
	CurrentScreen = EStarterScreen::Menu;
	RebuildScreen();
}

void AStarterHUD::RestartGame()
{
	if (CurrentScreen != EStarterScreen::WinScene)
	{
		return;
	}

	GenerateLevel();
	RefreshFontSize();
	CurrentScreen = EStarterScreen::GameScene;
	RebuildScreen();
}

void AStarterHUD::PauseGame()
{
	if (CurrentScreen != EStarterScreen::GameScene)
	{
		return;
	}

	PauseStartTimeSeconds = static_cast<float>(FPlatformTime::Seconds());
	CurrentScreen = EStarterScreen::PauseScene;
	RebuildScreen();
}

void AStarterHUD::ResumeGame()
{
	if (CurrentScreen != EStarterScreen::PauseScene)
	{
		return;
	}

	LevelStartTimeSeconds = ResumeLevelTimer(LevelStartTimeSeconds, PauseStartTimeSeconds, static_cast<float>(FPlatformTime::Seconds()));
	CurrentScreen = EStarterScreen::GameScene;
	RebuildScreen();
}

void AStarterHUD::MovePlayer(const FIntPoint& Delta)
{
	if (CurrentScreen != EStarterScreen::GameScene)
	{
		return;
	}

	const FIntPoint NewPosition = ClampToGrid(PlayerPosition + Delta);
	if (IsWall(NewPosition))
	{
		return;
	}

	PlayerPosition = NewPosition;

	if (PlayerPosition == GoalPosition)
	{
		Score += GetScoreIncrement();

		if (Score >= GetScoreToWin())
		{
			const float Elapsed = static_cast<float>(FPlatformTime::Seconds()) - LevelStartTimeSeconds;
			AddLeaderboardTime(Leaderboard, Elapsed);
			LastCompletionTime = Elapsed;
			CurrentScreen = EStarterScreen::WinScene;
			RebuildScreen();
			return;
		}

		GoalPosition = GetRandomGoalPosition(PlayerPosition, WallGrid);
	}

	RefreshGameScene();
}

int32 AStarterHUD::GetScore() const
{
	return Score;
}

FIntPoint AStarterHUD::GetPlayerPosition() const
{
	return PlayerPosition;
}

FIntPoint AStarterHUD::GetGoalPosition() const
{
	return GoalPosition;
}

bool AStarterHUD::IsWall(const FIntPoint& Position) const
{
	return IsWallAt(Position, GetGridSize(), WallGrid);
}

void AStarterHUD::GenerateLevel()
{
	PlayerPosition = GetPlayerStartPosition();
	WallGrid = GenerateWallGrid(GetGridSize(), PlayerPosition);
	GoalPosition = GetRandomGoalPosition(PlayerPosition, WallGrid);
	Score = 0;
	LevelStartTimeSeconds = static_cast<float>(FPlatformTime::Seconds());
}

FVector2D AStarterHUD::GetCurrentViewportSize() const
{
	if (GEngine != nullptr && GEngine->GameViewport != nullptr && GEngine->GameViewport->Viewport != nullptr)
	{
		const FIntPoint Size = GEngine->GameViewport->Viewport->GetSizeXY();
		if (Size.X > 0 && Size.Y > 0)
		{
			return FVector2D(Size.X, Size.Y);
		}
	}

	return ViewportSize;
}

float AStarterHUD::GetLayoutScale() const
{
	if (RootOverlay.IsValid())
	{
		const float Scale = RootOverlay->GetCachedGeometry().Scale;
		if (Scale > 0.01f)
		{
			return Scale;
		}
	}

	return 1.0f;
}

void AStarterHUD::RefreshFontSize()
{
	const int32 FontSize = FMath::RoundToInt(BaseFontSize * ZoomScale);
	const FSlateFontInfo Font = FCoreStyle::GetDefaultFontStyle("Regular", FontSize);

	if (TitleTextBlock.IsValid())
	{
		TitleTextBlock->SetFont(Font);
	}

	for (const TSharedPtr<STextBlock>& Block : MenuItemBlocks)
	{
		if (Block.IsValid())
		{
			Block->SetFont(Font);
		}
	}

	for (const TSharedPtr<STextBlock>& Block : PauseItemBlocks)
	{
		if (Block.IsValid())
		{
			Block->SetFont(Font);
		}
	}

	if (SceneTextBlock.IsValid())
	{
		SceneTextBlock->SetFont(Font);
	}

	if (ScoreTextBlock.IsValid())
	{
		ScoreTextBlock->SetFont(Font);
	}

	FVector2D GridViewportSize = GetCurrentViewportSize();
	const float LayoutScale = GetLayoutScale();
	if (LayoutScale > 0.01f)
	{
		GridViewportSize /= LayoutScale;
	}

	if (GridViewportSize.X <= 0.0f || GridViewportSize.Y <= 0.0f)
	{
		GridViewportSize = FVector2D(1920.0f, 1080.0f);
	}

	const int32 WinFontSize = FMath::Max(1, FMath::RoundToInt(GetWinSceneFontSize(GridViewportSize)));
	const FSlateFontInfo WinFont = FCoreStyle::GetDefaultFontStyle("Regular", WinFontSize);

	if (WinInfoTextBlock.IsValid())
	{
		WinInfoTextBlock->SetFont(WinFont);
	}

	if (WinLeaderboardTextBlock.IsValid())
	{
		WinLeaderboardTextBlock->SetFont(WinFont);
	}

	const int32 GridFontSize = FMath::Max(1, FMath::RoundToInt(GetGridFontSize(GridViewportSize) * ZoomScale));
	FSlateFontInfo MonospacedFont = FCoreStyle::GetDefaultFontStyle("Regular", GridFontSize);
	MonospacedFont.bForceMonospaced = true;
	MonospacedFont.MonospacedWidth = GetGridMonospacedWidth();

	if (MapStyleSet.IsValid())
	{
		const auto MakeMapStyle = [&MonospacedFont](const FLinearColor& Color)
		{
			FTextBlockStyle Style = FTextBlockStyle::GetDefault();
			Style.SetFont(MonospacedFont);
			Style.SetColorAndOpacity(Color);
			return Style;
		};

		MapStyleSet->Set(TEXT("Floor"), MakeMapStyle(GetFloorColor()));
		MapStyleSet->Set(TEXT("Player"), MakeMapStyle(GetPlayerColor()));
		MapStyleSet->Set(TEXT("Wall"), MakeMapStyle(GetWallColor()));
		MapStyleSet->Set(TEXT("Goal"), MakeMapStyle(GetGoalColor()));
	}

	if (GameGridTextBlock.IsValid())
	{
		FTextBlockStyle DefaultMapStyle = FTextBlockStyle::GetDefault();
		DefaultMapStyle.SetFont(MonospacedFont);
		GameGridTextBlock->SetTextStyle(DefaultMapStyle);
		GameGridTextBlock->Refresh();
	}
}

void AStarterHUD::RebuildScreen()
{
	const TArray<FString>& MenuItems = GetMenuItems();
	const TArray<FString>& PauseItems = GetPauseMenuItems();
	const bool bInMenu = (CurrentScreen == EStarterScreen::Menu);
	const bool bInPause = (CurrentScreen == EStarterScreen::PauseScene);
	const bool bInGame = (CurrentScreen == EStarterScreen::GameScene);
	const bool bInWin = (CurrentScreen == EStarterScreen::WinScene);
	const bool bInTextScene = (CurrentScreen == EStarterScreen::SettingsScene) || (CurrentScreen == EStarterScreen::Help);

	if (TitleTextBlock.IsValid())
	{
		const bool bShowTitle = bInMenu || bInPause;
		TitleTextBlock->SetVisibility(bShowTitle ? EVisibility::Visible : EVisibility::Collapsed);
		if (bInMenu)
		{
			TitleTextBlock->SetText(FText::FromString(GetMenuTitle()));
		}
		else if (bInPause)
		{
			TitleTextBlock->SetText(FText::FromString(GetPauseMenuTitle()));
		}
	}

	for (int32 Index = 0; Index < MenuItemBlocks.Num(); ++Index)
	{
		const TSharedPtr<STextBlock>& Block = MenuItemBlocks[Index];
		if (!Block.IsValid())
		{
			continue;
		}

		Block->SetVisibility(bInMenu ? EVisibility::Visible : EVisibility::Collapsed);

		if (bInMenu && Index < MenuItems.Num())
		{
			const bool bSelected = (Index == MenuSelectedIndex);
			const FString Prefix = bSelected ? TEXT("> ") : TEXT("  ");
			Block->SetText(FText::FromString(Prefix + GetMenuLabel(Index)));
			Block->SetColorAndOpacity(bSelected ? FLinearColor::Yellow : FLinearColor::White);
		}
	}

	for (int32 Index = 0; Index < PauseItemBlocks.Num(); ++Index)
	{
		const TSharedPtr<STextBlock>& Block = PauseItemBlocks[Index];
		if (!Block.IsValid())
		{
			continue;
		}

		Block->SetVisibility(bInPause ? EVisibility::Visible : EVisibility::Collapsed);

		if (bInPause && Index < PauseItems.Num())
		{
			const bool bSelected = (Index == PauseSelectedIndex);
			const FString Prefix = bSelected ? TEXT("> ") : TEXT("  ");
			Block->SetText(FText::FromString(Prefix + PauseItems[Index]));
			Block->SetColorAndOpacity(bSelected ? FLinearColor::Yellow : FLinearColor::White);
		}
	}

	if (SceneTextBlock.IsValid())
	{
		SceneTextBlock->SetVisibility(bInTextScene ? EVisibility::Visible : EVisibility::Collapsed);
		if (bInTextScene)
		{
			SceneTextBlock->SetText(FText::FromString(GetScreenText(CurrentScreen)));
		}
	}

	if (WinInfoTextBlock.IsValid())
	{
		WinInfoTextBlock->SetVisibility(bInWin ? EVisibility::Visible : EVisibility::Collapsed);
		if (bInWin)
		{
			WinInfoTextBlock->SetText(FText::FromString(GetWinSceneInfoText(LastCompletionTime)));
		}
	}

	if (WinLeaderboardTextBlock.IsValid())
	{
		WinLeaderboardTextBlock->SetVisibility(bInWin ? EVisibility::Visible : EVisibility::Collapsed);
		if (bInWin)
		{
			WinLeaderboardTextBlock->SetText(FText::FromString(TEXT("Leaderboard:\n") + GetLeaderboardText(Leaderboard)));
		}
	}

	if (GameGridTextBlock.IsValid())
	{
		GameGridTextBlock->SetVisibility(bInGame ? EVisibility::Visible : EVisibility::Collapsed);
	}

	if (ScoreTextBlock.IsValid())
	{
		ScoreTextBlock->SetVisibility(bInGame ? EVisibility::Visible : EVisibility::Collapsed);
	}

	if (bInGame)
	{
		RefreshGameScene();
	}
}

void AStarterHUD::RefreshGameScene()
{
	if (GameGridTextBlock.IsValid())
	{
		GameGridTextBlock->SetText(FText::FromString(RenderGameSceneMarkup(PlayerPosition, GoalPosition, WallGrid)));
	}

	if (ScoreTextBlock.IsValid())
	{
		ScoreTextBlock->SetText(FText::FromString(GetScoreText(Score)));
	}
}
