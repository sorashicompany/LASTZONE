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
    if(Player)
    {
        auto DrawLine=[this,F](float Y,const FString& S,const FLinearColor& C){ FCanvasTextItem Item(FVector2D(32,Y),FText::FromString(S),F,C); Canvas->DrawItem(Item); };
        DrawLine(88,FString::Printf(TEXT("ENERGY: %d / %d"),FMath::RoundToInt(Player->GetHealth()),FMath::RoundToInt(Player->GetMaxHealth())),FLinearColor::White);
        DrawLine(122,FString::Printf(TEXT("SHIELD: %d / %d"),FMath::RoundToInt(Player->GetShield()),FMath::RoundToInt(Player->GetMaxShield())),FLinearColor(0.35f,.7f,1.f));
        DrawLine(156,FString::Printf(TEXT("STAMINA: %d / %d"),FMath::RoundToInt(Player->GetStamina()),FMath::RoundToInt(Player->GetMaxStamina())),FLinearColor(0.3f,.8f,1.f));
        DrawLine(190,FString::Printf(TEXT("SAFE AREA RADIUS: %d"),FMath::RoundToInt(Player->GetSafeZoneRadius())),FLinearColor(0.2f,.85f,.8f));
    }
    TArray<AActor*> Bots; UGameplayStatics::GetAllActorsOfClass(GetWorld(),ALZBotCharacter::StaticClass(),Bots); int32 Alive=0; for(AActor* A:Bots)if(A&&!Cast<ALZBotCharacter>(A)->IsEliminated())++Alive;
    FCanvasTextItem Count(FVector2D(32,224),FText::FromString(FString::Printf(TEXT("RIVALS LEFT: %d"),Alive)),F,FLinearColor(1.f,.8f,.25f)); Canvas->DrawItem(Count);
    if(Player&&Player->IsEliminated()){ FCanvasTextItem End(FVector2D(Canvas->SizeX*.42f,Canvas->SizeY*.45f),FText::FromString(TEXT("MATCH OVER - PRESS R TO RESTART")),F,FLinearColor::Red); Canvas->DrawItem(End); }
    else if(Alive==0){ FCanvasTextItem Win(FVector2D(Canvas->SizeX*.42f,Canvas->SizeY*.45f),FText::FromString(TEXT("AREA CLEARED - YOU WIN")),F,FLinearColor::Green); Canvas->DrawItem(Win); }
    if(GetWorld()&&GetWorld()->IsPaused())
    {
        FCanvasTextItem Pause(FVector2D(Canvas->SizeX*.43f,Canvas->SizeY*.40f),FText::FromString(TEXT("PAUSED")),F,FLinearColor(0.1f,.9f,.85f)); Pause.Scale=FVector2D(1.8f,1.8f); Canvas->DrawItem(Pause);
        FCanvasTextItem PauseHint(FVector2D(Canvas->SizeX*.35f,Canvas->SizeY*.50f),FText::FromString(TEXT("ESC - RESUME     R - RESTART MATCH")),F,FLinearColor::White); Canvas->DrawItem(PauseHint);
    }
    FCanvasTextItem Hints(FVector2D(32,Canvas->SizeY-56),FText::FromString(TEXT("WASD MOVE | SHIFT SPRINT | CTRL CROUCH | Q DODGE | SPACE JUMP | V CAMERA | E TAG | GREEN ORBS HEAL | BLUE ORBS RESTORE SHIELD")),F,FLinearColor::White); Hints.Scale=FVector2D(.7f,.7f); Canvas->DrawItem(Hints);
}