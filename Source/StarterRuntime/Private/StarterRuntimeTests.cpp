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
	TestEqual(TEXT("Hint text matches"), Hint, FString(TEXT("hello!\n\nwasd - move\nup / down - navigate\nenter - select\nesc - back / exit\nf11 - toggle fullscreen\n+ / - - zoom")));
	TestTrue(TEXT("Hint mentions movement keys"), Hint.Contains(TEXT("wasd")));
	TestTrue(TEXT("Hint mentions navigation keys"), Hint.Contains(TEXT("navigate")));
	TestTrue(TEXT("Hint mentions select key"), Hint.Contains(TEXT("enter")));
	TestTrue(TEXT("Hint mentions exit key"), Hint.Contains(TEXT("esc")));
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

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterQuitKeyTest,
	"StarterRuntime.Input.QuitKey",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterQuitKeyTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Quit key is Escape"), AStarterPlayerController::GetQuitKey() == EKeys::Escape);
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

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterEscapeQuitTest,
	"StarterRuntime.Input.EscapeRequestsQuit",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterEscapeQuitTest::RunTest(const FString& Parameters)
{
	AStarterTestPlayerController* PlayerController = NewObject<AStarterTestPlayerController>();
	PlayerController->OnEscapePressed(EKeys::Escape);
	TestTrue(TEXT("Escape requests quit"), PlayerController->bQuitRequested);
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

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMoveKeysTest,
	"StarterRuntime.Game.MoveKeys",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMoveKeysTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Move up key is W"), AStarterPlayerController::GetMoveUpKey() == EKeys::W);
	TestTrue(TEXT("Move down key is S"), AStarterPlayerController::GetMoveDownKey() == EKeys::S);
	TestTrue(TEXT("Move left key is A"), AStarterPlayerController::GetMoveLeftKey() == EKeys::A);
	TestTrue(TEXT("Move right key is D"), AStarterPlayerController::GetMoveRightKey() == EKeys::D);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterMoveWiringTest,
	"StarterRuntime.Game.MoveWiring",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterMoveWiringTest::RunTest(const FString& Parameters)
{
	AStarterTestPlayerController* PlayerController = NewObject<AStarterTestPlayerController>();

	PlayerController->OnMoveUpPressed(EKeys::W);
	TestTrue(TEXT("W moves up"), PlayerController->MoveDeltaReceived == FIntPoint(0, -1));

	PlayerController->OnMoveDownPressed(EKeys::S);
	TestTrue(TEXT("S moves down"), PlayerController->MoveDeltaReceived == FIntPoint(0, 1));

	PlayerController->OnMoveLeftPressed(EKeys::A);
	TestTrue(TEXT("A moves left"), PlayerController->MoveDeltaReceived == FIntPoint(-1, 0));

	PlayerController->OnMoveRightPressed(EKeys::D);
	TestTrue(TEXT("D moves right"), PlayerController->MoveDeltaReceived == FIntPoint(1, 0));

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

	const FIntPoint Excluded(3, 3);
	for (int32 Index = 0; Index < 10; ++Index)
	{
		const FIntPoint Goal = AStarterHUD::GetRandomGoalPosition(Excluded);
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
	const FString Scene = AStarterHUD::RenderGameScene(Player, Goal);
	const int32 Stride = GridSize.X + 1;

	TestTrue(TEXT("Player rendered as o"), Scene[Player.Y * Stride + Player.X] == TEXT('o'));
	TestTrue(TEXT("Goal rendered as x"), Scene[Goal.Y * Stride + Goal.X] == TEXT('x'));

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

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterGridFontSizeTest,
	"StarterRuntime.Game.GridFontSize",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterGridFontSizeTest::RunTest(const FString& Parameters)
{
	const FIntPoint GridSize = AStarterHUD::GetGridSize();
	const float MonospacedWidth = AStarterHUD::GetGridMonospacedWidth();
	const float LineHeightScale = AStarterHUD::GetGridLineHeightScale();

	const FVector2D SmallViewport(1280.0f, 720.0f);
	const float SmallFontSize = AStarterHUD::GetGridFontSize(SmallViewport);
	TestTrue(TEXT("Small viewport grid font is positive"), SmallFontSize > 0.0f);
	TestTrue(TEXT("Small viewport fits width"), GridSize.X * MonospacedWidth * SmallFontSize <= SmallViewport.X);
	TestTrue(TEXT("Small viewport fits height"), GridSize.Y * LineHeightScale * SmallFontSize <= SmallViewport.Y);

	const FVector2D LargeViewport(3840.0f, 2160.0f);
	const float LargeFontSize = AStarterHUD::GetGridFontSize(LargeViewport);
	TestTrue(TEXT("Larger viewport allows larger font"), LargeFontSize > SmallFontSize);

	return true;
}
