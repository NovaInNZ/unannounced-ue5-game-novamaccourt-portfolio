#pragma once

#include "CoreMinimal.h"
#include "ERPG_Action.h"
#include "ERPG_Action_PrimaryAttack.generated.h"

class UAnimMontage;

/**
 * Example melee / primary attack action.
 * Demonstrates extending UERPG_Action, using animation,
 * traces, and AttributeComponent-driven damage.
 */
UCLASS()
class UERPG_Action_PrimaryAttack : public UERPG_Action
{
    GENERATED_BODY()

public:
    UERPG_Action_PrimaryAttack();

protected:
    /** Distance of the attack trace from the instigator's eyes. */
    UPROPERTY(EditDefaultsOnly, Category="Attack")
    float AttackRange;

    /** Radius of the sphere trace used for hit detection. */
    UPROPERTY(EditDefaultsOnly, Category="Attack")
    float AttackRadius;

    /** Amount of damage to apply to each hit actor. */
    UPROPERTY(EditDefaultsOnly, Category="Attack")
    float DamageAmount;

    /** Optional animation montage played on the instigating character. */
    UPROPERTY(EditDefaultsOnly, Category="Attack")
    TObjectPtr<UAnimMontage> AttackMontage;

    /** Called shortly after StartAction to perform the actual hit detection. */
    UFUNCTION()
    void OnAttack_TimeElapsed(AActor* InstigatorActor);

public:
    virtual void StartAction_Implementation(AActor* Instigator) override;
};
