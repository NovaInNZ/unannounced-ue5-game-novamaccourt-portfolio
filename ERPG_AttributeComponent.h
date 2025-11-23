#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ERPG_AttributeComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(
    FOnAttributeChangedSignature,
    AActor*, InstigatorActor,
    class UERPG_AttributeComponent*, OwningComp,
    float, NewValue,
    float, Delta
);

/**
 * Simple attribute component for health & stamina.
 * Shows replication, Blueprint delegates, static helpers, and safe clamping.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UERPG_AttributeComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UERPG_AttributeComponent();

    UFUNCTION(BlueprintCallable, Category="Attributes")
    static UERPG_AttributeComponent* GetAttributes(AActor* FromActor);

    UFUNCTION(BlueprintCallable, Category="Attributes")
    static bool IsActorAlive(AActor* Actor);

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, ReplicatedUsing=OnRep_Health, Category="Attributes")
    float Health;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Attributes")
    float MaxHealth;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, ReplicatedUsing=OnRep_Stamina, Category="Attributes")
    float Stamina;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Attributes")
    float MaxStamina;

    UFUNCTION()
    void OnRep_Health(float OldHealth);

    UFUNCTION()
    void OnRep_Stamina(float OldStamina);

public:
    UPROPERTY(BlueprintAssignable, Category="Attributes")
    FOnAttributeChangedSignature OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category="Attributes")
    FOnAttributeChangedSignature OnStaminaChanged;

    UFUNCTION(BlueprintCallable, Category="Attributes")
    bool ApplyHealthChange(AActor* InstigatorActor, float Delta);

    UFUNCTION(BlueprintCallable, Category="Attributes")
    bool ApplyStaminaChange(AActor* InstigatorActor, float Delta);

    UFUNCTION(BlueprintPure, Category="Attributes")
    bool IsAlive() const { return Health > 0.0f; }

    UFUNCTION(BlueprintPure, Category="Attributes")
    float GetHealth() const { return Health; }

    UFUNCTION(BlueprintPure, Category="Attributes")
    float GetMaxHealth() const { return MaxHealth; }

    UFUNCTION(BlueprintPure, Category="Attributes")
    float GetStamina() const { return Stamina; }

    UFUNCTION(BlueprintPure, Category="Attributes")
    float GetMaxStamina() const { return MaxStamina; }

    // UObject
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
