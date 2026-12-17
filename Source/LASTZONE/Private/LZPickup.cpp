#include "LZPickup.h"
#include "LZCharacter.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
ALZPickup::ALZPickup()
{
    PrimaryActorTick.bCanEverTick=false;
    Trigger=CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
    SetRootComponent(Trigger); Trigger->SetSphereRadius(105.f); Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    Trigger->OnComponentBeginOverlap.AddDynamic(this,&ALZPickup::OnPickupOverlap);
    Visual=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Visual")); Visual->SetupAttachment(Trigger);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if(MeshAsset.Succeeded()) Visual->SetStaticMesh(MeshAsset.Object);
    Visual->SetRelativeScale3D(FVector(.42f)); Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
void ALZPickup::OnPickupOverlap(UPrimitiveComponent*,AActor* OtherActor,UPrimitiveComponent*,int32,bool,const FHitResult&)
{
    ALZCharacter* Character=Cast<ALZCharacter>(OtherActor);
    if(!Character||!Character->IsPlayerControlled()||Character->IsEliminated())return;
    if(PickupType==ELZPickupType::Healing)
    {
        if(Character->GetHealth()>=Character->GetMaxHealth())return;
        Character->ApplyHealing(HealAmount);
    }
    else
    {
        if(Character->GetShield()>=Character->GetMaxShield())return;
        Character->ApplyShield(ShieldAmount);
    }
    Destroy();
}