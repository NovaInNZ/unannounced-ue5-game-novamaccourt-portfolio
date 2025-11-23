#include "ERPG_AttributeComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"
#include "ERPG_LogChannels.h"

UERPG_AttributeComponent::UERPG_AttributeComponent()
{
    PrimaryComponentTick.bCanEverTick = false;

    MaxHealth = 100.f;
    Health = MaxHealth;

    MaxStamina = 100.f;
    Stamina = MaxStamina;

    SetIsReplicatedByDefault(true);
}

UERPG_AttributeComponent* UERPG_AttributeComponent::GetAttributes(AActor* FromActor)
{
    return FromActor ? FromActor->FindComponentByClass<UERPG_AttributeComponent>() : nullptr;
}

bool UERPG_AttributeComponent::IsActorAlive(AActor* Actor)
{
    if (UERPG_AttributeComponent* Attr = GetAttributes(Actor))
    {
        return Attr->IsAlive();
    }
    return false;
}

void UERPG_AttributeComponent::OnRep_Health(float OldHealth)
{
    const float Delta = Health - OldHealth;
    OnHealthChanged.Broadcast(nullptr, this, Health, Delta);
}

void UERPG_AttributeComponent::OnRep_Stamina(float OldStamina)
{
    const float Delta = Stamina - OldStamina;
    OnStaminaChanged.Broadcast(nullptr, this, Stamina, Delta);
}

bool UERPG_AttributeComponent::ApplyHealthChange(AActor* InstigatorActor, float Delta)
{
    if (Delta < 0.0f && !GetOwner()->CanBeDamaged())
    {
        return false;
    }

    const float OldHealth = Health;
    Health = FMath::Clamp(Health + Delta, 0.0f, MaxHealth);
    const float ActualDelta = Health - OldHealth;

    if (!FMath::IsNearlyZero(ActualDelta))
    {
        UE_LOG(LogERPGCombat, Log, TEXT("Health changed on %s: %f -> %f"),
            *GetOwner()->GetName(), OldHealth, Health);

        OnHealthChanged.Broadcast(InstigatorActor, this, Health, ActualDelta);
    }

    return !FMath::IsNearlyZero(ActualDelta);
}

bool UERPG_AttributeComponent::ApplyStaminaChange(AActor* InstigatorActor, float Delta)
{
    const float OldStamina = Stamina;
    Stamina = FMath::Clamp(Stamina + Delta, 0.0f, MaxStamina);
    const float ActualDelta = Stamina - OldStamina;

    if (!FMath::IsNearlyZero(ActualDelta))
    {
        OnStaminaChanged.Broadcast(InstigatorActor, this, Stamina, ActualDelta);
    }

    return !FMath::IsNearlyZero(ActualDelta);
}

void UERPG_AttributeComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME_CONDITION(UERPG_AttributeComponent, Health, COND_OwnerOnly);
    DOREPLIFETIME_CONDITION(UERPG_AttributeComponent, Stamina, COND_OwnerOnly);
}
