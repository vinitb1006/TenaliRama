#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Dialogue/TRDialogueTypes.h"
#include "TRDialogueComponent.generated.h"

class UWitSaveSubsystem;

/**
 * Runs conversations on an NPC. Streams nodes, applies choice effects
 * (wit points, story flags) and reports to the player's UI controller.
 * Conversations load from UTRDialogueAsset OR from JSON via DialogueJsonPath.
 */
UCLASS(ClassGroup=(TenaliRama), meta=(BlueprintSpawnableComponent))
class TENALIRAMAWIT_API UTRDialogueComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTRDialogueComponent();

	/** Conversation to play when interacted with. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	FName ConversationID;

	/** Optional: load conversation from Content/Data JSON instead of an asset. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue",
		meta=(RelativeToGameContentDir))
	FString DialogueJsonPath = TEXT("Data/dialogue_chapter1.json");

	/** Optional asset form; JSON takes priority when DialogueJsonPath is set. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue")
	TObjectPtr<UTRDialogueAsset> DialogueAsset;

	/** Begin the conversation. Returns false if no conversation data. */
	bool BeginConversation(AActor* Interactor);

	/** Player picked choice at Index of the current node. */
	void ChooseOption(int32 Index);

	bool IsConversationActive() const { return bConversationActive; }

	const FDialogueNode* GetCurrentNode() const;

private:
	void ApplyChoice(const FDialogueChoice& Choice);
	void EndConversation();
	void ShowNodeToPlayer(const FName NodeID);
	UWitSaveSubsystem* GetSaveSubsystem() const;
	AActor* GetOwningInteractor() const { return Interactor.Get(); }

	UPROPERTY(Transient)
	FDialogueConversation ActiveConversation;

	UPROPERTY(Transient)
	FName CurrentNodeID;

	UPROPERTY(Transient)
	TWeakObjectPtr<AActor> Interactor;

	bool bConversationActive = false;
};
