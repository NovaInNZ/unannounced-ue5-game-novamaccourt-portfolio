#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ERPG_Interactable.generated.h"

UINTERFACE(BlueprintType)
class UERPG_Interactable : public UInterface
{
    GENERATED_BODY()
};

/**
 * Interface for any actor the player can interact with (pickup, talk, use, etc.).
 */
class IERPG_Interactable
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
    void Interact(APawn* InstigatorPawn);

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
    FText GetInteractionText(APawn* InstigatorPawn) const;
};
