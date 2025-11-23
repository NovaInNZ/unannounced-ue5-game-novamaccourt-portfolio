#pragma once

#include "CoreMinimal.h"
#include "ERPG_InteractableActor.h"
#include "ERPG_HealthPickup.generated.h"

/**
 * Simple pickup that restores health to the interacting pawn.
 * Extends AERPG_InteractableActor and uses AttributeComponent.
 */
UCLASS()
class AERPG_HealthPickup : public AERPG_InteractableActor
{
    GENERATED_BODY()

public:
    AERPG_HealthPickup();

protected:
    /** How much health this pickup restores. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Pickup")
    float HealAmount;

public:
    virtual void Interact_Implementation(APawn* InstigatorPawn) override;
};
