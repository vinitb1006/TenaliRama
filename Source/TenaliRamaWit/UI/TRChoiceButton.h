#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
#include "TRChoiceButton.generated.h"

/**
 * A UButton that carries which dialogue choice it represents, so a single
 * UFUNCTION click handler can route the right choice index back to the
 * conversation runtime.
 */
UCLASS()
class TENALIRAMAWIT_API UTRChoiceButton : public UButton
{
	GENERATED_BODY()

public:
	UTRChoiceButton();

	int32 ChoiceIndex = -1;

	TFunction<void(int32)> OnPicked;

protected:
	UFUNCTION()
	void HandleClicked();

	virtual void PostInitProperties() override;
};
