#include "TenaliRamaNPC.h"
#include "AIController.h"
#include "Dialogue/TRDialogueComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NavigationSystem.h"
#include "TimerManager.h"
#include "TenaliRamaWit.h"

ATenaliRamaNPC::ATenaliRamaNPC()
{
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldAndSpawned;
	bUseControllerRotationYaw = false;

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->bOrientRotationToMovement = true;
	Movement->RotationRate = FRotator(0.f, 240.f, 0.f);
	Movement->MaxWalkSpeed = 160.f;

	Dialogue = CreateDefaultSubobject<UTRDialogueComponent>(TEXT("Dialogue"));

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

void ATenaliRamaNPC::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (WanderRadius > 0.f)
	{
		GetWorldTimerManager().SetTimer(WanderTimerHandle, this, &ATenaliRamaNPC::WanderToRandomPoint, WanderPauseSeconds, true, 1.5f);
	}
}

void ATenaliRamaNPC::BeginPlay()
{
	Super::BeginPlay();
}

void ATenaliRamaNPC::WanderToRandomPoint()
{
	if (!TryWanderNow())
	{
		return;
	}
}

bool ATenaliRamaNPC::TryWanderNow()
{
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	AAIController* AIC = Cast<AAIController>(GetController());
	if (!NavSys || !AIC)
	{
		return false;
	}

	FNavLocation Destination;
	if (NavSys->GetRandomReachablePointInRadius(GetActorLocation(), WanderRadius, Destination))
	{
		AIC->MoveToLocation(Destination.Location, 60.f);
		return true;
	}
	return false;
}

void ATenaliRamaNPC::Interact_Implementation(AActor* Interactor)
{
	if (Dialogue)
	{
		if (!Dialogue->BeginConversation(Interactor))
		{
			UE_LOG(LogTenaliRama, Log, TEXT("%s has no dialogue yet."), *GetName());
		}
	}
}

FText ATenaliRamaNPC::GetInteractPrompt_Implementation() const
{
	return Dialogue && Dialogue->IsConversationActive()
		? FText::GetEmpty()
		: FText::Format(NSLOCTEXT("TenaliRama", "TalkTo", "Talk to {0}"), DisplayName);
}
