#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TRHUDWidget.generated.h"

class UCanvasPanel;
class UTextBlock;

/**
 * Main gameplay HUD: tracked quest objective, Wit Points counter,
 * interaction prompt and cinematic subtitles. Built in C++ so the project
 * runs without any authored WBP assets.
 */
UCLASS()
class TENALIRAMAWIT_API UTRHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetObjectiveText(const FText& Text);
	void SetWitPoints(int32 Points);
	void SetPromptText(const FText& Text);
	void SetSubtitleText(const FText& Text);

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> ObjectiveLabel;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> WitLabel;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> PromptLabel;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> SubtitleLabel;

private:
	bool BuildNativeWidgets();
};
