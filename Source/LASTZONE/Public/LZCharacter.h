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
    UFUNCTION(BlueprintCallable, Category="LASTZONE|Match") void ApplyHealing(float Amount);
    UFUNCTION(BlueprintCallable, Category="LASTZONE|Match") void ApplyShield(float Amount);
    float GetHealth() const { return Health; }
    float GetMaxHealth() const { return MaxHealth; }
    float GetShield() const { return Shield; }
    float GetMaxShield() const { return MaxShield; }
    float GetStamina() const { return Stamina; }
    float GetMaxStamina() const { return MaxStamina; }
    float GetSafeZoneRadius() const;
    bool IsEliminated() const { return bEliminated; }
protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float V);
    void MoveRight(float V);
    void SprintOn();
    void SprintOff();
    void CrouchOn();
    void CrouchOff();
    void Dodge();
    void CameraToggle();
    void TryTag();
    void TogglePause();
    void RestartMatch();
    UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> Boom;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Match") float MaxHealth = 100.f;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Match") float TagRange = 260.f;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Match") float MaxShield = 50.f;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Movement") float MaxStamina = 100.f;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Movement") float SprintDrainPerSecond = 24.f;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Movement") float StaminaRegenPerSecond = 18.f;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Combat") float TagCooldownSeconds = 0.8f;
    float Health = 100.f;
    float Shield = 0.f;
    float Stamina = 100.f;
    float TagCooldown = 0.f;
    float DodgeCooldown = 0.f;
    FVector LastMoveDirection = FVector::ForwardVector;
    bool bSprinting = false;
    bool bCrouchHeld = false;
    bool bFP = false;
    bool bEliminated = false;
};