#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TRWitSaveGame.h"
#include "TRWitSaveSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWitPointsChanged, int32, NewWitPoints);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStoryFlagSet, FName, StoryFlag);

/**
 * Persistent story state: Wit Points, story flags, quest progress and the
 * player's position, saved/loaded through UWitSaveGame. Lives on the
 * GameInstance so it survives level transitions.
 */
UCLASS()
class TENALIRAMAWIT_API UWitSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UPROPERTY(BlueprintAssignable, Category="Wit")
	FOnWitPointsChanged OnWitPointsChanged;

	UPROPERTY(BlueprintAssignable, Category="Wit")
	FOnStoryFlagSet OnStoryFlagSet;

	UFUNCTION(BlueprintCallable, Category="Wit")
	void AddWitPoints(int32 Delta);

	UFUNCTION(BlueprintPure, Category="Wit")
	int32 GetWitPoints() const { return WitPoints; }

	UFUNCTION(BlueprintCallable, Category="Story")
	void SetStoryFlag(FName StoryFlag);

	UFUNCTION(BlueprintPure, Category="Story")
	bool HasStoryFlag(FName StoryFlag) const;

	UFUNCTION(BlueprintCallable, Category="Story")
	const TSet<FName>& GetAllStoryFlags() const { return StoryFlags; }

	/** Quest subsystem pushes its runtime state here before saving. */
	void StoreQuestState(FName QuestID, const FQuestSaveState& State);
	const TMap<FName, FQuestSaveState>& GetQuestStates() const { return QuestStates; }

	/** Replace quest progress wholesale (used when loading a save). */
	void RestoreQuestStates(const TMap<FName, FQuestSaveState>& States);

	UFUNCTION(BlueprintCallable, Category="Save")
	bool SaveToSlot(int32 SlotIndex = 0);

	UFUNCTION(BlueprintCallable, Category="Save")
	bool LoadFromSlot(int32 SlotIndex = 0);

	/** Record where the player stands so a load can restore it. */
	void CapturePlayerTransform(const FVector& Location, const FRotator& Rotation);
	bool GetSavedPlayerTransform(FVector& OutLocation, FRotator& OutRotation) const;

private:
	int32 WitPoints = 0;
	TSet<FName> StoryFlags;
	TMap<FName, FQuestSaveState> QuestStates;
	FVector SavedPlayerLocation = FVector::ZeroVector;
	FRotator SavedPlayerRotation = FRotator::ZeroRotator;
	bool bHasSavedTransform = false;
	FString MakeSlotName(int32 SlotIndex) const;
};
