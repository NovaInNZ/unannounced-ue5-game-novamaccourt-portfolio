#pragma once

#include "CoreMinimal.h"

/**
 * Central log categories used across the sample.
 * In a real project this lives in a common header included by most gameplay modules.
 */

DECLARE_LOG_CATEGORY_EXTERN(LogERPG, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogERPGCombat, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogERPGSave, Log, All);
