#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Quests/TRQuestTypes.h"
#include "Save/TRWitSaveGame.h"
#include "TRQuestSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnQuestObjectiveUpdated, FName, QuestID, FName, ObjectiveID, FText, ObjectiveText);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCurrentObjectiveChanged, FName, QuestID, FText, ObjectiveText);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestCompleted, FName, QuestID);

/**
 * Runtime quest tracker. Loads quest definitions from
 * Content/Data/quests_chapter1.json at startup and drives the objective
 * HUD from story flags, trigger volumes and conversations.
 */
UCLASS()
class TENALIRAMAWIT_API UWitQuestSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UPROPERTY(BlueprintAssignable, Category="Quest")
	FOnQuestObjectiveUpdated OnObjectiveUpdated;

	/** Fired whenever the tracked objective changes; drives the HUD. */
	UPROPERTY(BlueprintAssignable, Category="Quest")
	FOnCurrentObjectiveChanged OnCurrentObjectiveChanged;

	UPROPERTY(BlueprintAssignable, Category="Quest")
	FOnQuestCompleted OnQuestCompleted;

	UFUNCTION(BlueprintCallable, Category="Quest")
	void LoadQuestsFromJson(const FString& AbsoluteJsonPath);

	/** Begin (or resume) a quest by ID. */
	UFUNCTION(BlueprintCallable, Category="Quest")
	bool StartQuest(FName QuestID);

	UFUNCTION(BlueprintPure, Category="Quest")
	FText GetCurrentObjectiveText() const;

	UFUNCTION(BlueprintPure, Category="Quest")
	FName GetCurrentQuestID() const { return CurrentQuestID; }

	UFUNCTION(BlueprintPure, Category="Quest")
	bool IsQuestCompleted(FName QuestID) const;

	// --- Event feed from the rest of the game ---
	UFUNCTION()
	void NotifyStoryFlagSet(FName StoryFlag);
	void NotifyTriggerEntered(FName TriggerTag);
	void NotifyTalkedTo(FName ConversationID);

private:
	struct FQuestRuntime
	{
		FQuestDefinition Definition;
		int32 ObjectiveIndex = INDEX_NONE;
		bool bCompleted = false;
	};

	void CompleteObjective(FQuestRuntime& Quest, int32 Index);
	void AdvanceQuest(FName QuestID);
	void CompleteQuest(FName QuestID);
	void SyncQuestStateToSave(FName QuestID) const;
	bool IsSatisfied(const FQuestObjective& Objective) const;

	FName CurrentQuestID;
	TMap<FName, FQuestRuntime> Quests;
};
