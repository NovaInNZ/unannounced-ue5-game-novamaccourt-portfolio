#include "ERPG_Action.h"
#include "ERPG_ActionComponent.h"
#include "ERPG_LogChannels.h"
#include "GameFramework/Actor.h"

UERPG_Action::UERPG_Action()
{
    ActionName = NAME_None;
    bIsRunning = false;
}

void UERPG_Action::Initialize(UERPG_ActionComponent* NewOwner)
{
    OwningComponent = NewOwner;
}

bool UERPG_Action::CanStart(AActor* Instigator) const
{
    if (bIsRunning || !OwningComponent)
    {
        return false;
    }

    // Blocked if owner has any tags that collide with our BlockedTags
    if (OwningComponent->ActiveGameplayTags.HasAny(BlockedTags))
    {
        return false;
    }

    return true;
}

void UERPG_Action::StartAction_Implementation(AActor* Instigator)
{
    UE_LOG(LogERPGAbility, Log, TEXT("StartAction: %s on %s"),
        *ActionName.ToString(), *GetNameSafe(Instigator));

    bIsRunning = true;

    if (OwningComponent)
    {
        OwningComponent->ActiveGameplayTags.AppendTags(GrantsTags);
    }
}

void UERPG_Action::StopAction_Implementation(AActor* Instigator)
{
    UE_LOG(LogERPGAbility, Log, TEXT("StopAction: %s on %s"),
        *ActionName.ToString(), *GetNameSafe(Instigator));

    bIsRunning = false;

    if (OwningComponent)
    {
        OwningComponent->ActiveGameplayTags.RemoveTags(GrantsTags);
    }
}

UWorld* UERPG_Action::GetWorld() const
{
    if (const UObject* Outer = GetOuter())
    {
        return Outer->GetWorld();
    }
    return nullptr;
}
