#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ERPG_SaveGameSubsystem.generated.h"

class UERPG_SaveGame;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSaveGameLoaded);

/**
 * GameInstanceSubsystem responsible for saving/loading core state.
 * This keeps persistence logic in one place instead of sprinkling it across actors.
 */
UCLASS()
class UERPG_SaveGameSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UERPG_SaveGameSubsystem();

    UPROPERTY(BlueprintAssignable, Category="SaveGame")
    FOnSaveGameLoaded OnSaveGameLoaded;

    UFUNCTION(BlueprintCallable, Category="SaveGame")
    void SaveGame(APlayerController* PlayerController);

    UFUNCTION(BlueprintCallable, Category="SaveGame")
    void LoadGame(APlayerController* PlayerController);

protected:
    UPROPERTY()
    TObjectPtr<UERPG_SaveGame> CurrentSaveGame;

    UPROPERTY(EditDefaultsOnly, Category="SaveGame")
    FString SaveSlotName;

    int32 SaveUserIndex;

    void ApplySaveGame(APlayerController* PlayerController);
};
