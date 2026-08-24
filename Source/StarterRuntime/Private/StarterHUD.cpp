// Copyright (c) 2025 Daft Software.

#include "StarterHUD.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"

FString AStarterHUD::GetHintText()
{
	return TEXT("hello! press `esc` to exit");
}

void AStarterHUD::DrawHUD()
{
	Super::DrawHUD();

	if (Canvas == nullptr)
	{
		return;
	}

	DrawText(GetHintText(), FLinearColor::White, Canvas->SizeX * 0.5f, Canvas->SizeY * 0.5f, GEngine->GetMediumFont(), 1.5f, false);
}
