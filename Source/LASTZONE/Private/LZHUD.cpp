#include "LZHUD.h"
#include "Engine/Canvas.h"
#include "Engine/Font.h"
void ALZHUD::DrawHUD(){ Super::DrawHUD(); if(!Canvas||!GEngine)return; UFont* F=GEngine->GetLargeFont(); FCanvasTextItem T(FVector2D(32,28),FText::FromString(TEXT("LAST ZONE")),F,FLinearColor(0.1f,0.9f,0.85f)); T.Scale=FVector2D(1.3f,1.3f); Canvas->DrawItem(T); FCanvasTextItem H(FVector2D(32,Canvas->SizeY-56),FText::FromString(TEXT("WASD MOVE | SHIFT SPRINT | SPACE JUMP | V CAMERA")),F,FLinearColor::White); H.Scale=FVector2D(.7f,.7f); Canvas->DrawItem(H); }
