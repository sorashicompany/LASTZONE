#include "LZGameMode.h"
#include "LZCharacter.h"
#include "LZBotCharacter.h"
#include "LZPickup.h"
#include "LZHUD.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/Controller.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"
ALZGameMode::ALZGameMode(){ DefaultPawnClass=ALZCharacter::StaticClass(); HUDClass=ALZHUD::StaticClass(); }
void ALZGameMode::BeginPlay(){ Super::BeginPlay(); BuildArena(); SpawnBots(); SpawnPickups(); }
void ALZGameMode::BuildArena()
{
    UStaticMesh* Cube=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube"));
    if(!Cube)return;
    auto MakeBlock=[this,Cube](FVector Location,FVector Scale)
    {
        AActor* Block=GetWorld()->SpawnActor<AActor>(AActor::StaticClass(),Location,FRotator::ZeroRotator);
        if(!Block)return;
        UStaticMeshComponent* Mesh=NewObject<UStaticMeshComponent>(Block,TEXT("ArenaMesh"));
        Block->SetRootComponent(Mesh); Mesh->SetStaticMesh(Cube); Mesh->SetWorldScale3D(Scale); Mesh->SetCollisionProfileName(TEXT("BlockAll")); Mesh->RegisterComponent();
    };
    MakeBlock(FVector(0,0,-60),FVector(48,48,1));
    MakeBlock(FVector(0,ArenaHalfSize,260),FVector(48,1,3));
    MakeBlock(FVector(0,-ArenaHalfSize,260),FVector(48,1,3));
    MakeBlock(FVector(ArenaHalfSize,0,260),FVector(1,48,3));
    MakeBlock(FVector(-ArenaHalfSize,0,260),FVector(1,48,3));
    for(int32 I=0;I<12;++I){ const float A=I*PI/6.f; MakeBlock(FVector(FMath::Cos(A)*1050.f,FMath::Sin(A)*1050.f,70),FVector(2.2f,2.2f,1.8f)); }
}
void ALZGameMode::SpawnBots()
{
    for(int32 I=0;I<BotCount;++I){ const float A=2.f*PI*I/BotCount; const FVector P(FMath::Cos(A)*1450.f,FMath::Sin(A)*1450.f,120.f); GetWorld()->SpawnActor<ALZBotCharacter>(ALZBotCharacter::StaticClass(),P,FRotator(0,FMath::RadiansToDegrees(A)+180.f,0)); }
}
void ALZGameMode::SpawnPickups()
{
    for(int32 I=0;I<8;++I){ const float A=2.f*PI*I/8.f+PI/8.f; const FVector P(FMath::Cos(A)*720.f,FMath::Sin(A)*720.f,55.f); if(ALZPickup* Pickup=GetWorld()->SpawnActor<ALZPickup>(ALZPickup::StaticClass(),P,FRotator::ZeroRotator)) Pickup->SetPickupType(I%2==0?ELZPickupType::Healing:ELZPickupType::Shield); }
}
AActor* ALZGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
    TArray<AActor*> Starts;
    UGameplayStatics::GetAllActorsOfClass(this,APlayerStart::StaticClass(),Starts);
    if(Starts.Num()>0)return Starts[0];
    return GetWorld()->SpawnActor<APlayerStart>(APlayerStart::StaticClass(),FVector(0,0,160),FRotator::ZeroRotator);
}