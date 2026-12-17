#include "LZCharacter.h"
#include "LZBotCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/PlayerController.h"
ALZCharacter::ALZCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    Boom=CreateDefaultSubobject<USpringArmComponent>(TEXT("Boom"));
    Boom->SetupAttachment(RootComponent); Boom->TargetArmLength=320.f; Boom->bUsePawnControlRotation=true;
    Camera=CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(Boom); Camera->bUsePawnControlRotation=false;
    GetCharacterMovement()->bOrientRotationToMovement=true;
    GetCharacterMovement()->MaxWalkSpeed=450.f;
    GetCharacterMovement()->MaxWalkSpeedCrouched=220.f;
    GetCharacterMovement()->MaxAcceleration=2048.f;
    GetCharacterMovement()->BrakingDecelerationWalking=1600.f;
    GetCharacterMovement()->GroundFriction=8.f;
    GetCharacterMovement()->AirControl=0.35f;
    GetCharacterMovement()->JumpZVelocity=620.f;
    GetCharacterMovement()->bCanCrouch=true;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> BodyMeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> HeadMeshAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    UStaticMeshComponent* BodyVisual=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyVisual"));
    BodyVisual->SetupAttachment(RootComponent);
    if(BodyMeshAsset.Succeeded()) BodyVisual->SetStaticMesh(BodyMeshAsset.Object);
    BodyVisual->SetRelativeLocation(FVector(0,0,28)); BodyVisual->SetRelativeScale3D(FVector(.42f,.34f,.68f));
    BodyVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    UStaticMeshComponent* HeadVisual=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadVisual"));
    HeadVisual->SetupAttachment(RootComponent);
    if(HeadMeshAsset.Succeeded()) HeadVisual->SetStaticMesh(HeadMeshAsset.Object);
    HeadVisual->SetRelativeLocation(FVector(0,0,83)); HeadVisual->SetRelativeScale3D(FVector(.28f));
    HeadVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
