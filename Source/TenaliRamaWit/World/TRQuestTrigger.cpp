#include "World/TRQuestTrigger.h"
#include "Components/BoxComponent.h"
#include "Engine/GameInstance.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "Save/TRWitSaveSubsystem.h"
#include "TenaliRamaPlayerController.h"
#include "Engine/World.h"

ATRQuestTrigger::ATRQuestTrigger()
{
	PrimaryActorTick.bCanEverTick = false;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	RootComponent = TriggerBox;
	TriggerBox->InitBoxExtent(BoxExtent);
	TriggerBox->SetCollisionProfileName(TEXT("Trigger"));
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ATRQuestTrigger::OnOverlap);
}

void ATRQuestTrigger::BeginPlay()
{
	Super::BeginPlay();
	TriggerBox->SetBoxExtent(BoxExtent);
}

void ATRQuestTrigger::OnOverlap(UPrimitiveComponent*, AActor* OtherActor,
	UPrimitiveComponent*, int32, bool, const FHitResult&)
{
	if (bFired || !OtherActor)
	{
		return;
	}
	if (!OtherActor->IsA<APawn>() || OtherActor != UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
	{
		return;
	}
	bFired = true;

	if (UGameInstance* GameInstance = GetWorld()->GetGameInstance())
	{
		if (UWitSaveSubsystem* Save = GameInstance->GetSubsystem<UWitSaveSubsystem>())
		{
			Save->SetStoryFlag(TriggerTag);
		}
	}

	if (!LocationTitle.IsEmpty())
	{
		if (ATenaliRamaPlayerController* PC = Cast<ATenaliRamaPlayerController>(
			UGameplayStatics::GetPlayerController(GetWorld(), 0)))
		{
			PC->SetSubtitle(LocationTitle);
		}
	}
}
