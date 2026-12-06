#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Dialogue/TRDialogueTypes.h"
#include "TenaliRamaPlayerController.generated.h"

class UInputAction;
class UInputMappingContext;
class UTRHUDWidget;
class UTRDialogueWidget;
class ATenaliRamaCharacter;
struct FInputActionValue;

/**
 * Wires Enhanced Input (created at runtime - no binary input assets needed),
 * owns the HUD and dialogue widgets, and routes dialogue choices back to the
 * active conversation.
 */
UCLASS()
class TENALIRAMAWIT_API ATenaliRamaPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATenaliRamaPlayerController();

	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

	// --- Dialogue UI (called by UTRDialogueComponent) ---
	void SetActiveDialogue(class UTRDialogueComponent* DialogueComponent);
	void ShowDialogueNode(const FDialogueNode& Node);
	void HideDialogue();
	void HandleDialogueChoiceClicked(int32 ChoiceIndex);

	// --- HUD helpers ---
	void SetInteractPrompt(const FText& Prompt);
	void SetSubtitle(const FText& Subtitle);

private:
	// --- Enhanced Input handlers, forwarded to the pawn ---
	void OnMove(const FInputActionValue& Value);
	void OnLook(const FInputActionValue& Value);
	void OnJumpPressed();
	void OnJumpReleased();
	void OnSprintPressed();
	void OnSprintReleased();
	void OnInteract();
	void OnSave();
	void OnLoad();

	// HUD/quest subscriptions (dynamic delegates require UFUNCTION)
	UFUNCTION()
	void HandleWitChanged(int32 NewWitPoints);

	UFUNCTION()
	void HandleObjectiveChanged(FName QuestID, FText ObjectiveText);

	UFUNCTION()
	void HandleQuestCompleted(FName QuestID);

	void SetupRuntimeInput();
	void QuickSave();
	void QuickLoad();
	void UpdateInteractPrompt();
	void BindQuestHud();

	UPROPERTY(Transient)
	TObjectPtr<UInputMappingContext> RuntimeMappingContext;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> SaveAction;

	UPROPERTY(Transient)
	TObjectPtr<UInputAction> LoadAction;

	UPROPERTY(Transient)
	TObjectPtr<UTRHUDWidget> HUDWidget;

	UPROPERTY(Transient)
	TObjectPtr<UTRDialogueWidget> DialogueWidget;

	/** While a conversation is open this points at its component. */
	TWeakObjectPtr<class UTRDialogueComponent> ActiveDialogue;

	FTimerHandle PromptRefreshHandle;
};
