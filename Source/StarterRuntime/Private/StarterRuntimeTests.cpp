// Copyright (c) 2025 Daft Software.

#include "StarterRuntimeTests.h"
#include "StarterGameMode.h"
#include "StarterHUD.h"

#include "GameFramework/GameUserSettings.h"
#include "GenericPlatform/GenericWindow.h"
#include "InputCoreTypes.h"
#include "Misc/AutomationTest.h"
#include "UObject/UObjectGlobals.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterHintTextTest,
	"StarterRuntime.Text.HintText",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterHintTextTest::RunTest(const FString& Parameters)
{
	const FString Hint = AStarterHUD::GetHintText();
	TestEqual(TEXT("Hint text matches"), Hint, FString(TEXT("hello!\n\nwasd / arrows - move\nup / down - navigate\nenter - select\nesc - back\nctrl+q - quit\nf11 - toggle fullscreen\n+ / - - zoom")));
	TestTrue(TEXT("Hint mentions movement keys"), Hint.Contains(TEXT("wasd")));
	TestTrue(TEXT("Hint mentions navigation keys"), Hint.Contains(TEXT("navigate")));
	TestTrue(TEXT("Hint mentions select key"), Hint.Contains(TEXT("enter")));
	TestTrue(TEXT("Hint mentions back key"), Hint.Contains(TEXT("esc")));
	TestTrue(TEXT("Hint mentions quit chord"), Hint.Contains(TEXT("ctrl+q")));
	TestTrue(TEXT("Hint mentions fullscreen key"), Hint.Contains(TEXT("f11")));
	TestTrue(TEXT("Hint mentions zoom keys"), Hint.Contains(TEXT("+")) && Hint.Contains(TEXT("zoom")));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterGameModeWiringTest,
	"StarterRuntime.Wiring.GameModeDefaults",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterGameModeWiringTest::RunTest(const FString& Parameters)
{
	const AStarterGameMode* GameMode = GetDefault<AStarterGameMode>();
	TestTrue(TEXT("HUD class is StarterHUD"), GameMode->HUDClass == AStarterHUD::StaticClass());
	TestTrue(TEXT("PlayerController class is StarterPlayerController"), GameMode->PlayerControllerClass == AStarterPlayerController::StaticClass());
	TestTrue(TEXT("No default pawn"), GameMode->DefaultPawnClass == nullptr);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterBackKeyTest,
	"StarterRuntime.Input.BackKey",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterBackKeyTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Back key is Escape"), AStarterPlayerController::GetBackKey() == EKeys::Escape);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterExitChordTest,
	"StarterRuntime.Input.ExitChord",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterExitChordTest::RunTest(const FString& Parameters)
{
	const TArray<FKey>& ModifierKeys = AStarterPlayerController::GetExitModifierKeys();

	TestTrue(TEXT("Exit key is Q"), AStarterPlayerController::GetExitKey() == EKeys::Q);
	TestTrue(TEXT("Exit modifier includes left ctrl"), ModifierKeys.Contains(EKeys::LeftControl));
	TestTrue(TEXT("Exit modifier includes right ctrl"), ModifierKeys.Contains(EKeys::RightControl));
	TestTrue(TEXT("Q with ctrl is exit"), AStarterPlayerController::IsExitChord(EKeys::Q, true));
	TestTrue(TEXT("Q without ctrl is not exit"), !AStarterPlayerController::IsExitChord(EKeys::Q, false));
	TestTrue(TEXT("Other key with ctrl is not exit"), !AStarterPlayerController::IsExitChord(EKeys::Escape, true));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterToggleFullscreenKeyTest,
	"StarterRuntime.Input.ToggleFullscreenKey",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterToggleFullscreenKeyTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Toggle fullscreen key is F11"), AStarterPlayerController::GetToggleFullscreenKey() == EKeys::F11);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterZoomKeysTest,
	"StarterRuntime.Input.ZoomKeys",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterZoomKeysTest::RunTest(const FString& Parameters)
{
	const TArray<FKey>& ZoomInKeys = AStarterPlayerController::GetZoomInKeys();
	const TArray<FKey>& ZoomOutKeys = AStarterPlayerController::GetZoomOutKeys();

	TestTrue(TEXT("Zoom in includes numpad +"), ZoomInKeys.Contains(EKeys::Add));
	TestTrue(TEXT("Zoom in includes equals key"), ZoomInKeys.Contains(EKeys::Equals));
	TestTrue(TEXT("Zoom out includes numpad -"), ZoomOutKeys.Contains(EKeys::Subtract));
	TestTrue(TEXT("Zoom out includes hyphen key"), ZoomOutKeys.Contains(EKeys::Hyphen));
	TestTrue(TEXT("Zoom step is positive"), AStarterPlayerController::GetZoomStep() > 0.0f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterBackActionTest,
	"StarterRuntime.Input.BackRouting",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterBackActionTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Back from game pauses"), AStarterPlayerController::GetBackAction(EStarterScreen::GameScene) == EStarterBackAction::Pause);
	TestTrue(TEXT("Back from pause resumes"), AStarterPlayerController::GetBackAction(EStarterScreen::PauseScene) == EStarterBackAction::Resume);
	TestTrue(TEXT("Back from settings goes to menu"), AStarterPlayerController::GetBackAction(EStarterScreen::SettingsScene) == EStarterBackAction::MainMenu);
	TestTrue(TEXT("Back from help goes to menu"), AStarterPlayerController::GetBackAction(EStarterScreen::Help) == EStarterBackAction::MainMenu);
	TestTrue(TEXT("Back from win goes to menu"), AStarterPlayerController::GetBackAction(EStarterScreen::WinScene) == EStarterBackAction::MainMenu);
	TestTrue(TEXT("Back from menu does nothing"), AStarterPlayerController::GetBackAction(EStarterScreen::Menu) == EStarterBackAction::None);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterToggleFullscreenWiringTest,
	"StarterRuntime.Input.F11RequestsFullscreenToggle",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterToggleFullscreenWiringTest::RunTest(const FString& Parameters)
{
	AStarterTestPlayerController* PlayerController = NewObject<AStarterTestPlayerController>();
	PlayerController->OnToggleFullscreenPressed(EKeys::F11);
	TestTrue(TEXT("F11 requests fullscreen toggle"), PlayerController->bToggleFullscreenRequested);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterZoomWiringTest,
	"StarterRuntime.Input.ZoomRequestsResize",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterZoomWiringTest::RunTest(const FString& Parameters)
{
	AStarterTestPlayerController* PlayerController = NewObject<AStarterTestPlayerController>();
	PlayerController->OnZoomInPressed(EKeys::Add);
	TestTrue(TEXT("Zoom in requests a positive step"), PlayerController->ZoomDeltaReceived == AStarterPlayerController::GetZoomStep());

	PlayerController->OnZoomOutPressed(EKeys::Subtract);
	TestTrue(TEXT("Zoom out requests a negative step"), PlayerController->ZoomDeltaReceived == -AStarterPlayerController::GetZoomStep());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterHintFontSizeTest,
	"StarterRuntime.Text.HintFontScalesWithResolution",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterHintFontSizeTest::RunTest(const FString& Parameters)
{
	const float FontSize1080 = AStarterHUD::GetHintFontSize(FVector2D(1920.0f, 1080.0f));
	const float FontSize4K = AStarterHUD::GetHintFontSize(FVector2D(3840.0f, 2160.0f));

	TestTrue(TEXT("Font size is positive"), FontSize1080 > 0.0f);
	TestTrue(TEXT("Font scales with resolution (4K larger than 1080p)"), FontSize4K > FontSize1080);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterHintFontZoomTest,
	"StarterRuntime.Text.HintFontScalesWithZoom",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterHintFontZoomTest::RunTest(const FString& Parameters)
{
	const FVector2D Viewport(1920.0f, 1080.0f);
	const float Base = AStarterHUD::GetHintFontSize(Viewport, 1.0f);
	const float ZoomedIn = AStarterHUD::GetHintFontSize(Viewport, 2.0f);
	const float ZoomedOut = AStarterHUD::GetHintFontSize(Viewport, AStarterHUD::GetMinZoomScale());

	TestTrue(TEXT("Zoom in grows the font"), ZoomedIn > Base);
	TestTrue(TEXT("Zoom out shrinks the font"), ZoomedOut < Base);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterZoomClampTest,
	"StarterRuntime.Text.ZoomScaleClamped",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterZoomClampTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Lower bound enforced"), AStarterHUD::ClampZoomScale(0.0f) == AStarterHUD::GetMinZoomScale());
	TestTrue(TEXT("Upper bound enforced"), AStarterHUD::ClampZoomScale(100.0f) == AStarterHUD::GetMaxZoomScale());
	TestTrue(TEXT("In-range value preserved"), AStarterHUD::ClampZoomScale(1.0f) == 1.0f);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterDisplaySettingsTest,
	"StarterRuntime.Display.NativeResolutionDefaults",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterDisplaySettingsTest::RunTest(const FString& Parameters)
{
	const UGameUserSettings* Defaults = GetDefault<UGameUserSettings>();
	TestTrue(TEXT("Windowed fullscreen by default"), Defaults->GetFullscreenMode() == EWindowMode::WindowedFullscreen);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMenuItemsTest,
	"StarterRuntime.Menu.Items",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMenuItemsTest::RunTest(const FString& Parameters)
{
	const TArray<FString>& Items = AStarterHUD::GetMenuItems();

	TestTrue(TEXT("Menu has four items"), Items.Num() == 4);
	TestEqual(TEXT("First item is Enter Game"), Items[0], FString(TEXT("Enter Game")));
	TestEqual(TEXT("Second item is Settings"), Items[1], FString(TEXT("Settings")));
	TestEqual(TEXT("Third item is Hints/Help"), Items[2], FString(TEXT("Hints/Help")));
	TestEqual(TEXT("Fourth item is Exit"), Items[3], FString(TEXT("Exit")));
	TestTrue(TEXT("Exit is the last item"), AStarterHUD::GetExitMenuItemIndex() == 3);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMenuScreenMappingTest,
	"StarterRuntime.Menu.ScreenMapping",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMenuScreenMappingTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Enter Game maps to game scene"), AStarterHUD::GetScreenForMenuItem(0) == EStarterScreen::GameScene);
	TestTrue(TEXT("Settings maps to settings scene"), AStarterHUD::GetScreenForMenuItem(1) == EStarterScreen::SettingsScene);
	TestTrue(TEXT("Hints/Help maps to help"), AStarterHUD::GetScreenForMenuItem(2) == EStarterScreen::Help);
	TestTrue(TEXT("Exit maps back to menu"), AStarterHUD::GetScreenForMenuItem(3) == EStarterScreen::Menu);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterScreenTextTest,
	"StarterRuntime.Menu.ScreenText",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterScreenTextTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("Game scene text"), AStarterHUD::GetScreenText(EStarterScreen::GameScene), FString(TEXT("Game Scene")));
	TestEqual(TEXT("Settings scene text"), AStarterHUD::GetScreenText(EStarterScreen::SettingsScene), FString(TEXT("Setting Scene")));
	TestTrue(TEXT("Help screen shows hint text"), AStarterHUD::GetScreenText(EStarterScreen::Help).Contains(TEXT("f11")));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMenuKeysTest,
	"StarterRuntime.Menu.Keys",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMenuKeysTest::RunTest(const FString& Parameters)
{
	const TArray<FKey>& UpKeys = AStarterPlayerController::GetMenuUpKeys();
	const TArray<FKey>& DownKeys = AStarterPlayerController::GetMenuDownKeys();

	TestTrue(TEXT("Up includes arrow up"), UpKeys.Contains(EKeys::Up));
	TestTrue(TEXT("Down includes arrow down"), DownKeys.Contains(EKeys::Down));
	TestTrue(TEXT("Confirm key is Enter"), AStarterPlayerController::GetMenuConfirmKey() == EKeys::Enter);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMenuWiringTest,
	"StarterRuntime.Menu.InputWiring",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMenuWiringTest::RunTest(const FString& Parameters)
{
	AStarterTestPlayerController* PlayerController = NewObject<AStarterTestPlayerController>();

	PlayerController->OnMenuUpPressed(EKeys::Up);
	TestTrue(TEXT("Up requests navigate up"), PlayerController->MenuDirectionReceived == -1);

	PlayerController->OnMenuDownPressed(EKeys::Down);
	TestTrue(TEXT("Down requests navigate down"), PlayerController->MenuDirectionReceived == 1);

	PlayerController->OnMenuConfirmPressed(EKeys::Enter);
	TestTrue(TEXT("Confirm requests selection"), PlayerController->bConfirmMenuRequested);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterRestartKeyTest,
	"StarterRuntime.Input.RestartKey",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterRestartKeyTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Restart key is R"), AStarterPlayerController::GetRestartKey() == EKeys::R);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterRestartWiringTest,
	"StarterRuntime.Input.RestartWiring",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterRestartWiringTest::RunTest(const FString& Parameters)
{
	AStarterTestPlayerController* PlayerController = NewObject<AStarterTestPlayerController>();
	PlayerController->OnRestartPressed(EKeys::R);
	TestTrue(TEXT("R requests restart"), PlayerController->bRestartRequested);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMenuShortcutKeysTest,
	"StarterRuntime.Menu.ShortcutKeys",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMenuShortcutKeysTest::RunTest(const FString& Parameters)
{
	const TArray<FKey>& ShortcutKeys = AStarterPlayerController::GetMenuShortcutKeys();

	TestTrue(TEXT("One shortcut per selectable menu item"), ShortcutKeys.Num() == AStarterHUD::GetMenuItems().Num() - 1);
	TestTrue(TEXT("Enter Game shortcut is E"), ShortcutKeys[0] == EKeys::E);
	TestTrue(TEXT("Settings shortcut is S"), ShortcutKeys[1] == EKeys::S);
	TestTrue(TEXT("Hints/Help shortcut is H"), ShortcutKeys[2] == EKeys::H);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMenuShortcutLabelsTest,
	"StarterRuntime.Menu.ShortcutLabels",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMenuShortcutLabelsTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("Shortcut text is bracketed and lowercased"), AStarterHUD::GetShortcutText(EKeys::E), FString(TEXT("[e]")));
	TestEqual(TEXT("Restart label shows its shortcut"), AStarterHUD::GetRestartLabel(), FString(TEXT("Restart [r]")));
	TestEqual(TEXT("Exit shortcut text shows ctrl modifier"), AStarterHUD::GetExitShortcutText(), FString(TEXT("[ctrl+q]")));

	TestTrue(TEXT("Enter Game label shows shortcut"), AStarterHUD::GetMenuLabel(0).Contains(TEXT("[e]")));
	TestTrue(TEXT("Settings label shows shortcut"), AStarterHUD::GetMenuLabel(1).Contains(TEXT("[s]")));
	TestTrue(TEXT("Hints/Help label shows shortcut"), AStarterHUD::GetMenuLabel(2).Contains(TEXT("[h]")));
	TestTrue(TEXT("Exit label shows shortcut"), AStarterHUD::GetMenuLabel(3).Contains(TEXT("[ctrl+q]")));

	TestEqual(TEXT("Out of range label is empty"), AStarterHUD::GetMenuLabel(99), FString(TEXT("")));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMenuShortcutWiringTest,
	"StarterRuntime.Menu.ShortcutWiring",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMenuShortcutWiringTest::RunTest(const FString& Parameters)
{
	AStarterTestPlayerController* PlayerController = NewObject<AStarterTestPlayerController>();

	PlayerController->OnMenuShortcutPressed(EKeys::E);
	TestTrue(TEXT("E selects Enter Game"), PlayerController->SelectedMenuItemIndex == 0);

	PlayerController->OnMenuShortcutPressed(EKeys::H);
	TestTrue(TEXT("H selects Hints/Help"), PlayerController->SelectedMenuItemIndex == 2);

	PlayerController->OnMenuShortcutPressed(EKeys::Q);
	TestTrue(TEXT("Q is not a menu shortcut"), PlayerController->SelectedMenuItemIndex == 2);

	PlayerController->OnMenuShortcutPressed(EKeys::Z);
	TestTrue(TEXT("Unmapped key selects nothing"), PlayerController->SelectedMenuItemIndex == 2);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterPauseMenuTest,
	"StarterRuntime.Menu.PauseMenu",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterPauseMenuTest::RunTest(const FString& Parameters)
{
	const TArray<FString>& Items = AStarterHUD::GetPauseMenuItems();

	TestEqual(TEXT("Pause title is Paused"), AStarterHUD::GetPauseMenuTitle(), FString(TEXT("Paused")));
	TestTrue(TEXT("Pause menu has two items"), Items.Num() == 2);
	TestEqual(TEXT("First item is Continue"), Items[0], FString(TEXT("Continue")));
	TestEqual(TEXT("Second item is Main Menu"), Items[1], FString(TEXT("Main Menu")));
	TestTrue(TEXT("Continue resumes the game"), AStarterHUD::GetScreenForPauseMenuItem(0) == EStarterScreen::GameScene);
	TestTrue(TEXT("Main Menu goes to the menu"), AStarterHUD::GetScreenForPauseMenuItem(1) == EStarterScreen::Menu);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterPauseTimerTest,
	"StarterRuntime.Game.PauseTimer",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterPauseTimerTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Resume shifts start time by paused duration"), AStarterHUD::ResumeLevelTimer(100.0f, 105.0f, 108.0f) == 103.0f);
	TestTrue(TEXT("Zero-length pause keeps start time"), AStarterHUD::ResumeLevelTimer(100.0f, 108.0f, 108.0f) == 100.0f);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMoveKeysTest,
	"StarterRuntime.Game.MoveKeys",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMoveKeysTest::RunTest(const FString& Parameters)
{
	const TArray<FKey>& UpKeys = AStarterPlayerController::GetMoveUpKeys();
	const TArray<FKey>& DownKeys = AStarterPlayerController::GetMoveDownKeys();
	const TArray<FKey>& LeftKeys = AStarterPlayerController::GetMoveLeftKeys();
	const TArray<FKey>& RightKeys = AStarterPlayerController::GetMoveRightKeys();

	TestTrue(TEXT("Move up includes W"), UpKeys.Contains(EKeys::W));
	TestTrue(TEXT("Move down includes S"), DownKeys.Contains(EKeys::S));
	TestTrue(TEXT("Move left includes A"), LeftKeys.Contains(EKeys::A));
	TestTrue(TEXT("Move right includes D"), RightKeys.Contains(EKeys::D));
	TestTrue(TEXT("Move up includes arrow up"), UpKeys.Contains(EKeys::Up));
	TestTrue(TEXT("Move down includes arrow down"), DownKeys.Contains(EKeys::Down));
	TestTrue(TEXT("Move left includes arrow left"), LeftKeys.Contains(EKeys::Left));
	TestTrue(TEXT("Move right includes arrow right"), RightKeys.Contains(EKeys::Right));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMoveWiringTest,
	"StarterRuntime.Game.MoveDirection",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMoveWiringTest::RunTest(const FString& Parameters)
{
	using PC = AStarterPlayerController;

	TestTrue(TEXT("No keys = no movement"), PC::ComputeMovementDirection(false, false, false, false) == FIntPoint::ZeroValue);
	TestTrue(TEXT("W moves up"), PC::ComputeMovementDirection(true, false, false, false) == FIntPoint(0, -1));
	TestTrue(TEXT("S moves down"), PC::ComputeMovementDirection(false, true, false, false) == FIntPoint(0, 1));
	TestTrue(TEXT("A moves left"), PC::ComputeMovementDirection(false, false, true, false) == FIntPoint(-1, 0));
	TestTrue(TEXT("D moves right"), PC::ComputeMovementDirection(false, false, false, true) == FIntPoint(1, 0));
	TestTrue(TEXT("W+A moves diagonally"), PC::ComputeMovementDirection(true, false, true, false) == FIntPoint(-1, -1));
	TestTrue(TEXT("A+D cancels on X"), PC::ComputeMovementDirection(false, false, true, true) == FIntPoint::ZeroValue);
	TestTrue(TEXT("W+S cancels on Y"), PC::ComputeMovementDirection(true, true, false, false) == FIntPoint::ZeroValue);
	TestTrue(TEXT("Move interval positive"), PC::GetMoveInterval() > 0.0f);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterGridTest,
	"StarterRuntime.Game.Grid",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterGridTest::RunTest(const FString& Parameters)
{
	const FIntPoint GridSize = AStarterHUD::GetGridSize();
	TestTrue(TEXT("Grid width positive"), GridSize.X > 1);
	TestTrue(TEXT("Grid height positive"), GridSize.Y > 1);

	const FIntPoint Start = AStarterHUD::GetPlayerStartPosition();
	TestTrue(TEXT("Player start within grid"), Start.X >= 0 && Start.X < GridSize.X && Start.Y >= 0 && Start.Y < GridSize.Y);

	const FIntPoint Clamped = AStarterHUD::ClampToGrid(FIntPoint(-5, GridSize.Y + 10));
	TestTrue(TEXT("Clamp lower X"), Clamped.X == 0);
	TestTrue(TEXT("Clamp upper Y"), Clamped.Y == GridSize.Y - 1);

	const TArray<bool> NoWalls;
	const FIntPoint Excluded(3, 3);
	for (int32 Index = 0; Index < 10; ++Index)
	{
		const FIntPoint Goal = AStarterHUD::GetRandomGoalPosition(Excluded, NoWalls);
		TestTrue(TEXT("Goal within grid"), Goal.X >= 0 && Goal.X < GridSize.X && Goal.Y >= 0 && Goal.Y < GridSize.Y);
		TestTrue(TEXT("Goal avoids player"), Goal != Excluded);
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterRenderGameSceneTest,
	"StarterRuntime.Game.RenderScene",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterRenderGameSceneTest::RunTest(const FString& Parameters)
{
	const FIntPoint GridSize = AStarterHUD::GetGridSize();
	const FIntPoint Player(2, 1);
	const FIntPoint Goal(4, 3);
	const FIntPoint Wall(0, 0);
	const FIntPoint Empty(6, 5);

	TArray<bool> WallGrid;
	WallGrid.Init(false, GridSize.X * GridSize.Y);
	WallGrid[Wall.Y * GridSize.X + Wall.X] = true;

	const FString Scene = AStarterHUD::RenderGameScene(Player, Goal, WallGrid);
	const int32 Stride = GridSize.X + 1;

	TestTrue(TEXT("Player rendered as P"), Scene[Player.Y * Stride + Player.X] == TEXT('P'));
	TestTrue(TEXT("Goal rendered as O"), Scene[Goal.Y * Stride + Goal.X] == TEXT('O'));
	TestTrue(TEXT("Wall rendered as X"), Scene[Wall.Y * Stride + Wall.X] == TEXT('X'));
	TestTrue(TEXT("Empty rendered as ."), Scene[Empty.Y * Stride + Empty.X] == TEXT('.'));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMapColorTest,
	"StarterRuntime.Game.MapColors",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMapColorTest::RunTest(const FString& Parameters)
{
	const FIntPoint GridSize = AStarterHUD::GetGridSize();
	const FIntPoint Player(2, 1);
	const FIntPoint Goal(4, 3);
	const FIntPoint Wall(0, 0);
	const FIntPoint Empty(6, 5);

	TArray<bool> WallGrid;
	WallGrid.Init(false, GridSize.X * GridSize.Y);
	WallGrid[Wall.Y * GridSize.X + Wall.X] = true;

	const FString Markup = AStarterHUD::RenderGameSceneMarkup(Player, Goal, WallGrid);

	TestTrue(TEXT("Markup wraps player with Player style"), Markup.Contains(TEXT("<Player>P</>")));
	TestTrue(TEXT("Markup wraps goal with Goal style"), Markup.Contains(TEXT("<Goal>O</>")));
	TestTrue(TEXT("Markup wraps wall with Wall style"), Markup.Contains(TEXT("<Wall>X</>")));
	TestTrue(TEXT("Markup wraps floor with Floor style"), Markup.Contains(TEXT("<Floor>.</>")));

	const FLinearColor FloorColor = AStarterHUD::GetFloorColor();
	const FLinearColor PlayerColor = AStarterHUD::GetPlayerColor();
	const FLinearColor WallColor = AStarterHUD::GetWallColor();
	const FLinearColor GoalColor = AStarterHUD::GetGoalColor();

	TestTrue(TEXT("Floor is dark gray"), FloorColor.Equals(FLinearColor(0.35f, 0.35f, 0.35f), 0.001f));
	TestTrue(TEXT("Player is neon green"), PlayerColor.G > 0.9f && PlayerColor.R < 0.4f && PlayerColor.B < 0.4f);
	TestTrue(TEXT("Wall is white"), WallColor.Equals(FLinearColor::White, 0.001f));
	TestTrue(TEXT("Goal is gold"), GoalColor.R > 0.9f && GoalColor.G > 0.8f && GoalColor.B < 0.2f);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterScoreTest,
	"StarterRuntime.Game.Score",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterScoreTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("Score starts at zero text"), AStarterHUD::GetScoreText(0), FString(TEXT("Score: 0")));
	TestEqual(TEXT("Score increments text"), AStarterHUD::GetScoreText(3), FString(TEXT("Score: 3")));
	TestTrue(TEXT("Score increment is one"), AStarterHUD::GetScoreIncrement() == 1);
	TestTrue(TEXT("Win score is ten"), AStarterHUD::GetScoreToWin() == 10);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterLeaderboardTest,
	"StarterRuntime.Game.Leaderboard",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterLeaderboardTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Leaderboard keeps ten entries"), AStarterHUD::GetMaxLeaderboardEntries() == 10);

	TArray<float> Leaderboard;
	AStarterHUD::AddLeaderboardTime(Leaderboard, 5.0f);
	AStarterHUD::AddLeaderboardTime(Leaderboard, 3.0f);
	AStarterHUD::AddLeaderboardTime(Leaderboard, 4.0f);

	TestTrue(TEXT("Leaderboard sorts fastest first"), Leaderboard.Num() == 3 && Leaderboard[0] == 3.0f && Leaderboard[1] == 4.0f && Leaderboard[2] == 5.0f);

	TArray<float> Many;
	for (int32 Index = 0; Index < 20; ++Index)
	{
		AStarterHUD::AddLeaderboardTime(Many, 20.0f - static_cast<float>(Index));
	}

	TestTrue(TEXT("Leaderboard trimmed to top ten"), Many.Num() == 10);
	TestTrue(TEXT("Fastest time is first"), Many[0] == 1.0f);
	TestTrue(TEXT("Slowest kept time is tenth"), Many[9] == 10.0f);

	const FString LeaderboardText = AStarterHUD::GetLeaderboardText(Leaderboard);
	TestTrue(TEXT("Leaderboard text ranks entries"), LeaderboardText.Contains(TEXT("1. ")) && LeaderboardText.Contains(TEXT("2. ")) && LeaderboardText.Contains(TEXT("3. ")));

	const auto CountNewlines = [](const FString& Text) -> int32
	{
		int32 Count = 0;
		for (const TCHAR Character : Text)
		{
			if (Character == TEXT('\n'))
			{
				++Count;
			}
		}
		return Count;
	};

	TestTrue(TEXT("Partial leaderboard prerenders all ten rows"), CountNewlines(LeaderboardText) == 9);
	TestTrue(TEXT("Empty rows show a placeholder"), LeaderboardText.Contains(TEXT("10. -")));

	const FString EmptyLeaderboard = AStarterHUD::GetLeaderboardText(TArray<float>());
	TestTrue(TEXT("Empty leaderboard still renders ten rows"), CountNewlines(EmptyLeaderboard) == 9);
	TestTrue(TEXT("Empty leaderboard starts at rank one"), EmptyLeaderboard.Contains(TEXT("1. -")));

	TestEqual(TEXT("Time formatted with two decimals"), AStarterHUD::FormatTime(12.5f), FString(TEXT("12.50s")));
	TestTrue(TEXT("Win text announces victory"), AStarterHUD::GetWinText(7.25f).Contains(TEXT("You Win")));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterWinSceneRestartTextTest,
	"StarterRuntime.Game.WinSceneRestart",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterWinSceneRestartTextTest::RunTest(const FString& Parameters)
{
	const FString InfoText = AStarterHUD::GetWinSceneInfoText(7.25f);

	TestTrue(TEXT("Win scene info announces victory"), InfoText.Contains(TEXT("You Win")));
	TestTrue(TEXT("Win scene info shows time"), InfoText.Contains(TEXT("7.25s")));
	TestTrue(TEXT("Win scene info shows restart option"), InfoText.Contains(AStarterHUD::GetRestartLabel()));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterWinSceneFitsScreenTest,
	"StarterRuntime.Game.WinSceneFitsScreen",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterWinSceneFitsScreenTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Win scene shows header plus ten rows"), AStarterHUD::GetWinSceneLineCount() == 1 + AStarterHUD::GetMaxLeaderboardEntries());

	const FVector2D Resolutions[] = {
		FVector2D(1280.0f, 720.0f),    // 720p
		FVector2D(1920.0f, 1080.0f),   // 1080p
		FVector2D(2560.0f, 1440.0f),   // 2K
		FVector2D(3840.0f, 2160.0f),   // 4K
	};

	for (const FVector2D& Viewport : Resolutions)
	{
		const float FontSize = AStarterHUD::GetWinSceneFontSize(Viewport);
		const float TotalHeight = static_cast<float>(AStarterHUD::GetWinSceneLineCount()) * AStarterHUD::GetWinSceneLineHeightScale() * FontSize;

		TestTrue(TEXT("Win scene font is positive"), FontSize > 0.0f);
		TestTrue(TEXT("All leaderboard rows fit the screen height"), TotalHeight <= Viewport.Y);
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterGridFitsScreenTest,
	"StarterRuntime.Game.GridFitsScreen",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterGridFitsScreenTest::RunTest(const FString& Parameters)
{
	const FIntPoint GridSize = AStarterHUD::GetGridSize();
	const float MonospacedWidth = AStarterHUD::GetGridMonospacedWidth();
	const float LineHeightScale = AStarterHUD::GetGridLineHeightScale();

	const FVector2D Resolutions[] = {
		FVector2D(1280.0f, 720.0f),    // 720p
		FVector2D(1920.0f, 1080.0f),   // 1080p
		FVector2D(2560.0f, 1440.0f),   // 2K
		FVector2D(3840.0f, 2160.0f),   // 4K
	};

	for (const FVector2D& Viewport : Resolutions)
	{
		const float FontSize = AStarterHUD::GetGridFontSize(Viewport);
		const float GridWidth = GridSize.X * MonospacedWidth * FontSize;
		const float GridHeight = GridSize.Y * LineHeightScale * FontSize;

		TestTrue(TEXT("Grid font is positive"), FontSize > 0.0f);
		TestTrue(TEXT("All columns fit the screen width"), GridWidth <= Viewport.X);
		TestTrue(TEXT("All rows fit the screen height"), GridHeight <= Viewport.Y);
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterWallClusteringTest,
	"StarterRuntime.Game.WallClustering",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterWallClusteringTest::RunTest(const FString& Parameters)
{
	const FIntPoint GridSize = AStarterHUD::GetGridSize();
	const FIntPoint PlayerStart = AStarterHUD::GetPlayerStartPosition();

	const FIntPoint Directions[] = {
		FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1),
	};

	auto GroupedWallRatio = [&](const TArray<bool>& Walls) -> float
	{
		int32 WallCount = 0;
		int32 GroupedCount = 0;

		for (int32 Y = 0; Y < GridSize.Y; ++Y)
		{
			for (int32 X = 0; X < GridSize.X; ++X)
			{
				const int32 Index = Y * GridSize.X + X;
				if (!Walls[Index])
				{
					continue;
				}

				++WallCount;

				bool bHasWallNeighbor = false;
				for (const FIntPoint& Direction : Directions)
				{
					const FIntPoint Neighbor(X + Direction.X, Y + Direction.Y);
					if (Neighbor.X < 0 || Neighbor.X >= GridSize.X || Neighbor.Y < 0 || Neighbor.Y >= GridSize.Y)
					{
						continue;
					}

					if (Walls[Neighbor.Y * GridSize.X + Neighbor.X])
					{
						bHasWallNeighbor = true;
						break;
					}
				}

				if (bHasWallNeighbor)
				{
					++GroupedCount;
				}
			}
		}

		return WallCount == 0 ? 1.0f : static_cast<float>(GroupedCount) / static_cast<float>(WallCount);
	};

	float TotalRatio = 0.0f;
	const int32 Iterations = 50;
	for (int32 Iteration = 0; Iteration < Iterations; ++Iteration)
	{
		const TArray<bool> Walls = AStarterHUD::GenerateWallGrid(GridSize, PlayerStart);
		const float Ratio = GroupedWallRatio(Walls);
		TestTrue(TEXT("Most walls are grouped together"), Ratio >= 0.5f);
		TotalRatio += Ratio;
	}

	TestTrue(TEXT("Walls are substantially grouped on average"), (TotalRatio / Iterations) >= 0.7f);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterWallBlockingTest,
	"StarterRuntime.Game.WallBlocking",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterWallBlockingTest::RunTest(const FString& Parameters)
{
	const FIntPoint GridSize = AStarterHUD::GetGridSize();
	TArray<bool> Walls;
	Walls.Init(false, GridSize.X * GridSize.Y);

	const FIntPoint WallCell(3, 3);
	Walls[WallCell.Y * GridSize.X + WallCell.X] = true;

	TestTrue(TEXT("Wall tile blocks movement"), AStarterHUD::IsWallAt(WallCell, GridSize, Walls));
	TestTrue(TEXT("Floor tile is open"), !AStarterHUD::IsWallAt(FIntPoint(0, 0), GridSize, Walls));
	TestTrue(TEXT("Out of bounds left blocks"), AStarterHUD::IsWallAt(FIntPoint(-1, 0), GridSize, Walls));
	TestTrue(TEXT("Out of bounds right blocks"), AStarterHUD::IsWallAt(FIntPoint(GridSize.X, 0), GridSize, Walls));
	TestTrue(TEXT("Out of bounds top blocks"), AStarterHUD::IsWallAt(FIntPoint(0, -1), GridSize, Walls));
	TestTrue(TEXT("Out of bounds bottom blocks"), AStarterHUD::IsWallAt(FIntPoint(0, GridSize.Y), GridSize, Walls));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterWallGenerationTest,
	"StarterRuntime.Game.WallGeneration",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterWallGenerationTest::RunTest(const FString& Parameters)
{
	const FIntPoint GridSize = AStarterHUD::GetGridSize();
	const int32 TotalTiles = GridSize.X * GridSize.Y;
	const FIntPoint PlayerStart = AStarterHUD::GetPlayerStartPosition();
	const int32 PlayerIndex = PlayerStart.Y * GridSize.X + PlayerStart.X;

	const FIntPoint Directions[] = {
		FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1),
	};

	auto CountReachableFloor = [&](const TArray<bool>& Walls) -> int32
	{
		TArray<bool> Visited;
		Visited.Init(false, TotalTiles);

		TArray<FIntPoint> Stack;
		Stack.Add(PlayerStart);
		Visited[PlayerIndex] = true;

		int32 Reachable = 0;
		while (Stack.Num() > 0)
		{
			const FIntPoint Current = Stack.Pop();
			++Reachable;

			for (const FIntPoint& Direction : Directions)
			{
				const FIntPoint Next = Current + Direction;
				if (Next.X < 0 || Next.X >= GridSize.X || Next.Y < 0 || Next.Y >= GridSize.Y)
				{
					continue;
				}

				const int32 NextIndex = Next.Y * GridSize.X + Next.X;
				if (Visited[NextIndex] || Walls[NextIndex])
				{
					continue;
				}

				Visited[NextIndex] = true;
				Stack.Add(Next);
			}
		}

		return Reachable;
	};

	for (int32 Iteration = 0; Iteration < 50; ++Iteration)
	{
		const TArray<bool> Walls = AStarterHUD::GenerateWallGrid(GridSize, PlayerStart);

		TestTrue(TEXT("Wall grid covers every tile"), Walls.Num() == TotalTiles);

		const int32 WallCount = AStarterHUD::CountWalls(Walls);
		const float WallFraction = static_cast<float>(WallCount) / static_cast<float>(TotalTiles);
		TestTrue(TEXT("Wall count at least minimum fraction"), WallFraction >= AStarterHUD::GetMinWallFraction() - 0.0001f);
		TestTrue(TEXT("Wall count at most maximum fraction"), WallFraction <= AStarterHUD::GetMaxWallFraction() + 0.0001f);

		TestTrue(TEXT("Player start is not a wall"), !Walls[PlayerIndex]);

		const int32 FloorTiles = TotalTiles - WallCount;
		TestTrue(TEXT("Every non-wall tile is reachable"), CountReachableFloor(Walls) == FloorTiles);

		TestTrue(TEXT("Generator connectivity check agrees"), AStarterHUD::AreAllTilesReachable(Walls, GridSize, PlayerStart));
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterGoalPlacementTest,
	"StarterRuntime.Game.GoalPlacement",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterGoalPlacementTest::RunTest(const FString& Parameters)
{
	const FIntPoint GridSize = AStarterHUD::GetGridSize();
	const FIntPoint PlayerStart = AStarterHUD::GetPlayerStartPosition();

	for (int32 Iteration = 0; Iteration < 50; ++Iteration)
	{
		const TArray<bool> Walls = AStarterHUD::GenerateWallGrid(GridSize, PlayerStart);
		const FIntPoint Goal = AStarterHUD::GetRandomGoalPosition(PlayerStart, Walls);

		TestTrue(TEXT("Goal within grid"), Goal.X >= 0 && Goal.X < GridSize.X && Goal.Y >= 0 && Goal.Y < GridSize.Y);
		TestTrue(TEXT("Goal avoids player"), Goal != PlayerStart);
		TestTrue(TEXT("Goal is not a wall"), !Walls[Goal.Y * GridSize.X + Goal.X]);
	}

	return true;
}
