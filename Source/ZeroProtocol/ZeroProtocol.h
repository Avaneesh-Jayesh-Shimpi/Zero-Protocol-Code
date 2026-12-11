// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

/** Main log category used across the project */
DECLARE_LOG_CATEGORY_EXTERN(LogZeroProtocol, Log, All);

#define ECC_SkeletalMesh ECollisionChannel::ECC_GameTraceChannel2
#define ECC_HitBox ECollisionChannel:: ECC_GameTraceChannel3