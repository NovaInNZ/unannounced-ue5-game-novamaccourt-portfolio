#include "ERPG_HealthPickup.h"
#include "ERPG_AttributeComponent.h"
#include "ERPG_LogChannels.h"

AERPG_HealthPickup::AERPG_HealthPickup()
{
    HealAmount = 25.f;
    InteractionText = FText::FromString(TEXT("Pick up health"));
}

void AERPG_HealthPickup::Interact_Implementation(APawn* InstigatorPawn)
{
    if (!InstigatorPawn)
    {
        return;
    }

    if (UERPG_AttributeComponent* Attributes = UERPG_AttributeComponent::GetAttributes(InstigatorPawn))
    {
        const bool bHealed = Attributes->ApplyHealthChange(InstigatorPawn, HealAmount);
        if (bHealed)
        {
            UE_LOG(LogERPG, Log, TEXT("%s picked up health from %s"),
                *GetNameSafe(InstigatorPawn), *GetName());

            Destroy();
        }
    }
}
