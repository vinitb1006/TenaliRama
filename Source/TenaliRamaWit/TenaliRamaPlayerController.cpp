#include "TenaliRamaPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "InputCoreTypes.h"
#include "Engine/LocalPlayer.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Dialogue/TRDialogueComponent.h"
#include "Quests/TRQuestSubsystem.h"
#include "Save/TRWitSaveSubsystem.h"
#include "TenaliRamaCharacter.h"
#include "UI/TRDialogueWidget.h"
#include "UI/TRHUDWidget.h"

ATenaliRamaPlayerController::ATenaliRamaPlayerController()
{
	bShowMouseCursor = false;
	DefaultMouseCursor = EMouseCursor::Default;
}

void ATenaliRamaPlayerController::BeginPlay()
{
	Super::BeginPlay();

	SetupRuntimeInput();

	if (UTRHUDWidget* NewHud = CreateWidget<UTRHUDWidget>(this, UTRHUDWidget::StaticClass()))
	{
		HUDWidget = NewHud;
		HUDWidget->AddToViewport(0);
	}

	if (UTRDialogueWidget* NewDialogue = CreateWidget<UTRDialogueWidget>(this, UTRDialogueWidget::StaticClass()))
	{
		DialogueWidget = NewDialogue;
		DialogueWidget->AddToViewport(1);
		DialogueWidget->OnChoicePicked = [this](int32 ChoiceIndex)
		{
			HandleDialogueChoiceClicked(ChoiceIndex);
		};
	}

	BindQuestHud();

	GetWorldTimerManager().SetTimer(PromptRefreshHandle, this,
		&ATenaliRamaPlayerController::UpdateInteractPrompt, 0.2f, true, 0.5f);
}

void ATenaliRamaPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	SetupRuntimeInput();
}

void ATenaliRamaPlayerController::SetupRuntimeInput()
{
	if (!IsLocalController())
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!Subsystem)
	{
		return;
	}

	Subsystem->ClearAllMappings();

	RuntimeMappingContext = NewObject<UInputMappingContext>(this, TEXT("RTC_RuntimeIMC"));
	MoveAction = NewObject<UInputAction>(this, TEXT("RTC_IA_Move"));
	MoveAction->ValueType = EInputActionValueType::Axis2D;

	LookAction = NewObject<UInputAction>(this, TEXT("RTC_IA_Look"));
	LookAction->ValueType = EInputActionValueType::Axis2D;

	JumpAction = NewObject<UInputAction>(this, TEXT("RTC_IA_Jump"));
	JumpAction->ValueType = EInputActionValueType::Boolean;

	SprintAction = NewObject<UInputAction>(this, TEXT("RTC_IA_Sprint"));
	SprintAction->ValueType = EInputActionValueType::Boolean;

	InteractAction = NewObject<UInputAction>(this, TEXT("RTC_IA_Interact"));
	InteractAction->ValueType = EInputActionValueType::Boolean;

	SaveAction = NewObject<UInputAction>(this, TEXT("RTC_IA_Save"));
	SaveAction->ValueType = EInputActionValueType::Boolean;

	LoadAction = NewObject<UInputAction>(this, TEXT("RTC_IA_Load"));
	LoadAction->ValueType = EInputActionValueType::Boolean;

	auto MapKey = [this](UInputAction* Action, FKey Key, bool bNegate)
	{
		FEnhancedActionKeyMapping& Mapping = RuntimeMappingContext->MapKey(Action, Key);
		if (bNegate)
		{
			UInputModifierNegate* Negate = NewObject<UInputModifierNegate>(RuntimeMappingContext);
			Mapping.Modifiers.Add(Negate);
		}
	};

	MapKey(MoveAction, EKeys::W, false);
	MapKey(MoveAction, EKeys::S, true);
	MapKey(MoveAction, EKeys::A, true);
	MapKey(MoveAction, EKeys::D, false);
	MapKey(LookAction, EKeys::Mouse2D, false);
	MapKey(JumpAction, EKeys::SpaceBar, false);
	MapKey(SprintAction, EKeys::LeftShift, false);
	MapKey(InteractAction, EKeys::E, false);
	MapKey(SaveAction, EKeys::F5, false);
	MapKey(LoadAction, EKeys::F9, false);

	Subsystem->AddMappingContext(RuntimeMappingContext, 0);

	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent))
	{
		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATenaliRamaPlayerController::OnMove);
		Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &ATenaliRamaPlayerController::OnLook);
		Input->BindAction(JumpAction, ETriggerEvent::Started, this, &ATenaliRamaPlayerController::OnJumpPressed);
		Input->BindAction(JumpAction, ETriggerEvent::Completed, this, &ATenaliRamaPlayerController::OnJumpReleased);
		Input->BindAction(SprintAction, ETriggerEvent::Started, this, &ATenaliRamaPlayerController::OnSprintPressed);
		Input->BindAction(SprintAction, ETriggerEvent::Completed, this, &ATenaliRamaPlayerController::OnSprintReleased);
		Input->BindAction(InteractAction, ETriggerEvent::Started, this, &ATenaliRamaPlayerController::OnInteract);
		Input->BindAction(SaveAction, ETriggerEvent::Started, this, &ATenaliRamaPlayerController::OnSave);
		Input->BindAction(LoadAction, ETriggerEvent::Started, this, &ATenaliRamaPlayerController::OnLoad);
	}
}

