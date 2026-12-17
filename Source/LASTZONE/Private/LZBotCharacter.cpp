#include "LZBotCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
ALZBotCharacter::ALZBotCharacter(){ AutoPossessAI=EAutoPossessAI::PlacedInWorldOrSpawn; GetCharacterMovement()->MaxWalkSpeed=300.f; }
void ALZBotCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if(IsEliminated())return;
    TagCooldown=FMath::Max(0.f,TagCooldown-DeltaSeconds);
    APawn* Player=UGameplayStatics::GetPlayerPawn(this,0);
    if(!Player)return;
    FVector ToPlayer=Player->GetActorLocation()-GetActorLocation(); ToPlayer.Z=0.f;
    const float Distance=ToPlayer.Size();
    if(Distance>150.f){ AddMovementInput(ToPlayer.GetSafeNormal(),0.75f); SetActorRotation(FMath::RInterpTo(GetActorRotation(),ToPlayer.Rotation(),DeltaSeconds,5.f)); }
    else if(TagCooldown<=0.f){ if(ALZCharacter* Target=Cast<ALZCharacter>(Player)) Target->ReceiveZoneDamage(8.f); TagCooldown=1.25f; }
}