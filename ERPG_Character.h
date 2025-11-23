#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ERPG_Character.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UERPG_AttributeComponent;
class UERPG_ActionComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

/**
 * Example third-person character composed from attribute, action, and interaction systems.
 */
UCLASS()
class AERPG_Character : public ACharacter
{
    GENERATED_BODY()

public:
    AERPG_Character();

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    USpringArmComponent* SpringArmComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    UCameraComponent* CameraComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    UERPG_AttributeComponent* AttributeComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    UERPG_ActionComponent* ActionComp;

    // Enhanced Input assets (assigned in BP)
    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputMappingContext> InputMapping;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputAction> LookAction;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputAction> InteractAction;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputAction> PrimaryAbilityAction;

    UFUNCTION()
    void OnHealthChanged(AActor* InstigatorActor, UERPG_AttributeComponent* OwningComp, float NewHealth, float Delta);

    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void Interact();
    void UsePrimaryAbility();

    void TryInteractLineTrace();

public:
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintPure, Category="Character")
    UERPG_AttributeComponent* GetAttributeComponent() const { return AttributeComp; }

    UFUNCTION(BlueprintPure, Category="Character")
    UERPG_ActionComponent* GetActionComponent() const { return ActionComp; }
};
