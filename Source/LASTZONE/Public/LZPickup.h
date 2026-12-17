#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LZPickup.generated.h"
class USphereComponent;
class UStaticMeshComponent;
UENUM()
enum class ELZPickupType : uint8
{
    Healing,
    Shield
};
UCLASS()
class LASTZONE_API ALZPickup : public AActor
{
    GENERATED_BODY()
public:
    ALZPickup();
    void SetPickupType(ELZPickupType NewType) { PickupType=NewType; }
protected:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USphereComponent> Trigger;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Visual;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Pickup") float HealAmount = 30.f;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Pickup") float ShieldAmount = 25.f;
    UPROPERTY(EditDefaultsOnly, Category="LASTZONE|Pickup") ELZPickupType PickupType = ELZPickupType::Healing;
    UFUNCTION() void OnPickupOverlap(UPrimitiveComponent* Overlapped, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);
};