#include "Quests/TRQuestSubsystem.h"
#include "Save/TRWitSaveSubsystem.h"
#include "Engine/GameInstance.h"
#include "Json.h"
#include "JsonUtilities.h"
#include "Misc/FileHelper.h"
#include "TenaliRamaWit.h"

void UWitQuestSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// React to story flags raised anywhere in the game.
	if (UWitSaveSubsystem* Save = GetGameInstance()->GetSubsystem<UWitSaveSubsystem>())
	{
		Save->OnStoryFlagSet.AddDynamic(this, &UWitQuestSubsystem::NotifyStoryFlagSet);
	}

	// Auto-load Chapter 1 quest data on boot.
	const FString QuestJsonPath = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Data/quests_chapter1.json"));
	LoadQuestsFromJson(QuestJsonPath);
}

void UWitQuestSubsystem::LoadQuestsFromJson(const FString& AbsoluteJsonPath)
{
	FString JsonText;
	if (!FFileHelper::LoadFileToString(JsonText, *AbsoluteJsonPath))
	{
		UE_LOG(LogTenaliRama, Warning, TEXT("Quest JSON not found: %s"), *AbsoluteJsonPath);
		return;
	}

	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonText);
	TSharedPtr<FJsonObject> Root;
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
	{
		UE_LOG(LogTenaliRama, Error, TEXT("Quest JSON invalid: %s"), *AbsoluteJsonPath);
		return;
	}

	TArray<TSharedPtr<FJsonValue>> QuestArray = Root->GetArrayField(TEXT("quests"));
	for (const TSharedPtr<FJsonValue>& QuestValue : QuestArray)
	{
		const TSharedPtr<FJsonObject> QuestObj = QuestValue->AsObject();
		if (!QuestObj.IsValid())
		{
			continue;
		}

		FQuestDefinition Definition;
		Definition.QuestID = *QuestObj->GetStringField(TEXT("id"));
		Definition.Title = FText::FromString(QuestObj->GetStringField(TEXT("title")));
		Definition.Summary = FText::FromString(QuestObj->GetStringField(TEXT("summary")));
		Definition.CompletionFlag = *QuestObj->GetStringField(TEXT("completionFlag"));

		for (const TSharedPtr<FJsonValue>& ObjValue : QuestObj->GetArrayField(TEXT("objectives")))
		{
			const TSharedPtr<FJsonObject> ObjObj = ObjValue->AsObject();
			if (!ObjObj.IsValid())
			{
				continue;
			}

			FQuestObjective Objective;
			Objective.ObjectiveID = *ObjObj->GetStringField(TEXT("id"));
			Objective.Target = *ObjObj->GetStringField(TEXT("target"));
			Objective.ObjectiveText = FText::FromString(ObjObj->GetStringField(TEXT("text")));
			Objective.bOptional = ObjObj->GetBoolField(TEXT("optional"));

			const FString TypeString = ObjObj->GetStringField(TEXT("type")).ToLower();
			if (TypeString == TEXT("trigger"))
			{
				Objective.Type = EQuestObjectiveType::Trigger;
			}
			else if (TypeString == TEXT("talk"))
			{
				Objective.Type = EQuestObjectiveType::Talk;
			}
			else
			{
				Objective.Type = EQuestObjectiveType::StoryFlag;
			}

			Definition.Objectives.Add(Objective);
		}

		FQuestRuntime Runtime;
		Runtime.Definition = Definition;
		Runtime.ObjectiveIndex = INDEX_NONE;
		Runtime.bCompleted = false;
		Quests.Add(Definition.QuestID, MoveTemp(Runtime));
	}

	UE_LOG(LogTenaliRama, Log, TEXT("Loaded %d quests from %s"), Quests.Num(), *AbsoluteJsonPath);
}

bool UWitQuestSubsystem::StartQuest(FName QuestID)
{
	FQuestRuntime* Quest = Quests.Find(QuestID);
	if (!Quest || Quest->ObjectiveIndex != INDEX_NONE)
	{
		return false;
	}

	// Resume from a loaded save if progress exists.
	if (const UWitSaveSubsystem* Save = GetGameInstance()->GetSubsystem<UWitSaveSubsystem>())
	{
		if (const FQuestSaveState* Saved = Save->GetQuestStates().Find(QuestID))
		{
			Quest->ObjectiveIndex = Saved->bCompleted ? Quest->Definition.Objectives.Num() : Saved->ObjectiveIndex;
			Quest->bCompleted = Saved->bCompleted;
			if (Quest->bCompleted)
			{
				CurrentQuestID = QuestID;
				return true;
			}
		}
	}

	CurrentQuestID = QuestID;
	AdvanceQuest(QuestID);
	return true;
}

FText UWitQuestSubsystem::GetCurrentObjectiveText() const
{
	const FQuestRuntime* Quest = Quests.Find(CurrentQuestID);
	if (!Quest || Quest->bCompleted)
	{
		return FText::GetEmpty();
	}
	if (!Quest->Definition.Objectives.IsValidIndex(Quest->ObjectiveIndex))
	{
		return FText::GetEmpty();
	}
	return Quest->Definition.Objectives[Quest->ObjectiveIndex].ObjectiveText;
}

bool UWitQuestSubsystem::IsQuestCompleted(FName QuestID) const
{
	const FQuestRuntime* Quest = Quests.Find(QuestID);
	return Quest && Quest->bCompleted;
}