void ALZCharacter::BeginPlay(){ Super::BeginPlay(); Health=MaxHealth; Stamina=MaxStamina; Camera->SetFieldOfView(90.f); }
float ALZCharacter::GetSafeZoneRadius() const
{
    const float Elapsed=GetWorld()?GetWorld()->GetTimeSeconds():0.f;
    return FMath::Lerp(2300.f,450.f,FMath::Clamp((Elapsed-15.f)/180.f,0.f,1.f));
}
void ALZCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if(Camera) Camera->SetFieldOfView(FMath::FInterpTo(Camera->FieldOfView,(bSprinting?98.f:90.f),DeltaSeconds,5.f));
    if(bEliminated)return;
    TagCooldown=FMath::Max(0.f,TagCooldown-DeltaSeconds);
    DodgeCooldown=FMath::Max(0.f,DodgeCooldown-DeltaSeconds);
    if(bSprinting && Stamina>0.f)
    {
        Stamina=FMath::Max(0.f,Stamina-SprintDrainPerSecond*DeltaSeconds);
        if(Stamina<=0.f) SprintOff();
    }
    else if(!bSprinting) Stamina=FMath::Min(MaxStamina,StaminaRegenPerSecond*DeltaSeconds+Stamina);
    const FVector P=GetActorLocation();
    if(FVector2D(P.X,P.Y).Size()>GetSafeZoneRadius()) ReceiveZoneDamage(5.f*DeltaSeconds);
}
void ALZCharacter::SetupPlayerInputComponent(UInputComponent* I)
{
    Super::SetupPlayerInputComponent(I);
    I->BindAxis("MoveForward",this,&ALZCharacter::MoveForward); I->BindAxis("MoveRight",this,&ALZCharacter::MoveRight);
    I->BindAxis("Turn",this,&APawn::AddControllerYawInput); I->BindAxis("LookUp",this,&APawn::AddControllerPitchInput);
    I->BindAction("Jump",IE_Pressed,this,&ACharacter::Jump); I->BindAction("Jump",IE_Released,this,&ACharacter::StopJumping);
    I->BindAction("Sprint",IE_Pressed,this,&ALZCharacter::SprintOn); I->BindAction("Sprint",IE_Released,this,&ALZCharacter::SprintOff);
    I->BindAction("Crouch",IE_Pressed,this,&ALZCharacter::CrouchOn);
    I->BindAction("Crouch",IE_Released,this,&ALZCharacter::CrouchOff);
    I->BindAction("Dodge",IE_Pressed,this,&ALZCharacter::Dodge);
    I->BindAction("CameraToggle",IE_Pressed,this,&ALZCharacter::CameraToggle);
    I->BindAction("Tag",IE_Pressed,this,&ALZCharacter::TryTag);
    FInputActionBinding& PauseBinding=I->BindAction("Pause",IE_Pressed,this,&ALZCharacter::TogglePause); PauseBinding.bExecuteWhenPaused=true;
    FInputActionBinding& RestartBinding=I->BindAction("Restart",IE_Pressed,this,&ALZCharacter::RestartMatch); RestartBinding.bExecuteWhenPaused=true;
}
void ALZCharacter::MoveForward(float V){ if(!bEliminated&&Controller&&FMath::Abs(V)>KINDA_SMALL_NUMBER){ const FVector Dir=FRotationMatrix(FRotator(0,Controller->GetControlRotation().Yaw,0)).GetUnitAxis(EAxis::X); LastMoveDirection=(Dir*V).GetSafeNormal(); AddMovementInput(Dir,V); } }
void ALZCharacter::MoveRight(float V){ if(!bEliminated&&Controller&&FMath::Abs(V)>KINDA_SMALL_NUMBER){ const FVector Dir=FRotationMatrix(FRotator(0,Controller->GetControlRotation().Yaw,0)).GetUnitAxis(EAxis::Y); LastMoveDirection=(Dir*V).GetSafeNormal(); AddMovementInput(Dir,V); } }
void ALZCharacter::SprintOn(){ if(!bEliminated&&Stamina>1.f&&!bCrouchHeld){bSprinting=true;GetCharacterMovement()->MaxWalkSpeed=700.f;} }
void ALZCharacter::SprintOff(){bSprinting=false;GetCharacterMovement()->MaxWalkSpeed=450.f;}
void ALZCharacter::CrouchOn(){ if(bEliminated)return; bCrouchHeld=true; SprintOff(); Crouch(); }
void ALZCharacter::CrouchOff(){ bCrouchHeld=false; UnCrouch(); }
void ALZCharacter::Dodge(){
    if(bEliminated||DodgeCooldown>0.f||Stamina<20.f||GetCharacterMovement()->IsFalling())return;
    FVector Direction=LastMoveDirection;
    if(Direction.IsNearlyZero()&&Controller) Direction=FRotationMatrix(FRotator(0,Controller->GetControlRotation().Yaw,0)).GetUnitAxis(EAxis::X);
    if(Direction.IsNearlyZero())return;
    SprintOff();
    Stamina=FMath::Max(0.f,Stamina-20.f);
    DodgeCooldown=1.2f;
    LaunchCharacter(Direction*850.f+FVector(0,0,70.f),true,true);
}
void ALZCharacter::CameraToggle(){bFP=!bFP; Boom->TargetArmLength=bFP?0.f:320.f; Camera->SetRelativeLocation(bFP?FVector(0,0,12):FVector::ZeroVector);}
void ALZCharacter::ReceiveZoneDamage(float Amount){ if(bEliminated||Amount<=0.f)return; const float Absorbed=FMath::Min(Shield,Amount); Shield-=Absorbed; Amount-=Absorbed; Health=FMath::Max(0.f,Health-Amount); if(Health<=0.f){bEliminated=true; SprintOff(); GetCharacterMovement()->DisableMovement();}}
void ALZCharacter::ApplyTagHit(float Amount){ if(bEliminated||Amount<=0.f)return; ReceiveZoneDamage(Amount); }
void ALZCharacter::ApplyHealing(float Amount){ if(!bEliminated&&Amount>0.f) Health=FMath::Min(MaxHealth,Health+Amount); }
void ALZCharacter::ApplyShield(float Amount){ if(!bEliminated&&Amount>0.f) Shield=FMath::Min(MaxShield,Shield+Amount); }
void ALZCharacter::TryTag()
{
    if(bEliminated||TagCooldown>0.f)return;
    TagCooldown=TagCooldownSeconds;
    TArray<AActor*> Bots; UGameplayStatics::GetAllActorsOfClass(GetWorld(),ALZBotCharacter::StaticClass(),Bots);
    ALZBotCharacter* Closest=nullptr; float Best=TagRange;
    for(AActor* A:Bots){ auto* Bot=Cast<ALZBotCharacter>(A); if(!Bot||Bot->IsEliminated())continue; const float D=FVector::Dist(GetActorLocation(),Bot->GetActorLocation()); if(D<Best){Best=D;Closest=Bot;} }
    if(Closest) Closest->ApplyTagHit(50.f);
}
void ALZCharacter::TogglePause()
{
    if(!GetWorld())return;
    APlayerController* PC=Cast<APlayerController>(Controller);
    if(!PC)return;
    const bool bPause=!UGameplayStatics::IsGamePaused(this);
    UGameplayStatics::SetGamePaused(this,bPause);
    PC->SetShowMouseCursor(bPause);
}
void ALZCharacter::RestartMatch(){ if(GetWorld()) UGameplayStatics::OpenLevel(this,FName(*GetWorld()->GetName())); }