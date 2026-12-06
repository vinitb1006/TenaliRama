#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "TRWitSaveGame.generated.h"

USTRUCT()
struct FQuestSaveState
{
	GENERATED_BODY()

	UPROPERTY()
	int32 ObjectiveIndex = 0;

	UPROPERTY()
	bool bCompleted = false;
};

/**
 * Serialisable snapshot of the whole story state.
 */
UCLASS()
class TENALIRAMAWIT_API UWitSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY()
	int32 WitPoints = 0;

	UPROPERTY()
	TArray<FName> StoryFlags;

	UPROPERTY()
	TMap<FName, FQuestSaveState> QuestStates;

	UPROPERTY()
	FVector PlayerLocation = FVector::ZeroVector;

	UPROPERTY()
	FRotator PlayerRotation = FRotator::ZeroRotator;

	UPROPERTY()
	FString ChapterID = TEXT("Chapter1");

	UPROPERTY()
	FDateTime SavedAtUtc = FDateTime::UtcNow();
};
