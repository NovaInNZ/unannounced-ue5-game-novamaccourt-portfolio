#include "ERPG_InteractableActor.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "ERPG_LogChannels.h"

AERPG_InteractableActor::AERPG_InteractableActor()
{
    PrimaryActorTick.bCanEverTick = false;

    InteractionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionSphere"));
    RootComponent = InteractionSphere;
    InteractionSphere->SetSphereRadius(100.f);
    InteractionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    MeshComponent->SetupAttachment(RootComponent);
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    InteractionText = FText::FromString(TEXT("Interact"));
}

void AERPG_InteractableActor::Interact_Implementation(APawn* InstigatorPawn)
{
    UE_LOG(LogERPG, Log, TEXT("%s interacted with %s"),
        *GetNameSafe(InstigatorPawn), *GetName());

    // Base implementation is no-op. Subclasses (pickups, doors, etc.) override.
}

FText AERPG_InteractableActor::GetInteractionText_Implementation(APawn* InstigatorPawn) const
{
    return InteractionText;
}
