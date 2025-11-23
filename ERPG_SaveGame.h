#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ERPG_SaveGame.generated.h"

/**
 * Minimal example of what you might persist. In a real game this would be extended
 * with inventory, quest state, etc.
 */
USTRUCT()
struct FERPG_SavedActor
{
    GENERATED_BODY()

    UPROPERTY()
    FString ActorName;

    UPROPERTY()
    FTransform Transform;

    UPROPERTY()
    TMap<FName, float> SavedFloats;
};

UCLASS()
class UERPG_SaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY()
    float PlayerHealth;

    UPROPERTY()
    FVector PlayerLocation;

    UPROPERTY()
    TArray<FERPG_SavedActor> SavedActors;
};
