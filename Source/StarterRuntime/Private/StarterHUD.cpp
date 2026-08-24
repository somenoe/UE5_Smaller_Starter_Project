// Copyright (c) 2025 Daft Software.

#include "StarterHUD.h"

#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Math/Color.h"
#include "Math/IntPoint.h"
#include "Math/UnrealMathUtility.h"
#include "Styling/CoreStyle.h"
#include "UnrealClient.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

FString AStarterHUD::GetHintText()
{
	return TEXT("hello! press `esc` to exit");
}

float AStarterHUD::GetHintFontSize(const FVector2D& ViewportSize)
{
	return FMath::Max(24.0f, ViewportSize.Y * 0.045f);
}

void AStarterHUD::BeginPlay()
{
	Super::BeginPlay();

	if (GEngine == nullptr || GEngine->GameViewport == nullptr || GEngine->GameViewport->Viewport == nullptr)
	{
		return;
	}

	const FIntPoint ViewportSize = GEngine->GameViewport->Viewport->GetSizeXY();
	const float FontSize = GetHintFontSize(FVector2D(ViewportSize.X, ViewportSize.Y));

	TSharedRef<SOverlay> Overlay = SNew(SOverlay);
	Overlay->AddSlot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			SNew(STextBlock)
			.Text(FText::FromString(GetHintText()))
			.Font(FCoreStyle::GetDefaultFontStyle("Regular", FMath::RoundToInt(FontSize)))
			.ColorAndOpacity(FLinearColor::White)
		];

	GEngine->GameViewport->AddViewportWidgetContent(Overlay);
}
