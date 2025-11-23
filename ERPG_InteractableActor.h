#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ERPG_Interactable.h"
#include "ERPG_InteractableActor.generated.h"

class USphereComponent;
class UStaticMeshComponent;

/**
 * Simple base class for world objects that can be interacted with.
 * Demonstrates interfaces, collision setup, and clean override points.
 */
UCLASS(Abstract)
class AERPG_InteractableActor : public AActor, public IERPG_Interactable
{
    GENERATED_BODY()

public:
    AERPG_InteractableActor();

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Interaction")
    FText InteractionText;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Interaction")
    USphereComponent* InteractionSphere;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Interaction")
    UStaticMeshComponent* MeshComponent;

public:
    virtual void Interact_Implementation(APawn* InstigatorPawn) override;

    virtual FText GetInteractionText_Implementation(APawn* InstigatorPawn) const override;
};
