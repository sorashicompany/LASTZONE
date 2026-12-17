#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "LZGameMode.generated.h"
UCLASS()
class LASTZONE_API ALZGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ALZGameMode();
    virtual void BeginPlay() override;
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
protected:
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Match") int32 BotCount = 6;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Match") float ArenaHalfSize = 2400.f;
    void BuildArena();
    void SpawnBots();
    void SpawnPickups();
};