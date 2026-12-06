#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TRQuestTypes.generated.h"

UENUM(BlueprintType)
enum class EQuestObjectiveType : uint8
{
	/** Completed by an ATRQuestTrigger volume broadcasting its tag. */
	Trigger,
	/** Completed when a story flag is set (usually through dialogue). */
	StoryFlag,
	/** Completed by talking to an NPC with the given ConversationID. */
	Talk
};

USTRUCT(BlueprintType)
struct FQuestObjective
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	FName ObjectiveID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	EQuestObjectiveType Type = EQuestObjectiveType::StoryFlag;

	/** Trigger tag, story flag, or ConversationID depending on Type. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	FName Target;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	FText ObjectiveText;

	/** Optional objectives never block the quest from advancing. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	bool bOptional = false;
};

USTRUCT(BlueprintType)
struct FQuestDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	FName QuestID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	FText Title;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	FText Summary;

	/** Executed in order; the first incomplete objective is the current one. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	TArray<FQuestObjective> Objectives;

	/** Story flag set automatically when the quest completes. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	FName CompletionFlag;
};

/** Asset wrapper for quests authored as .uasset data. */
UCLASS(BlueprintType)
class TENALIRAMAWIT_API UTRQuestAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	TArray<FQuestDefinition> Quests;
};
