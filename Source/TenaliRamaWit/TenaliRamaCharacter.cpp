#include "TenaliRamaCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputActionValue.h"
#include "Engine/World.h"

ATenaliRamaCharacter::ATenaliRamaCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(38.f, 92.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->bOrientRotationToMovement = true;
	Movement->RotationRate = FRotator(0.f, 560.f, 0.f);
	Movement->JumpZVelocity = 480.f;
	Movement->AirControl = 0.35f;
	Movement->MaxWalkSpeed = WalkSpeed;
	Movement->BrakingDecelerationWalking = 1600.f;
	Movement->MinAnalogWalkSpeed = 25.f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 340.f;
	CameraBoom->SocketOffset = FVector(0.f, 55.f, 75.f);
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 12.f;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	FollowCamera->FieldOfView = 85.f;

	InteractionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionSphere"));
	InteractionSphere->SetupAttachment(RootComponent);
	InteractionSphere->InitSphereRadius(240.f);
	InteractionSphere->SetCollisionProfileName(TEXT("Trigger"));
	InteractionSphere->OnComponentBeginOverlap.AddDynamic(this, &ATenaliRamaCharacter::OnInteractionSphereBeginOverlap);
	InteractionSphere->OnComponentEndOverlap.AddDynamic(this, &ATenaliRamaCharacter::OnInteractionSphereEndOverlap);

	// --- Placeholder figure (cylinder body + sphere head from engine content).
	// Replace with a MetaHuman / custom skeletal mesh - see docs/ASSETS.md. ---
	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaceholderBody"));
	BodyMesh->SetupAttachment(GetCapsuleComponent());
	BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaceholderHead"));
	HeadMesh->SetupAttachment(GetCapsuleComponent());
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMeshFinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMeshFinder(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (CylinderMeshFinder.Succeeded())
	{
		BodyMesh->SetStaticMesh(CylinderMeshFinder.Object);
		BodyMesh->SetRelativeLocation(FVector(0.f, 0.f, -12.f));
		BodyMesh->SetRelativeScale3D(FVector(0.85f, 0.7f, 1.7f));
	}
	if (SphereMeshFinder.Succeeded())
	{
		HeadMesh->SetStaticMesh(SphereMeshFinder.Object);
		HeadMesh->SetRelativeLocation(FVector(0.f, 0.f, 78.f));
		HeadMesh->SetRelativeScale3D(FVector(0.75f, 0.75f, 0.8f));
	}
}

void ATenaliRamaCharacter::BeginPlay()
{
	Super::BeginPlay();
	// Start of Chapter 1: the wanderer arrives at the City of Victory.
}

void ATenaliRamaCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateBestInteractable();
}

void ATenaliRamaCharacter::HandleMove(const FInputActionValue& Value)
{
	if (bInputLocked || !Controller)
	{
		return;
	}

	const FVector2D Axis = Value.Get<FVector2D>();
	const FRotator YawOnly(0.f, Controller->GetControlRotation().Yaw, 0.f);

	if (Axis.Y != 0.f)
	{
		AddMovementInput(YawOnly.RotateVector(FVector::ForwardVector), Axis.Y);
	}
	if (Axis.X != 0.f)
	{
		AddMovementInput(YawOnly.RotateVector(FVector::RightVector), Axis.X);
	}
}

void ATenaliRamaCharacter::HandleLook(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}

void ATenaliRamaCharacter::HandleJumpPressed()
{
	if (!bInputLocked)
	{
		Jump();
	}
}

void ATenaliRamaCharacter::HandleJumpReleased()
{
	StopJumping();
}

void ATenaliRamaCharacter::HandleSprintPressed()
{
	bSprinting = true;
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void ATenaliRamaCharacter::HandleSprintReleased()
{
	bSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ATenaliRamaCharacter::HandleInteract()
{
	if (bInputLocked)
	{
		return;
	}
	InteractWithNearest();
}

void ATenaliRamaCharacter::SetGameplayInputLocked(bool bLocked)
{
	bInputLocked = bLocked;
	if (bLocked)
	{
		StopJumping();
	}
	else if (bSprinting)
	{
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	}
	else
	{
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	}
}

AActor* ATenaliRamaCharacter::GetBestInteractable() const
{
	return BestInteractable.Get();
}

void ATenaliRamaCharacter::UpdateBestInteractable()
{
	AActor* Best = nullptr;
	float BestDistSq = TNumericLimits<float>::Max();

	for (const TWeakObjectPtr<AActor>& WeakActor : InteractablesInRange)
	{
		AActor* Candidate = WeakActor.Get();
		if (!Candidate || !Candidate->Implements<UTRInteractable>())
		{
			continue;
		}
		const float DistSq = FVector::DistSquared(GetActorLocation(), Candidate->GetActorLocation());
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			Best = Candidate;
		}
	}

	BestInteractable = Best;
}

void ATenaliRamaCharacter::InteractWithNearest()
{
	AActor* Target = BestInteractable.Get();
	if (Target && Target->Implements<UTRInteractable>())
	{
		ITRInteractable::Execute_Interact(Target, this);
	}
}

void ATenaliRamaCharacter::OnInteractionSphereBeginOverlap(UPrimitiveComponent*, AActor* OtherActor,
	UPrimitiveComponent*, int32, bool, const FHitResult&)
{
	if (OtherActor && OtherActor != this && OtherActor->Implements<UTRInteractable>())
	{
		InteractablesInRange.AddUnique(OtherActor);
	}
}

void ATenaliRamaCharacter::OnInteractionSphereEndOverlap(UPrimitiveComponent*, AActor* OtherActor,
	UPrimitiveComponent*, int32)
{
	InteractablesInRange.Remove(OtherActor);
}
