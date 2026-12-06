#include "Save/TRWitSaveSubsystem.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "TenaliRamaWit.h"

void UWitSaveSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(LogTenaliRama, Log, TEXT("WitSaveSubsystem initialized."));
}

void UWitSaveSubsystem::AddWitPoints(int32 Delta)
{
	if (Delta == 0)
	{
		return;
	}
	WitPoints = FMath::Max(0, WitPoints + Delta);
	UE_LOG(LogTenaliRama, Log, TEXT("Wit Points %s by %d -> %d"), Delta > 0 ? TEXT("gained") : TEXT("lost"), FMath::Abs(Delta), WitPoints);
	OnWitPointsChanged.Broadcast(WitPoints);
}

void UWitSaveSubsystem::SetStoryFlag(FName StoryFlag)
{
	if (StoryFlag.IsNone() || StoryFlags.Contains(StoryFlag))
	{
		return;
	}
	StoryFlags.Add(StoryFlag);
	UE_LOG(LogTenaliRama, Log, TEXT("Story flag set: %s"), *StoryFlag.ToString());
	OnStoryFlagSet.Broadcast(StoryFlag);
}

void UWitSaveSubsystem::StoreQuestState(FName QuestID, const FQuestSaveState& State)
{
	QuestStates.Add(QuestID, State);
}

void UWitSaveSubsystem::RestoreQuestStates(const TMap<FName, FQuestSaveState>& States)
{
	QuestStates = States;
}

void UWitSaveSubsystem::CapturePlayerTransform(const FVector& Location, const FRotator& Rotation)
{
	SavedPlayerLocation = Location;
	SavedPlayerRotation = Rotation;
	bHasSavedTransform = true;
}

bool UWitSaveSubsystem::GetSavedPlayerTransform(FVector& OutLocation, FRotator& OutRotation) const
{
	if (!bHasSavedTransform)
	{
		return false;
	}
	OutLocation = SavedPlayerLocation;
	OutRotation = SavedPlayerRotation;
	return true;
}

bool UWitSaveSubsystem::SaveToSlot(int32 SlotIndex)
{
	APawn* PlayerPawn = GetGameInstance()->GetWorld() ? UGameplayStatics::GetPlayerPawn(GetWorld(), 0) : nullptr;
	if (PlayerPawn)
	{
		CapturePlayerTransform(PlayerPawn->GetActorLocation(), PlayerPawn->GetActorRotation());
	}

	UWitSaveGame* SaveObject = Cast<UWitSaveGame>(UGameplayStatics::CreateSaveGameObject(UWitSaveGame::StaticClass()));
	SaveObject->WitPoints = WitPoints;
	SaveObject->StoryFlags = StoryFlags.Array();
	SaveObject->QuestStates = QuestStates;
	SaveObject->PlayerLocation = SavedPlayerLocation;
	SaveObject->PlayerRotation = SavedPlayerRotation;
	SaveObject->ChapterID = TEXT("Chapter1");
	SaveObject->SavedAtUtc = FDateTime::UtcNow();

	const bool bResult = UGameplayStatics::SaveGameToSlot(SaveObject, MakeSlotName(SlotIndex), 0);
	UE_LOG(LogTenaliRama, Log, TEXT("Save slot %d: %s"), SlotIndex, bResult ? TEXT("OK") : TEXT("FAILED"));
	return bResult;
}

bool UWitSaveSubsystem::LoadFromSlot(int32 SlotIndex)
{
	UWitSaveGame* Loaded = Cast<UWitSaveGame>(UGameplayStatics::LoadGameFromSlot(MakeSlotName(SlotIndex), 0));
	if (!Loaded)
	{
		return false;
	}

	WitPoints = Loaded->WitPoints;
	StoryFlags = TSet<FName>(Loaded->StoryFlags);
	RestoreQuestStates(Loaded->QuestStates);
	SavedPlayerLocation = Loaded->PlayerLocation;
	SavedPlayerRotation = Loaded->PlayerRotation;
	bHasSavedTransform = true;

	OnWitPointsChanged.Broadcast(WitPoints);
	// Re-announce every restored flag so quest logic re-evaluates.
	for (const FName Flag : StoryFlags)
	{
		OnStoryFlagSet.Broadcast(Flag);
	}

	UE_LOG(LogTenaliRama, Log, TEXT("Load slot %d: OK (%d flags, %d wit)"), SlotIndex, StoryFlags.Num(), WitPoints);
	return true;
}

FString UWitSaveSubsystem::MakeSlotName(int32 SlotIndex) const
{
	return FString::Printf(TEXT("TenaliRamaWit_Slot%d"), SlotIndex);
}
