#include "ERPG_Action_PrimaryAttack.h"
#include "ERPG_AttributeComponent.h"
#include "ERPG_LogChannels.h"

#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Engine/EngineTypes.h"

UERPG_Action_PrimaryAttack::UERPG_Action_PrimaryAttack()
{
    AttackRange = 200.f;
    AttackRadius = 50.f;
    DamageAmount = 20.f;

    // This ties into the character's "PrimaryAbility" binding.
    ActionName = FName(TEXT("PrimaryAbility"));
}

void UERPG_Action_PrimaryAttack::StartAction_Implementation(AActor* Instigator)
{
    Super::StartAction_Implementation(Instigator);

    if (ACharacter* Character = Cast<ACharacter>(Instigator))
    {
        if (AttackMontage)
        {
            Character->PlayAnimMontage(AttackMontage);
        }
    }

    // Defer the hit logic slightly to sync with the animation.
    if (UWorld* World = GetWorld())
    {
        FTimerDelegate Delegate;
        Delegate.BindUFunction(this, FName("OnAttack_TimeElapsed"), Instigator);

        // Using a small delay instead of "next tick" gives time for animation wind‑up if desired.
        World->GetTimerManager().SetTimerForNextTick(Delegate);
    }
}

void UERPG_Action_PrimaryAttack::OnAttack_TimeElapsed(AActor* InstigatorActor)
{
    if (!InstigatorActor)
    {
        StopAction(nullptr);
        return;
    }

    FVector EyeLocation;
    FRotator EyeRotation;
    InstigatorActor->GetActorEyesViewPoint(EyeLocation, EyeRotation);

    const FVector End = EyeLocation + EyeRotation.Vector() * AttackRange;

    TArray<AActor*> IgnoreActors;
    IgnoreActors.Add(InstigatorActor);

    TArray<FHitResult> Hits;

    const bool bHit = UKismetSystemLibrary::SphereTraceMulti(
        InstigatorActor,
        EyeLocation,
        End,
        AttackRadius,
        UEngineTypes::ConvertToTraceType(ECC_Visibility),
        false,
        IgnoreActors,
        EDrawDebugTrace::None,
        Hits,
        true
    );

    if (bHit)
    {
        for (const FHitResult& Hit : Hits)
        {
            if (AActor* HitActor = Hit.GetActor())
            {
                if (UERPG_AttributeComponent* Attributes = UERPG_AttributeComponent::GetAttributes(HitActor))
                {
                    Attributes->ApplyHealthChange(InstigatorActor, -DamageAmount);
                }
            }
        }
    }

    StopAction(InstigatorActor);
}