void ATenaliRamaPlayerController::SetActiveDialogue(UTRDialogueComponent* DialogueComponent)
{
	ActiveDialogue = DialogueComponent;
	if (DialogueComponent)
	{
		SetShowMouseCursor(true);
		FInputModeGameAndUI Mode;
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		SetInputMode(Mode);
		if (ATenaliRamaCharacter* Rama = Cast<ATenaliRamaCharacter>(GetPawn()))
		{
			Rama->SetGameplayInputLocked(true);
		}
	}
}

void ATenaliRamaPlayerController::ShowDialogueNode(const FDialogueNode& Node)
{
	if (!DialogueWidget)
	{
		return;
	}

	if (const UWitSaveSubsystem* Save = GetGameInstance() ? GetGameInstance()->GetSubsystem<UWitSaveSubsystem>() : nullptr)
	{
		DialogueWidget->ShowNode(Node, Save->GetWitPoints(), Save->GetAllStoryFlags());
	}
}

void ATenaliRamaPlayerController::HideDialogue()
{
	ActiveDialogue = nullptr;
	SetShowMouseCursor(false);
	SetInputMode(FInputModeGameOnly());

	if (ATenaliRamaCharacter* Rama = Cast<ATenaliRamaCharacter>(GetPawn()))
	{
		Rama->SetGameplayInputLocked(false);
	}
	if (DialogueWidget)
	{
		DialogueWidget->HideDialogue();
	}
}

void ATenaliRamaPlayerController::HandleDialogueChoiceClicked(int32 ChoiceIndex)
{
	if (UTRDialogueComponent* Dialogue = ActiveDialogue.Get())
	{
		Dialogue->ChooseOption(ChoiceIndex);
	}
}

void ATenaliRamaPlayerController::SetInteractPrompt(const FText& Prompt)
{
	if (HUDWidget)
	{
		HUDWidget->SetPromptText(Prompt);
	}
}

void ATenaliRamaPlayerController::SetSubtitle(const FText& Subtitle)
{
	if (HUDWidget)
	{
		HUDWidget->SetSubtitleText(Subtitle);
	}
}

void ATenaliRamaPlayerController::UpdateInteractPrompt()
{
	if (ActiveDialogue.IsValid())
	{
		SetInteractPrompt(FText::GetEmpty());
		return;
	}

	const ATenaliRamaCharacter* Rama = Cast<ATenaliRamaCharacter>(GetPawn());
	AActor* Target = Rama ? Rama->GetBestInteractable() : nullptr;
	if (Target && Target->Implements<UTRInteractable>())
	{
		SetInteractPrompt(ITRInteractable::Execute_GetInteractPrompt(Target));
	}
	else
	{
		SetInteractPrompt(FText::GetEmpty());
	}
}

void ATenaliRamaPlayerController::BindQuestHud()
{
	UGameInstance* GameInstance = GetGameInstance();
	if (!GameInstance || !HUDWidget)
	{
		return;
	}

	UWitSaveSubsystem* Save = GameInstance->GetSubsystem<UWitSaveSubsystem>();
	UWitQuestSubsystem* Quests = GameInstance->GetSubsystem<UWitQuestSubsystem>();
	if (!Save || !Quests)
	{
		return;
	}

	Save->OnWitPointsChanged.AddDynamic(this, &ATenaliRamaPlayerController::HandleWitChanged);
	Quests->OnCurrentObjectiveChanged.AddDynamic(this, &ATenaliRamaPlayerController::HandleObjectiveChanged);
	Quests->OnQuestCompleted.AddDynamic(this, &ATenaliRamaPlayerController::HandleQuestCompleted);

	HUDWidget->SetWitPoints(Save->GetWitPoints());

	if (!Quests->IsQuestCompleted(TEXT("Q_Main_01")) && Quests->GetCurrentQuestID().IsNone())
	{
		Quests->StartQuest(TEXT("Q_Main_01"));
	}
}

