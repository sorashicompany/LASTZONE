#include "LZHUD.h"
#include "LZCharacter.h"
#include "LZBotCharacter.h"
#include "Engine/Canvas.h"
#include "Engine/Font.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
void ALZHUD::DrawHUD()
{
    Super::DrawHUD(); if(!Canvas||!GEngine)return;
    UFont* F=GEngine->GetLargeFont();
    FCanvasTextItem Title(FVector2D(32,28),FText::FromString(TEXT("LAST ZONE")),F,FLinearColor(0.1f,0.9f,0.85f)); Title.Scale=FVector2D(1.3f,1.3f); Canvas->DrawItem(Title);
    ALZCharacter* Player=Cast<ALZCharacter>(UGameplayStatics::GetPlayerCharacter(this,0));
    if(Player){ FString Health=FString::Printf(TEXT("ENERGY: %d / %d"),FMath::RoundToInt(Player->GetHealth()),FMath::RoundToInt(Player->GetMaxHealth())); FCanvasTextItem H(FVector2D(32,88),FText::FromString(Health),F,FLinearColor::White); Canvas->DrawItem(H); }
    TArray<AActor*> Bots; UGameplayStatics::GetAllActorsOfClass(GetWorld(),ALZBotCharacter::StaticClass(),Bots); int32 Alive=0; for(AActor* A:Bots)if(A&&!Cast<ALZBotCharacter>(A)->IsEliminated())++Alive;
    FCanvasTextItem Count(FVector2D(32,122),FText::FromString(FString::Printf(TEXT("RIVALS LEFT: %d"),Alive)),F,FLinearColor(1.f,.8f,.25f)); Canvas->DrawItem(Count);
    FCanvasTextItem Hints(FVector2D(32,Canvas->SizeY-56),FText::FromString(TEXT("WASD MOVE | SHIFT SPRINT | SPACE JUMP | V CAMERA | E TAG NEARBY RIVALS")),F,FLinearColor::White); Hints.Scale=FVector2D(.7f,.7f); Canvas->DrawItem(Hints);
}