void UWitQuestSubsystem::NotifyStoryFlagSet(FName StoryFlag)
{
	if (FQuestRuntime* Quest = Quests.Find(CurrentQuestID))
	{
		for (int32 Index = 0; Index < Quest->Definition.Objectives.Num(); ++Index)
		{
			if (IsSatisfied(Quest->Definition.Objectives[Index]))
			{
				CompleteObjective(*Quest, Index);
			}
		}
		AdvanceQuest(CurrentQuestID);
	}
}

void UWitQuestSubsystem::NotifyTriggerEntered(FName TriggerTag)
{
	NotifyStoryFlagSet(TriggerTag);
}

void UWitQuestSubsystem::NotifyTalkedTo(FName ConversationID)
{
	NotifyStoryFlagSet(ConversationID);
}

bool UWitQuestSubsystem::IsSatisfied(const FQuestObjective& Objective) const
{
	const UWitSaveSubsystem* Save = GetGameInstance()->GetSubsystem<UWitSaveSubsystem>();
	if (!Save)
	{
		return false;
	}

	switch (Objective.Type)
	{
	case EQuestObjectiveType::Trigger:
	case EQuestObjectiveType::StoryFlag:
		return Save->HasStoryFlag(Objective.Target);
	case EQuestObjectiveType::Talk:
		return Save->HasStoryFlag(*FString::Printf(TEXT("Talked_%s"), *Objective.Target.ToString()));
	default:
		return false;
	}
}

void UWitQuestSubsystem::CompleteObjective(FQuestRuntime& Quest, int32 Index)
{
	// Mark the objective done by setting a per-objective internal flag.
	const FName DoneKey = *FString::Printf(TEXT("ObjDone_%s_%s"),
		*Quest.Definition.QuestID.ToString(),
		*Quest.Definition.Objectives[Index].ObjectiveID.ToString());

	if (UWitSaveSubsystem* Save = GetGameInstance()->GetSubsystem<UWitSaveSubsystem>())
	{
		Save->SetStoryFlag(DoneKey);
	}

	OnObjectiveUpdated.Broadcast(Quest.Definition.QuestID,
		Quest.Definition.Objectives[Index].ObjectiveID,
		Quest.Definition.Objectives[Index].ObjectiveText);
}

void UWitQuestSubsystem::AdvanceQuest(FName QuestID)
{
	FQuestRuntime* Quest = Quests.Find(QuestID);
	if (!Quest || Quest->bCompleted)
	{
		return;
	}

	const FName DonePrefix = *FString::Printf(TEXT("ObjDone_%s_"), *QuestID.ToString());
	while (Quest->Definition.Objectives.IsValidIndex(Quest->ObjectiveIndex + 1))
	{
		const FName ObjectiveID = Quest->Definition.Objectives[Quest->ObjectiveIndex + 1].ObjectiveID;
		if (const UWitSaveSubsystem* Save = GetGameInstance()->GetSubsystem<UWitSaveSubsystem>())
		{
			if (Save->HasStoryFlag(*FString::Printf(TEXT("%s%s"), *DonePrefix.ToString(), *ObjectiveID.ToString())))
			{
				++Quest->ObjectiveIndex;
				continue;
			}
		}
		break;
	}

	// If the current objective is already satisfied, complete it and advance again.
	if (Quest->Definition.Objectives.IsValidIndex(Quest->ObjectiveIndex + 1))
	{
		const FQuestObjective& Current = Quest->Definition.Objectives[Quest->ObjectiveIndex + 1];
		if (IsSatisfied(Current))
		{
			CompleteObjective(*Quest, Quest->ObjectiveIndex + 1);
			AdvanceQuest(QuestID);
			return;
		}
	}

	SyncQuestStateToSave(QuestID);

	if (!Quest->Definition.Objectives.IsValidIndex(Quest->ObjectiveIndex + 1))
	{
		CompleteQuest(QuestID);
	}

	OnCurrentObjectiveChanged.Broadcast(QuestID, GetCurrentObjectiveText());
}

void UWitQuestSubsystem::CompleteQuest(FName QuestID)
{
	FQuestRuntime* Quest = Quests.Find(QuestID);
	if (!Quest || Quest->bCompleted)
	{
		return;
	}

	Quest->bCompleted = true;
	Quest->ObjectiveIndex = Quest->Definition.Objectives.Num();
	SyncQuestStateToSave(QuestID);

	if (!Quest->Definition.CompletionFlag.IsNone())
	{
		if (UWitSaveSubsystem* Save = GetGameInstance()->GetSubsystem<UWitSaveSubsystem>())
		{
			Save->SetStoryFlag(Quest->Definition.CompletionFlag);
		}
	}

	UE_LOG(LogTenaliRama, Log, TEXT("Quest completed: %s"), *QuestID.ToString());
	OnQuestCompleted.Broadcast(QuestID);
}

void UWitQuestSubsystem::SyncQuestStateToSave(FName QuestID) const
{
	const FQuestRuntime* Quest = Quests.Find(QuestID);
	if (!Quest)
	{
		return;
	}
	if (UWitSaveSubsystem* Save = GetGameInstance()->GetSubsystem<UWitSaveSubsystem>())
	{
		FQuestSaveState State;
		State.ObjectiveIndex = Quest->ObjectiveIndex == INDEX_NONE ? 0 : Quest->ObjectiveIndex;
		State.bCompleted = Quest->bCompleted;
		Save->StoreQuestState(QuestID, State);
	}
}
