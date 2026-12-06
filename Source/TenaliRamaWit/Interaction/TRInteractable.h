#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "TRInteractable.generated.h"

UINTERFACE(MinimalAPI, BlueprintType)
class UTRInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Anything the player can walk up to and press E on: NPCs, doors, market
 * stalls, riddle stones. Implemented in C++ by TRNPCCharacter; can also be
 * implemented by Blueprint classes for fast level prototyping.
 */
class TENALIRAMAWIT_API ITRInteractable
{
	GENERATED_BODY()

public:
	/** Called by the player's interaction system when E is pressed. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
	void Interact(AActor* Interactor);
	virtual void Interact_Implementation(AActor* Interactor) {}

	/** Short prompt shown on the HUD, e.g. "Talk to Gate Guard Bhima". */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
	FText GetInteractPrompt() const;
	virtual FText GetInteractPrompt_Implementation() const { return FText::GetEmpty(); }
};
