#include "ERPG_ActionComponent.h"
#include "ERPG_Action.h"
#include "ERPG_LogChannels.h"

UERPG_ActionComponent::UERPG_ActionComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UERPG_ActionComponent::BeginPlay()
{
    Super::BeginPlay();

    for (const TSubclassOf<UERPG_Action>& ActionClass : DefaultActions)
    {
        if (!ActionClass)
        {
            continue;
        }

        UERPG_Action* NewAction = NewObject<UERPG_Action>(this, ActionClass);
        if (ensure(NewAction))
        {
            NewAction->Initialize(this);
            Actions.Add(NewAction);
        }
    }
}

void UERPG_ActionComponent::StartActionByName(AActor* Instigator, FName ActionName)
{
    for (UERPG_Action* Action : Actions)
    {
        if (Action && Action->GetActionName() == ActionName)
        {
            if (!Action->CanStart(Instigator))
            {
                continue;
            }

            Action->StartAction(Instigator);
            return;
        }
    }

    UE_LOG(LogERPGAbility, Warning,
        TEXT("StartActionByName: No action found named %s on %s"),
        *ActionName.ToString(), *GetOwner()->GetName());
}

void UERPG_ActionComponent::StopActionByName(AActor* Instigator, FName ActionName)
{
    for (UERPG_Action* Action : Actions)
    {
        if (Action && Action->GetActionName() == ActionName && Action->IsRunning())
        {
            Action->StopAction(Instigator);
            return;
        }
    }
}

bool UERPG_ActionComponent::IsActionRunning(FName ActionName) const
{
    for (const UERPG_Action* Action : Actions)
    {
        if (Action && Action->GetActionName() == ActionName && Action->IsRunning())
        {
            return true;
        }
    }
    return false;
}
