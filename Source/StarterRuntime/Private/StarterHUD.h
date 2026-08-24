// Copyright (c) 2025 Daft Software.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Math/Vector2D.h"
#include "StarterHUD.generated.h"

class STextBlock;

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

	virtual void BeginPlay() override;

	float GetZoomScale() const;
	void SetZoomScale(float InZoomScale);

private:
	void RefreshHint();

	float ZoomScale = 1.0f;
	float BaseFontSize = 24.0f;
	TSharedPtr<STextBlock> HintTextBlock;
};