void ATenaliRamaPlayerController::QuickSave()
{
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UWitSaveSubsystem* Save = GameInstance->GetSubsystem<UWitSaveSubsystem>())
		{
			SetSubtitle(Save->SaveToSlot(0)
				? NSLOCTEXT("TenaliRama", "Saved", "The scribes have recorded your tale. [F5 saved]")
				: NSLOCTEXT("TenaliRama", "SaveFailed", "The scribe's ink has run dry. Save failed."));
		}
	}
}

void ATenaliRamaPlayerController::QuickLoad()
{
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UWitSaveSubsystem* Save = GameInstance->GetSubsystem<UWitSaveSubsystem>())
		{
			if (Save->LoadFromSlot(0))
			{
				FVector Location;
				FRotator Rotation;
				if (Save->GetSavedPlayerTransform(Location, Rotation))
				{
					if (APawn* Pawn = GetPawn())
					{
						Pawn->SetActorLocationAndRotation(Location, Rotation, false, nullptr, ETeleportType::TeleportPhysics);
					}
				}
				SetSubtitle(NSLOCTEXT("TenaliRama", "Loaded", "The tale resumes where you left it. [F9 loaded]"));
			}
		}
	}
}

// --- Enhanced Input handlers ----------------------------------------------

#include "InputActionValue.h"

void ATenaliRamaPlayerController::OnMove(const FInputActionValue& Value)
{
	if (ATenaliRamaCharacter* Rama = Cast<ATenaliRamaCharacter>(GetPawn()))
	{
		Rama->HandleMove(Value);
	}
}

void ATenaliRamaPlayerController::OnLook(const FInputActionValue& Value)
{
	if (ATenaliRamaCharacter* Rama = Cast<ATenaliRamaCharacter>(GetPawn()))
	{
		Rama->HandleLook(Value);
	}
}

void ATenaliRamaPlayerController::OnJumpPressed()
{
	if (ATenaliRamaCharacter* Rama = Cast<ATenaliRamaCharacter>(GetPawn()))
	{
		Rama->HandleJumpPressed();
	}
}

void ATenaliRamaPlayerController::OnJumpReleased()
{
	if (ATenaliRamaCharacter* Rama = Cast<ATenaliRamaCharacter>(GetPawn()))
	{
		Rama->HandleJumpReleased();
	}
}

void ATenaliRamaPlayerController::OnSprintPressed()
{
	if (ATenaliRamaCharacter* Rama = Cast<ATenaliRamaCharacter>(GetPawn()))
	{
		Rama->HandleSprintPressed();
	}
}

void ATenaliRamaPlayerController::OnSprintReleased()
{
	if (ATenaliRamaCharacter* Rama = Cast<ATenaliRamaCharacter>(GetPawn()))
	{
		Rama->HandleSprintReleased();
	}
}

void ATenaliRamaPlayerController::OnInteract()
{
	if (ATenaliRamaCharacter* Rama = Cast<ATenaliRamaCharacter>(GetPawn()))
	{
		Rama->HandleInteract();
	}
}

void ATenaliRamaPlayerController::OnSave()
{
	QuickSave();
}

void ATenaliRamaPlayerController::OnLoad()
{
	QuickLoad();
}

// --- HUD/quest subscriptions ----------------------------------------------

void ATenaliRamaPlayerController::HandleWitChanged(int32 NewWitPoints)
{
	if (HUDWidget)
	{
		HUDWidget->SetWitPoints(NewWitPoints);
	}
}

void ATenaliRamaPlayerController::HandleObjectiveChanged(FName, FText ObjectiveText)
{
	if (HUDWidget)
	{
		HUDWidget->SetObjectiveText(ObjectiveText);
	}
}

void ATenaliRamaPlayerController::HandleQuestCompleted(FName QuestID)
{
	if (HUDWidget)
	{
		HUDWidget->SetObjectiveText(FText::Format(
			NSLOCTEXT("TenaliRama", "QuestDoneFmt", "Chapter tale complete: {0}"), FText::FromName(QuestID)));
	}
}
