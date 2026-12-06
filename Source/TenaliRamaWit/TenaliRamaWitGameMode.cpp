#include "TenaliRamaWitGameMode.h"
#include "TenaliRamaCharacter.h"
#include "TenaliRamaPlayerController.h"

ATenaliRamaWitGameMode::ATenaliRamaWitGameMode()
{
	DefaultPawnClass = ATenaliRamaCharacter::StaticClass();
	PlayerControllerClass = ATenaliRamaPlayerController::StaticClass();
}
