#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interaction/TRInteractable.h"
#include "TenaliRamaCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USphereComponent;
class UStaticMeshComponent;
struct FInputActionValue;

/**
 * Tenali Rama - the player character. Full 3D third-person controller:
 * free look, WASD movement, sprint, jump, and context interaction.
 *
 * The default visual is an engine-shape PLACEHOLDER figure so the project
 * runs out of the box; replace it with a MetaHuman or custom skeletal mesh
 * (see docs/ASSETS.md - "Making it look real").
 */
UCLASS()
class TENALIRAMAWIT_API ATenaliRamaCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ATenaliRamaCharacter();

	virtual void Tick(float DeltaSeconds) override;

	// --- Called by the player controller's Enhanced Input bindings ---
	void HandleMove(const FInputActionValue& Value);
	void HandleLook(const FInputActionValue& Value);
	void HandleJumpPressed();
	void HandleJumpReleased();
	void HandleSprintPressed();
	void HandleSprintReleased();
	void HandleInteract();

	/** Dialogue locks all gameplay input except camera look. */
	void SetGameplayInputLocked(bool bLocked);

	/** Nearest interactable currently in range, or nullptr. */
	AActor* GetBestInteractable() const;

	USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnInteractionSphereBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnInteractionSphereEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

private:
	void UpdateBestInteractable();
	void InteractWithNearest();

	UPROPERTY(VisibleAnywhere, Category="Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, Category="Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, Category="Interaction")
	TObjectPtr<USphereComponent> InteractionSphere;

	/** Placeholder body visual - replaced by a real skeletal mesh later. */
	UPROPERTY(VisibleAnywhere, Category="Visuals")
	TObjectPtr<UStaticMeshComponent> BodyMesh;

	/** Placeholder head visual - replaced by a real skeletal mesh later. */
	UPROPERTY(VisibleAnywhere, Category="Visuals")
	TObjectPtr<UStaticMeshComponent> HeadMesh;

	/** Interactables currently inside the interaction sphere. */
	UPROPERTY(Transient)
	TArray<TWeakObjectPtr<AActor>> InteractablesInRange;

	TWeakObjectPtr<AActor> BestInteractable;

	float WalkSpeed = 320.f;
	float SprintSpeed = 620.f;
	bool bInputLocked = false;
	bool bSprinting = false;
};
