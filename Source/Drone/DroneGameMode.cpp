// Copyright Epic Games, Inc. All Rights Reserved.

#include "DroneGameMode.h"
#include "DroneCharacter.h"
#include "UObject/ConstructorHelpers.h"

ADroneGameMode::ADroneGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
