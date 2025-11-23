#include "ERPG_SaveGameSubsystem.h"
#include "ERPG_SaveGame.h"
#include "ERPG_AttributeComponent.h"
#include "ERPG_LogChannels.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"

UERPG_SaveGameSubsystem::UERPG_SaveGameSubsystem()
{
    SaveSlotName = TEXT("ERPG_Default");
    SaveUserIndex = 0;
}

void UERPG_SaveGameSubsystem::SaveGame(APlayerController* PlayerController)
{
    if (!PlayerController)
    {
        UE_LOG(LogERPGSave, Warning, TEXT("SaveGame: PlayerController is null"));
        return;
    }

    if (!CurrentSaveGame)
    {
        CurrentSaveGame = Cast<UERPG_SaveGame>(
            UGameplayStatics::CreateSaveGameObject(UERPG_SaveGame::StaticClass()));
    }

    APawn* Pawn = PlayerController->GetPawn();
    if (Pawn)
    {
        CurrentSaveGame->PlayerLocation = Pawn->GetActorLocation();

        if (UERPG_AttributeComponent* AttrComp = Pawn->FindComponentByClass<UERPG_AttributeComponent>())
        {
            CurrentSaveGame->PlayerHealth = AttrComp->GetHealth();
        }
    }

    if (UGameplayStatics::SaveGameToSlot(CurrentSaveGame, SaveSlotName, SaveUserIndex))
    {
        UE_LOG(LogERPGSave, Log, TEXT("Game saved to slot '%s'"), *SaveSlotName);
    }
    else
    {
        UE_LOG(LogERPGSave, Error, TEXT("Failed to save game to slot '%s'"), *SaveSlotName);
    }
}

void UERPG_SaveGameSubsystem::LoadGame(APlayerController* PlayerController)
{
    if (!PlayerController)
    {
        UE_LOG(LogERPGSave, Warning, TEXT("LoadGame: PlayerController is null"));
        return;
    }

    if (UGameplayStatics::DoesSaveGameExist(SaveSlotName, SaveUserIndex))
    {
        CurrentSaveGame = Cast<UERPG_SaveGame>(
            UGameplayStatics::LoadGameFromSlot(SaveSlotName, SaveUserIndex));
    }
    else
    {
        UE_LOG(LogERPGSave, Log, TEXT("No save found. Creating new save."));
        CurrentSaveGame = Cast<UERPG_SaveGame>(
            UGameplayStatics::CreateSaveGameObject(UERPG_SaveGame::StaticClass()));
    }

    ApplySaveGame(PlayerController);
    OnSaveGameLoaded.Broadcast();
}

void UERPG_SaveGameSubsystem::ApplySaveGame(APlayerController* PlayerController)
{
    if (!CurrentSaveGame || !PlayerController)
    {
        return;
    }

    APawn* Pawn = PlayerController->GetPawn();
    if (Pawn)
    {
        Pawn->SetActorLocation(CurrentSaveGame->PlayerLocation);

        if (UERPG_AttributeComponent* AttrComp = Pawn->FindComponentByClass<UERPG_AttributeComponent>())
        {
            const float Delta = CurrentSaveGame->PlayerHealth - AttrComp->GetHealth();
            AttrComp->ApplyHealthChange(nullptr, Delta);
        }
    }
}
