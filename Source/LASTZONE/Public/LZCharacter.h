#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "LZCharacter.generated.h"
class USpringArmComponent; class UCameraComponent;
UCLASS() class LASTZONE_API ALZCharacter : public ACharacter { GENERATED_BODY() public: ALZCharacter(); protected: virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override; void MoveForward(float V); void MoveRight(float V); void SprintOn(); void SprintOff(); void CameraToggle(); UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> Boom; UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera; bool bFP=false; };
