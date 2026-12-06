#include "Dialogue/TRDialogueComponent.h"
#include "Save/TRWitSaveSubsystem.h"
#include "TenaliRamaPlayerController.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Json.h"
#include "Misc/FileHelper.h"
#include "TenaliRamaWit.h"

UTRDialogueComponent::UTRDialogueComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

UWitSaveSubsystem* UTRDialogueComponent::GetSaveSubsystem() const
{
	UWorld* World = GetWorld();
	UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<UWitSaveSubsystem>() : nullptr;
}

bool UTRDialogueComponent::BeginConversation(AActor* InteractorPawn)
{
	if (bConversationActive)
	{
		return false;
	}

	const FDialogueConversation* Found = nullptr;

	if (!DialogueJsonPath.IsEmpty())
	{
		const FString AbsolutePath = FPaths::Combine(FPaths::ProjectContentDir(), DialogueJsonPath);
		FString JsonText;
		if (FFileHelper::LoadFileToString(JsonText, *AbsolutePath))
		{
			TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonText);
			TSharedPtr<FJsonObject> Root;
			if (FJsonSerializer::Deserialize(Reader, Root) && Root.IsValid())
			{
				const TSharedPtr<FJsonObject> Conversations = Root->GetObjectField(TEXT("conversations"));
				if (Conversations.IsValid())
				{
					const TSharedPtr<FJsonObject> ConvObj = Conversations->GetObjectField(ConversationID.ToString());
					if (ConvObj.IsValid())
					{
						ActiveConversation.ConversationID = ConversationID;
						ActiveConversation.StartNodeID = *ConvObj->GetStringField(TEXT("startNode"));
						for (const TPair<FString, TSharedPtr<FJsonValue>>& NodePair : ConvObj->GetObjectField(TEXT("nodes")))
						{
							const TSharedPtr<FJsonObject> NodeObj = NodePair.Value->AsObject();
							if (!NodeObj.IsValid())
							{
								continue;
							}

							FDialogueNode Node;
							Node.NodeID = *NodePair.Key;
							Node.SpeakerName = FText::FromString(NodeObj->GetStringField(TEXT("speaker")));
							Node.Line = FText::FromString(NodeObj->GetStringField(TEXT("line")));

							for (const TSharedPtr<FJsonValue>& ChoiceValue : NodeObj->GetArrayField(TEXT("choices")))
							{
								const TSharedPtr<FJsonObject> ChoiceObj = ChoiceValue->AsObject();
								if (!ChoiceObj.IsValid())
								{
									continue;
								}

								FDialogueChoice Choice;
								Choice.ChoiceText = FText::FromString(ChoiceObj->GetStringField(TEXT("text")));
								Choice.NextNodeID = *ChoiceObj->GetStringField(TEXT("next"));
								Choice.WitPoints = ChoiceObj->GetIntegerField(TEXT("wit"));
								Choice.MinWitPoints = ChoiceObj->GetIntegerField(TEXT("minWit"));
								Choice.RequiresFlag = *ChoiceObj->GetStringField(TEXT("requireFlag"));
								Choice.SetsFlag = *ChoiceObj->GetStringField(TEXT("setFlag"));
								Choice.bEndsConversation = ChoiceObj->GetBoolField(TEXT("ends"));
								Node.Choices.Add(Choice);
							}

							ActiveConversation.Nodes.Add(Node.NodeID, MoveTemp(Node));
						}
						Found = &ActiveConversation;
					}
				}
			}
			else
			{
				UE_LOG(LogTenaliRama, Error, TEXT("Dialogue JSON invalid: %s"), *AbsolutePath);
			}
		}
		else
		{
			UE_LOG(LogTenaliRama, Warning, TEXT("Dialogue JSON missing: %s"), *AbsolutePath);
		}
	}
	else if (DialogueAsset)
	{
		Found = DialogueAsset->FindConversation(ConversationID);
		if (Found)
		{
			ActiveConversation = *Found;
		}
	}

	if (!Found || !ActiveConversation.Nodes.Contains(ActiveConversation.StartNodeID))
	{
		UE_LOG(LogTenaliRama, Warning, TEXT("No conversation '%s' on %s"), *ConversationID.ToString(), *GetOwner()->GetName());
		return false;
	}

	Interactor = InteractorPawn;
	bConversationActive = true;

	if (ATenaliRamaPlayerController* PC = Cast<ATenaliRamaPlayerController>(
		Interactor.IsValid() ? Interactor->GetInstigatorController() : nullptr))
	{
		PC->SetActiveDialogue(this);
	}

	ShowNodeToPlayer(ActiveConversation.StartNodeID);
	return true;
}

void UTRDialogueComponent::ChooseOption(int32 Index)
{
	const FDialogueNode* Node = GetCurrentNode();
	if (!Node || !Node->Choices.IsValidIndex(Index))
	{
		EndConversation();
		return;
	}

	ApplyChoice(Node->Choices[Index]);
}

void UTRDialogueComponent::ApplyChoice(const FDialogueChoice& Choice)
{
	if (UWitSaveSubsystem* Save = GetSaveSubsystem())
	{
		Save->AddWitPoints(Choice.WitPoints);
		if (!Choice.SetsFlag.IsNone())
		{
			Save->SetStoryFlag(Choice.SetsFlag);
		}
	}

	if (Choice.bEndsConversation || Choice.NextNodeID.IsNone() || !ActiveConversation.Nodes.Contains(Choice.NextNodeID))
	{
		EndConversation();
		return;
	}

	ShowNodeToPlayer(Choice.NextNodeID);
}

void UTRDialogueComponent::ShowNodeToPlayer(const FName NodeID)
{
	const FDialogueNode* Node = ActiveConversation.Nodes.Find(NodeID);
	if (!Node)
	{
		EndConversation();
		return;
	}

	CurrentNodeID = NodeID;

	ATenaliRamaPlayerController* PC = Cast<ATenaliRamaPlayerController>(
		Interactor.IsValid() ? Interactor->GetInstigatorController() : nullptr);
	if (!PC)
	{
		PC = Cast<ATenaliRamaPlayerController>(GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr);
	}
	if (PC)
	{
		PC->ShowDialogueNode(*Node);
	}
}

void UTRDialogueComponent::EndConversation()
{
	bConversationActive = false;
	CurrentNodeID = NAME_None;

	ATenaliRamaPlayerController* PC = Cast<ATenaliRamaPlayerController>(
		Interactor.IsValid() ? Interactor->GetInstigatorController() : nullptr);
	if (!PC)
	{
		PC = Cast<ATenaliRamaPlayerController>(GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr);
	}
	if (PC)
	{
		PC->HideDialogue();
	}

	// Flag that this NPC was talked to (for Talk objectives).
	if (UWitSaveSubsystem* Save = GetSaveSubsystem())
	{
		if (!ConversationID.IsNone())
		{
			Save->SetStoryFlag(*FString::Printf(TEXT("Talked_%s"), *ConversationID.ToString()));
		}
	}

	Interactor.Reset();
}

const FDialogueNode* UTRDialogueComponent::GetCurrentNode() const
{
	return ActiveConversation.Nodes.Find(CurrentNodeID);
}
