#include "LZBotCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"

ALZBotCharacter::ALZBotCharacter()
{
    AutoPossessAI=EAutoPossessAI::PlacedInWorldOrSpawn;
    GetCharacterMovement()->MaxWalkSpeed=300.f;
    GetCharacterMovement()->BrakingDecelerationWalking=900.f;
    GetCharacterMovement()->bUseRVOAvoidance=true;
    GetCharacterMovement()->AvoidanceConsiderationRadius=260.f;
    GetCharacterMovement()->AvoidanceWeight=0.65f;
}

void ALZBotCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if(IsEliminated())return;

    TagCooldown=FMath::Max(0.f,TagCooldown-DeltaSeconds);
    ALZCharacter* Player=Cast<ALZCharacter>(UGameplayStatics::GetPlayerPawn(this,0));
    if(!Player||Player->IsEliminated())return;

    FVector ToPlayer=Player->GetActorLocation()-GetActorLocation();
    ToPlayer.Z=0.f;
    const float Distance=ToPlayer.Size();

    if(Distance<=165.f)
    {
        GetCharacterMovement()->StopMovementImmediately();
        if(TagCooldown<=0.f)
        {
            Player->ReceiveZoneDamage(8.f);
            TagCooldown=1.35f;
        }
        return;
    }

    const FVector Desired=ToPlayer.GetSafeNormal();
    FVector MoveDirection=Desired;
    const FVector Start=GetActorLocation()+FVector(0,0,20.f);
    const FVector ForwardEnd=Start+Desired*260.f;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(LZBotAvoidance),false);
    Params.AddIgnoredActor(this);
    Params.AddIgnoredActor(Player);
    FHitResult Hit;

    if(GetWorld()->LineTraceSingleByChannel(Hit,Start,ForwardEnd,ECC_Visibility,Params))
    {
        const FVector Right=FVector::CrossProduct(FVector::UpVector,Desired).GetSafeNormal();
        const FVector LeftDir=(Desired-Right*0.9f).GetSafeNormal();
        const FVector RightDir=(Desired+Right*0.9f).GetSafeNormal();
        FHitResult LeftHit,RightHit;
        const bool bLeftBlocked=GetWorld()->LineTraceSingleByChannel(LeftHit,Start,Start+LeftDir*240.f,ECC_Visibility,Params);
        const bool bRightBlocked=GetWorld()->LineTraceSingleByChannel(RightHit,Start,Start+RightDir*240.f,ECC_Visibility,Params);
        if(!bLeftBlocked&&!bRightBlocked)
        {
            const float LeftDistance=FVector::DistSquared(LeftHit.Location,Start);
            const float RightDistance=FVector::DistSquared(RightHit.Location,Start);
            MoveDirection=LeftDistance>=RightDistance?LeftDir:RightDir;
        }
        else if(!bLeftBlocked) MoveDirection=LeftDir;
        else if(!bRightBlocked) MoveDirection=RightDir;
        else MoveDirection=FVector::CrossProduct(Desired,FVector::UpVector).GetSafeNormal();
    }

    TArray<AActor*> OtherBots;
    UGameplayStatics::GetAllActorsOfClass(this,ALZBotCharacter::StaticClass(),OtherBots);
    FVector Separation=FVector::ZeroVector;
    for(AActor* Other:OtherBots)
    {
        if(!Other||Other==this)continue;
        FVector Away=GetActorLocation()-Other->GetActorLocation();
        Away.Z=0.f;
        const float D=Away.Size();
        if(D>1.f&&D<190.f) Separation+=Away.GetSafeNormal()*(190.f-D)/190.f;
    }
    MoveDirection=(MoveDirection+Separation*0.85f).GetSafeNormal();
    AddMovementInput(MoveDirection,0.8f);
    if(!MoveDirection.IsNearlyZero())
    {
        const FRotator DesiredRotation=MoveDirection.Rotation();
        SetActorRotation(FMath::RInterpTo(GetActorRotation(),DesiredRotation,DeltaSeconds,5.f));
    }
}
