// Copyright (c) 2025 Daft Software.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Math/Vector2D.h"
#include "StarterHUD.generated.h"

class STextBlock;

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

	virtual void BeginPlay() override;

	float GetZoomScale() const;
	void SetZoomScale(float InZoomScale);

	EStarterScreen GetCurrentScreen() const;
	int32 GetMenuSelectedIndex() const;
	void NavigateMenu(int32 Direction);
	void SelectMenu();
	void ShowMenu();

private:
	void RefreshFontSize();
	void RebuildScreen();

	float ZoomScale = 1.0f;
	float BaseFontSize = 24.0f;
	EStarterScreen CurrentScreen = EStarterScreen::Menu;
	int32 MenuSelectedIndex = 0;

	TSharedPtr<STextBlock> TitleTextBlock;
	TSharedPtr<STextBlock> SceneTextBlock;
	TArray<TSharedPtr<STextBlock>> MenuItemBlocks;
};
