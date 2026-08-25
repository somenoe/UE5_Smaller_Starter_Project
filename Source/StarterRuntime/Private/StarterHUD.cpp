// Copyright (c) 2025 Daft Software.

#include "StarterHUD.h"

#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Framework/Text/TextLayout.h"
#include "GameFramework/GameUserSettings.h"
#include "Math/Color.h"
#include "Math/IntPoint.h"
#include "Math/UnrealMathUtility.h"
#include "Styling/CoreStyle.h"
#include "UnrealClient.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

FString AStarterHUD::GetHintText()
{
	return TEXT("hello!\n\nup / down - navigate\nenter - select\nesc - back / exit\nf11 - toggle fullscreen\n+ / - - zoom");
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
			const FIntPoint ViewportSize = GEngine->GameViewport->Viewport->GetSizeXY();
			ReferenceSize = FVector2D(ViewportSize.X, ViewportSize.Y);
		}
	}

	if (ReferenceSize.X <= 0.0f || ReferenceSize.Y <= 0.0f)
	{
		ReferenceSize = FVector2D(1920.0f, 1080.0f);
	}

	BaseFontSize = GetHintFontSize(ReferenceSize, 1.0f);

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

	SceneTextBlock = SNew(STextBlock)
		.Text(FText::GetEmpty())
		.ColorAndOpacity(FLinearColor::White)
		.Justification(ETextJustify::Center);
	ContentBox->AddSlot()
		.HAlign(HAlign_Center)
		.Padding(0.0f, 16.0f)
		[ SceneTextBlock.ToSharedRef() ];

	TSharedRef<SOverlay> Overlay = SNew(SOverlay);
	Overlay->AddSlot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			ContentBox
		];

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

void AStarterHUD::NavigateMenu(int32 Direction)
{
	const int32 NumItems = GetMenuItems().Num();
	if (NumItems <= 0)
	{
		return;
	}

	MenuSelectedIndex = (MenuSelectedIndex + Direction + NumItems) % NumItems;
	RebuildScreen();
}

void AStarterHUD::SelectMenu()
{
	CurrentScreen = GetScreenForMenuItem(MenuSelectedIndex);
	RebuildScreen();
}

void AStarterHUD::ShowMenu()
{
	CurrentScreen = EStarterScreen::Menu;
	RebuildScreen();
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

	if (SceneTextBlock.IsValid())
	{
		SceneTextBlock->SetFont(Font);
	}
}

void AStarterHUD::RebuildScreen()
{
	const TArray<FString>& MenuItems = GetMenuItems();
	const bool bInMenu = (CurrentScreen == EStarterScreen::Menu);

	if (TitleTextBlock.IsValid())
	{
		TitleTextBlock->SetVisibility(bInMenu ? EVisibility::Visible : EVisibility::Collapsed);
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
			Block->SetText(FText::FromString(Prefix + MenuItems[Index]));
			Block->SetColorAndOpacity(bSelected ? FLinearColor::Yellow : FLinearColor::White);
		}
	}

	if (SceneTextBlock.IsValid())
	{
		SceneTextBlock->SetVisibility(bInMenu ? EVisibility::Collapsed : EVisibility::Visible);
		if (!bInMenu)
		{
			SceneTextBlock->SetText(FText::FromString(GetScreenText(CurrentScreen)));
		}
	}
}
