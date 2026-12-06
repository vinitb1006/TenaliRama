#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TenaliRamaWitGameMode.generated.h"

/**
 * Chapter 1 game mode: spawns the Tenali Rama pawn and player controller.
 * Story state (wit, flags, quests) lives on GameInstance subsystems so it
 * survives level changes and console/desktop transitions.
 */
UCLASS()
class TENALIRAMAWIT_API ATenaliRamaWitGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATenaliRamaWitGameMode();
};
