// Copyright (c) 2025 Daft Software.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Math/Vector2D.h"
#include "StarterHUD.generated.h"

UCLASS()
class STARTERRUNTIME_API AStarterHUD : public AHUD
{
	GENERATED_BODY()

public:
	static FString GetHintText();

	static float GetHintFontSize(const FVector2D& ViewportSize);

	virtual void BeginPlay() override;
};
