#include "ERPG_BlueprintLibrary.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/EngineTypes.h"
#include "DrawDebugHelpers.h"

bool UERPG_BlueprintLibrary::GetCrosshairHitResult(const UObject* WorldContextObject,
                                                   APlayerController* PlayerController,
                                                   float TraceDistance,
                                                   FHitResult& OutHit)
{
    if (!WorldContextObject || !PlayerController || !GEngine || !GEngine->GameViewport)
    {
        return false;
    }

    FVector WorldLocation;
    FVector WorldDirection;

    const FVector2D ViewportSize = FVector2D(GEngine->GameViewport->Viewport->GetSizeXY());
    const FVector2D ScreenPos(ViewportSize.X * 0.5f, ViewportSize.Y * 0.5f);

    if (!UGameplayStatics::DeprojectScreenToWorld(PlayerController, ScreenPos, WorldLocation, WorldDirection))
    {
        return false;
    }

    const FVector End = WorldLocation + WorldDirection * TraceDistance;

    FCollisionQueryParams Params(SCENE_QUERY_STAT(CrosshairTrace), false);
    Params.AddIgnoredActor(PlayerController->GetPawn());

    UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject);
    const bool bHit = World->LineTraceSingleByChannel(OutHit, WorldLocation, End, ECC_Visibility, Params);

#if WITH_EDITOR
    DrawDebugLine(World, WorldLocation, End,
        bHit ? FColor::Green : FColor::Red,
        false, 1.0f, 0, 1.0f);
#endif

    return bHit;
}

FText UERPG_BlueprintLibrary::FormatAttributeValue(float Current, float Max)
{
    FNumberFormattingOptions Options;
    Options.SetMaximumFractionalDigits(0);
    Options.SetMinimumFractionalDigits(0);

    const FText CurrentText = FText::AsNumber(Current, &Options);
    const FText MaxText = FText::AsNumber(Max, &Options);

    FFormatNamedArguments Args;
    Args.Add(TEXT("Current"), CurrentText);
    Args.Add(TEXT("Max"), MaxText);

    return FText::Format(
        NSLOCTEXT("ERPG", "AttributeFormat", "{Current} / {Max}"),
        Args);
}
