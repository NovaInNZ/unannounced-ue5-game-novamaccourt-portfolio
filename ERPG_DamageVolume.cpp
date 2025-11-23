#include "ERPG_DamageVolume.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "ERPG_AttributeComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

AERPG_DamageVolume::AERPG_DamageVolume()
{
    PrimaryActorTick.bCanEverTick = false;

    BoxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
    RootComponent = BoxComp;

    BoxComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    BoxComp->SetCollisionResponseToAllChannels(ECR_Ignore);
    BoxComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    DamagePerSecond = 10.f;
    TickInterval = 0.5f;
}

void AERPG_DamageVolume::BeginPlay()
{
    Super::BeginPlay();

    BoxComp->OnComponentBeginOverlap.AddDynamic(this, &AERPG_DamageVolume::OnBoxBeginOverlap);
    BoxComp->OnComponentEndOverlap.AddDynamic(this, &AERPG_DamageVolume::OnBoxEndOverlap);

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().SetTimer(
            DamageTimerHandle,
            this,
            &AERPG_DamageVolume::ApplyDamageTick,
            TickInterval,
            true);
    }
}

void AERPG_DamageVolume::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComp,
                                           AActor* OtherActor,
                                           UPrimitiveComponent* OtherComp,
                                           int32 OtherBodyIndex,
                                           bool bFromSweep,
                                           const FHitResult& SweepResult)
{
    if (APawn* Pawn = Cast<APawn>(OtherActor))
    {
        OverlappingPawns.AddUnique(Pawn);
    }
}

void AERPG_DamageVolume::OnBoxEndOverlap(UPrimitiveComponent* OverlappedComp,
                                         AActor* OtherActor,
                                         UPrimitiveComponent* OtherComp,
                                         int32 OtherBodyIndex)
{
    if (APawn* Pawn = Cast<APawn>(OtherActor))
    {
        OverlappingPawns.Remove(Pawn);
    }
}

void AERPG_DamageVolume::ApplyDamageTick()
{
    if (OverlappingPawns.Num() == 0)
    {
        return;
    }

    const float DamageAmount = DamagePerSecond * TickInterval;

    for (int32 Index = OverlappingPawns.Num() - 1; Index >= 0; --Index)
    {
        TWeakObjectPtr<APawn>& PawnPtr = OverlappingPawns[Index];
        if (!PawnPtr.IsValid())
        {
            OverlappingPawns.RemoveAtSwap(Index);
            continue;
        }

        APawn* Pawn = PawnPtr.Get();
        if (UERPG_AttributeComponent* Attributes = UERPG_AttributeComponent::GetAttributes(Pawn))
        {
            Attributes->ApplyHealthChange(this, -DamageAmount);
        }
    }
}
