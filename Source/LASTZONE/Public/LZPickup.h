#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LZPickup.generated.h"
class USphereComponent;
class UStaticMeshComponent;
UCLASS()
class LASTZONE_API ALZPickup : public AActor
{
    GENERATED_BODY()
public:
    ALZPickup();
protected:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USphereComponent> Trigger;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Visual;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Pickup") float HealAmount = 30.f;
    UFUNCTION() void OnPickupOverlap(UPrimitiveComponent* Overlapped, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);
};