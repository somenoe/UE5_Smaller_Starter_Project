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
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

FString AStarterHUD::GetHintText()
{
	return TEXT("hello!\n\nesc - exit\nf11 - toggle fullscreen\n+ / - - zoom");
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

float AStarterHUD::GetHintFontSize(const FVector2D& ViewportSize, float ZoomScale)
{
	return FMath::Max(24.0f, ViewportSize.Y * 0.045f) * ZoomScale;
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
	const float FontSize = BaseFontSize * ZoomScale;

	TSharedRef<STextBlock> TextBlock = SNew(STextBlock)
		.Text(FText::FromString(GetHintText()))
		.Font(FCoreStyle::GetDefaultFontStyle("Regular", FMath::RoundToInt(FontSize)))
		.ColorAndOpacity(FLinearColor::White)
		.Justification(ETextJustify::Center);
	HintTextBlock = TextBlock;

	TSharedRef<SOverlay> Overlay = SNew(SOverlay);
	Overlay->AddSlot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			TextBlock
		];

	GEngine->GameViewport->AddViewportWidgetContent(Overlay);
}

float AStarterHUD::GetZoomScale() const
{
	return ZoomScale;
}

void AStarterHUD::SetZoomScale(float InZoomScale)
{
	ZoomScale = ClampZoomScale(InZoomScale);
	RefreshHint();
}

void AStarterHUD::RefreshHint()
{
	if (!HintTextBlock.IsValid())
	{
		return;
	}

	const float FontSize = BaseFontSize * ZoomScale;
	HintTextBlock->SetFont(FCoreStyle::GetDefaultFontStyle("Regular", FMath::RoundToInt(FontSize)));
}
