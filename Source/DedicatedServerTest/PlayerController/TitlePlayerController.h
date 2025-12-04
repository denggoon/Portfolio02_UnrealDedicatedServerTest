// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "TitlePlayerController.generated.h"

/**
 * 
 */
UCLASS()
class DEDICATEDSERVERTEST_API ATitlePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void StartGame(FString _gameServerIP, FString _nickName, int _userID, int _spawnIndex);
	
};
