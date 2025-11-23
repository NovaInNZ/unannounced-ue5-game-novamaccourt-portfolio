#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GameplayTagContainer.h"
#include "ERPG_Action.generated.h"

class UERPG_ActionComponent;

/**
 * A single gameplay "action" or ability (dash, primary attack, etc.).
 * Designed to be data-driven and instanced per-owner.
 */
UCLASS(BlueprintType, Blueprintable, EditInlineNew, DefaultToInstanced)
class UERPG_Action : public UObject
{
    GENERATED_BODY()

public:
    UERPG_Action();

protected:
    // Cosmetic/lookup name
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Action")
    FName ActionName;

    // Tags added while this action is running
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Action")
    FGameplayTagContainer GrantsTags;

    // Tags that block this action from starting
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Action")
    FGameplayTagContainer BlockedTags;

    UPROPERTY()
    UERPG_ActionComponent* OwningComponent;

    bool bIsRunning;

public:
    void Initialize(UERPG_ActionComponent* NewOwner);

    UFUNCTION(BlueprintCallable, Category="Action")
    bool CanStart(AActor* Instigator) const;

    UFUNCTION(BlueprintNativeEvent, Category="Action")
    void StartAction(AActor* Instigator);

    UFUNCTION(BlueprintNativeEvent, Category="Action")
    void StopAction(AActor* Instigator);

    bool IsRunning() const { return bIsRunning; }

    FName GetActionName() const { return ActionName; }

    const FGameplayTagContainer& GetGrantsTags() const { return GrantsTags; }
    const FGameplayTagContainer& GetBlockedTags() const { return BlockedTags; }

    virtual UWorld* GetWorld() const override;
};
