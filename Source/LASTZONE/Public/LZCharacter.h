#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "LZCharacter.generated.h"
class USpringArmComponent;
class UCameraComponent;
UCLASS()
class LASTZONE_API ALZCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    ALZCharacter();
    virtual void Tick(float DeltaSeconds) override;
    UFUNCTION(BlueprintCallable, Category="LASTZONE|Match") void ReceiveZoneDamage(float Amount);
    UFUNCTION(BlueprintCallable, Category="LASTZONE|Match") void ApplyTagHit(float Amount);
    float GetHealth() const { return Health; }
    float GetMaxHealth() const { return MaxHealth; }
    float GetSafeZoneRadius() const;
    bool IsEliminated() const { return bEliminated; }
protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float V);
    void MoveRight(float V);
    void SprintOn();
    void SprintOff();
    void CameraToggle();
    void TryTag();
    void TogglePause();
    void RestartMatch();
    UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> Boom;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Match") float MaxHealth = 100.f;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Match") float TagRange = 260.f;
    float Health = 100.f;
    bool bFP = false;
    bool bEliminated = false;
};