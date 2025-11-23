#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "ERPG_ActionComponent.generated.h"

class UERPG_Action;

/**
 * Owns a set of actions, manages their lifecycle, and exposes a tag container
 * that other systems can query.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UERPG_ActionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UERPG_ActionComponent();

    // Actions to auto-instantiate on BeginPlay
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Actions")
    TArray<TSubclassOf<UERPG_Action>> DefaultActions;

    // Instanced actions
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Actions")
    TArray<UERPG_Action*> Actions;

    // Tags currently active on this actor
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Tags")
    FGameplayTagContainer ActiveGameplayTags;

    UFUNCTION(BlueprintCallable, Category="Actions")
    void StartActionByName(AActor* Instigator, FName ActionName);

    UFUNCTION(BlueprintCallable, Category="Actions")
    void StopActionByName(AActor* Instigator, FName ActionName);

    UFUNCTION(BlueprintPure, Category="Actions")
    bool IsActionRunning(FName ActionName) const;

protected:
    virtual void BeginPlay() override;
};
