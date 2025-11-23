#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "ERPG_AIController.generated.h"

class UBehaviorTree;
class UAIPerceptionComponent;

/**
 * Thin AI controller that wires Perception into a blackboard-driven behaviour tree.
 */
UCLASS()
class AERPG_AIController : public AAIController
{
    GENERATED_BODY()

public:
    AERPG_AIController();

protected:
    UPROPERTY(EditDefaultsOnly, Category="AI")
    TObjectPtr<UBehaviorTree> BehaviorTreeAsset;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="AI")
    UAIPerceptionComponent* PerceptionComp;

    UFUNCTION()
    void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

    virtual void OnPossess(APawn* InPawn) override;
};
