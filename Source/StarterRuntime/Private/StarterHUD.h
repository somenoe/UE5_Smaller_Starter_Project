// Copyright (c) 2025 Daft Software.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "StarterHUD.generated.h"

UCLASS()
class STARTERRUNTIME_API AStarterHUD : public AHUD
{
	GENERATED_BODY()

public:
	static FString GetHintText();

	virtual void DrawHUD() override;
};
