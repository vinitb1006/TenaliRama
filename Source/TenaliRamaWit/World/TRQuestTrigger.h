#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TRQuestTrigger.generated.h"

class UBoxComponent;

/**
 * Invisible quest volume: when Tenali Rama walks in, it raises a story flag
 * (e.g. GatesReached, PalaceCourtyard) that advances the active quest.
 * Placed by Tools/build_chapter1_level.py.
 */
UCLASS()
class TENALIRAMAWIT_API ATRQuestTrigger : public AActor
{
	GENERATED_BODY()

public:
	ATRQuestTrigger();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	FName TriggerTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	FVector BoxExtent = FVector(300.f, 300.f, 250.f);

	/** Shown once when entered; empty = silent. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	FText LocationTitle;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere, Category="Quest")
	TObjectPtr<UBoxComponent> TriggerBox;

private:
	bool bFired = false;
};
