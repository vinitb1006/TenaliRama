#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interaction/TRInteractable.h"
#include "TenaliRamaNPC.generated.h"

class UTRDialogueComponent;
class UStaticMeshComponent;

/**
 * Base NPC of Vijayanagara: wanders a small area using the navmesh and
 * talks through its UTRDialogueComponent when the player interacts.
 * NPCs are placed by Tools/build_chapter1_level.py with a ConversationID.
 *
 * Placeholder visual (engine shapes) - see docs/ASSETS.md for the
 * MetaHuman / custom-mesh pipeline that makes these characters realistic.
 */
UCLASS()
class TENALIRAMAWIT_API ATenaliRamaNPC : public ACharacter, public ITRInteractable
{
	GENERATED_BODY()

public:
	ATenaliRamaNPC();

	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractPrompt_Implementation() const override;

	/** Display name shown in prompts and dialogue. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NPC")
	FText DisplayName = FText::FromString(TEXT("Citizen"));

	/** Wanders up to this many units from the spawn point. 0 = stands still. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NPC", meta=(ClampMin="0"))
	float WanderRadius = 400.f;

	/** Seconds to wait between wanders. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NPC", meta=(ClampMin="1"))
	float WanderPauseSeconds = 5.f;

protected:
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;

private:
	void WanderToRandomPoint();
	bool TryWanderNow();

	UPROPERTY(VisibleAnywhere, Category="Dialogue")
	TObjectPtr<UTRDialogueComponent> Dialogue;

	/** Placeholder visuals, swapped for real meshes via docs/ASSETS.md. */
	UPROPERTY(VisibleAnywhere, Category="Visuals")
	TObjectPtr<UStaticMeshComponent> BodyMesh;

	UPROPERTY(VisibleAnywhere, Category="Visuals")
	TObjectPtr<UStaticMeshComponent> HeadMesh;

	FTimerHandle WanderTimerHandle;
};
