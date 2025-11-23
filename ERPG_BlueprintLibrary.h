#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "ERPG_BlueprintLibrary.generated.h"

/**
 * Misc Blueprint helpers used by HUD / widgets / simple targeting.
 */
UCLASS()
class UERPG_BlueprintLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    /** 
     * Line trace from the screen centre (crosshair) into the world.
     * Returns whether anything was hit and fills OutHit.
     */
    UFUNCTION(BlueprintCallable, Category="ERPG|Trace", meta=(WorldContext="WorldContextObject"))
    static bool GetCrosshairHitResult(const UObject* WorldContextObject,
                                      APlayerController* PlayerController,
                                      float TraceDistance,
                                      FHitResult& OutHit);

    /** Formats "Current / Max" for attributes. */
    UFUNCTION(BlueprintPure, Category="ERPG|UI")
    static FText FormatAttributeValue(float Current, float Max);
};
