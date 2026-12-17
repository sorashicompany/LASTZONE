#pragma once
#include "CoreMinimal.h"
#include "LZCharacter.h"
#include "LZBotCharacter.generated.h"
UCLASS()
class LASTZONE_API ALZBotCharacter : public ALZCharacter
{
    GENERATED_BODY()
public:
    ALZBotCharacter();
    virtual void Tick(float DeltaSeconds) override;
protected:
    float TagCooldown = 0.f;
};