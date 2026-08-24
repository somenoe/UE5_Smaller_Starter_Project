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
	TestEqual(TEXT("Hint text matches"), AStarterHUD::GetHintText(), FString(TEXT("hello! press `esc` to exit")));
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

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStarterDisplaySettingsTest,
	"StarterRuntime.Display.NativeResolutionDefaults",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FStarterDisplaySettingsTest::RunTest(const FString& Parameters)
{
	const UGameUserSettings* Defaults = GetDefault<UGameUserSettings>();
	TestTrue(TEXT("Windowed fullscreen by default"), Defaults->GetFullscreenMode() == EWindowMode::WindowedFullscreen);

	return true;
}
