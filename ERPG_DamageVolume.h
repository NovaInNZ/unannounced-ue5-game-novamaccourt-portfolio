#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ERPG_DamageVolume.generated.h"

class UBoxComponent;

/**
 * A simple damage volume that applies damage over time
 * to any pawn overlapping its bounds.
 */
UCLASS()
class AERPG_DamageVolume : public AActor
{
    GENERATED_BODY()

public:
    AERPG_DamageVolume();

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Damage")
    UBoxComponent* BoxComp;

    /** Damage applied per second to overlapping pawns. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Damage")
    float DamagePerSecond;

    /** How often damage is applied while actors remain inside. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Damage")
    float TickInterval;

    /** Pawns currently inside the volume. */
    UPROPERTY()
    TArray<TWeakObjectPtr<APawn>> OverlappingPawns;

    FTimerHandle DamageTimerHandle;

    UFUNCTION()
    void OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComp,
                           AActor* OtherActor,
                           UPrimitiveComponent* OtherComp,
                           int32 OtherBodyIndex,
                           bool bFromSweep,
                           const FHitResult& SweepResult);

    UFUNCTION()
    void OnBoxEndOverlap(UPrimitiveComponent* OverlappedComp,
                         AActor* OtherActor,
                         UPrimitiveComponent* OtherComp,
                         int32 OtherBodyIndex);

    void ApplyDamageTick();

public:
    virtual void BeginPlay() override;
};
