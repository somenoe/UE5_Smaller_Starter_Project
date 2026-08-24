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
	TestEqual(TEXT("Hint text matches"), Hint, FString(TEXT("hello!\n\nesc - exit\nf11 - toggle fullscreen\n+ / - - zoom")));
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
