#include "ERPG_Character.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ERPG_AttributeComponent.h"
#include "ERPG_ActionComponent.h"
#include "ERPG_Interactable.h"
#include "ERPG_LogChannels.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"

#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"

AERPG_Character::AERPG_Character()
{
    PrimaryActorTick.bCanEverTick = true;

    SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArmComp->SetupAttachment(RootComponent);
    SpringArmComp->bUsePawnControlRotation = true;

    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    CameraComp->SetupAttachment(SpringArmComp);

    AttributeComp = CreateDefaultSubobject<UERPG_AttributeComponent>(TEXT("Attributes"));
    ActionComp = CreateDefaultSubobject<UERPG_ActionComponent>(TEXT("Actions"));

    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
}

void AERPG_Character::OnHealthChanged(AActor* InstigatorActor, UERPG_AttributeComponent* OwningComp, float NewHealth, float Delta)
{
    if (NewHealth <= 0.0f)
    {
        UE_LOG(LogERPGCombat, Log, TEXT("Character %s died."), *GetName());
        // Disable input, trigger ragdoll, etc.
    }
}

void AERPG_Character::Move(const FInputActionValue& Value)
{
    const FVector2D Input = Value.Get<FVector2D>();

    if (Controller && (Input.SizeSquared() > 0.0f))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);

        const FVector ForwardDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        const FVector RightDir   = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        AddMovementInput(ForwardDir, Input.Y);
        AddMovementInput(RightDir, Input.X);
    }
}

void AERPG_Character::Look(const FInputActionValue& Value)
{
    const FVector2D Input = Value.Get<FVector2D>();
    AddControllerYawInput(Input.X);
    AddControllerPitchInput(Input.Y);
}

void AERPG_Character::TryInteractLineTrace()
{
    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC) return;

    FVector ViewLoc;
    FRotator ViewRot;
    PC->GetPlayerViewPoint(ViewLoc, ViewRot);

    const FVector End = ViewLoc + ViewRot.Vector() * 500.0f;
    FHitResult Hit;

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    if (GetWorld()->LineTraceSingleByChannel(Hit, ViewLoc, End, ECC_Visibility, Params))
    {
        if (AActor* HitActor = Hit.GetActor())
        {
            if (HitActor->Implements<UERPG_Interactable>())
            {
                IERPG_Interactable::Execute_Interact(HitActor, this);
            }
        }
    }

#if WITH_EDITOR
    DrawDebugLine(GetWorld(), ViewLoc, End, FColor::Green, false, 1.0f, 0, 1.0f);
#endif
}

void AERPG_Character::Interact()
{
    TryInteractLineTrace();
}

void AERPG_Character::UsePrimaryAbility()
{
    if (ActionComp)
    {
        ActionComp->StartActionByName(this, FName(TEXT("PrimaryAbility")));
    }
}

void AERPG_Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            if (InputMapping)
            {
                Subsystem->AddMappingContext(InputMapping, 0);
            }
        }
    }

    if (UEnhancedInputComponent* EIComp = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveAction)
        {
            EIComp->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AERPG_Character::Move);
        }

        if (LookAction)
        {
            EIComp->BindAction(LookAction, ETriggerEvent::Triggered, this, &AERPG_Character::Look);
        }

        if (InteractAction)
        {
            EIComp->BindAction(InteractAction, ETriggerEvent::Started, this, &AERPG_Character::Interact);
        }

        if (PrimaryAbilityAction)
        {
            EIComp->BindAction(PrimaryAbilityAction, ETriggerEvent::Started, this, &AERPG_Character::UsePrimaryAbility);
        }
    }

    if (ensure(AttributeComp))
    {
        AttributeComp->OnHealthChanged.AddDynamic(this, &AERPG_Character::OnHealthChanged);
    }
}
