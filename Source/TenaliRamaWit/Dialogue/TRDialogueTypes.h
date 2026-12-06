#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TRDialogueTypes.generated.h"

/**
 * One selectable answer in a conversation. Wit choices carry the game's core
 * mechanic: clever answers earn Wit Points, blunt answers cost them, and the
 * best options are only available once enough wit has been earned.
 */
USTRUCT(BlueprintType)
struct FDialogueChoice
{
	GENERATED_BODY()

	/** The answer as the player sees it. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	FText ChoiceText;

	/** Node to jump to when chosen. Empty means end the conversation. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	FName NextNodeID;

	/** Wit Points gained (positive) or lost (negative) for this choice. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	int32 WitPoints = 0;

	/** Choice is hidden until the player has at least this many Wit Points. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	int32 MinWitPoints = 0;

	/** Choice is hidden until this story flag exists. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	FName RequiresFlag;

	/** Story flag set when this choice is picked. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	FName SetsFlag;

	/** Ends the conversation after applying this choice. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	bool bEndsConversation = false;
};

/** One spoken line plus the answers available after it. */
USTRUCT(BlueprintType)
struct FDialogueNode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	FName NodeID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	FText SpeakerName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue", meta=(MultiLine=true))
	FText Line;

	/** Empty choices = line without answers (the player only continues). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	TArray<FDialogueChoice> Choices;
};

/**
 * A whole conversation, keyed by ConversationID. Loaded either from a
 * UTRDialogueAsset or directly from JSON at runtime
 * (Content/Data/dialogue_chapter1.json) so the writing stays engine-portable.
 */
USTRUCT(BlueprintType)
struct FDialogueConversation
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	FName ConversationID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	FName StartNodeID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	TMap<FName, FDialogueNode> Nodes;
};

/** Asset wrapper so conversations can also live in .uasset data assets. */
UCLASS(BlueprintType)
class TENALIRAMAWIT_API UTRDialogueAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	TArray<FDialogueConversation> Conversations;

	const FDialogueConversation* FindConversation(FName ConversationID) const;
};
