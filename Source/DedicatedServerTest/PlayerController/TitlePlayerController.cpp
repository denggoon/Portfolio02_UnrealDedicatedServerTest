// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerController/TitlePlayerController.h"
#include "Net/UnrealNetwork.h"

void ATitlePlayerController::StartGame(FString _gameServerIP, FString _nickName, int _userID, int _spawnIndex)
{
	FString addressWithParam = FString::Printf(TEXT("%s?NickName=%s?UserID=%d?SpawnIndex=%d"),
		*_gameServerIP,
		*_nickName,
		_userID,
		_spawnIndex);

	ClientTravel(addressWithParam, ETravelType::TRAVEL_Absolute);
}