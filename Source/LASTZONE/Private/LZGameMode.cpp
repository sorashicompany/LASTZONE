#include "LZGameMode.h"
#include "LZCharacter.h"
#include "LZHUD.h"
ALZGameMode::ALZGameMode(){ DefaultPawnClass=ALZCharacter::StaticClass(); HUDClass=ALZHUD::StaticClass(); }
