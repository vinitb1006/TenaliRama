#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Dialogue/TRDialogueTypes.h"
#include "TRDialogueWidget.generated.h"

class UBorder;
class UButton;
class UTextBlock;
class UVerticalBox;

/**
 * Bottom-sheet conversation UI: speaker, spoken line, and the wit choices.
 * Pure C++ UMG; buttons are rebuilt for every displayed node.
 */
UCLASS()
class TENALIRAMAWIT_API UTRDialogueWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void ShowNode(const FDialogueNode& Node, int32 WitPoints, const TSet<FName>& StoryFlags);
	void HideDialogue();

	/** Set by the player controller; routes clicks back into the conversation. */
	TFunction<void(int32)> OnChoicePicked;

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UBorder> SheetBorder;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> SpeakerLabel;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> LineLabel;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UVerticalBox> ChoicesBox;

private:
	bool BuildNativeWidgets();
	void RebuildChoiceButtons(const FDialogueNode& Node, int32 WitPoints, const TSet<FName>& StoryFlags);

	UPROPERTY(Transient)
	TArray<TObjectPtr<UButton>> ActiveChoiceButtons;
};
