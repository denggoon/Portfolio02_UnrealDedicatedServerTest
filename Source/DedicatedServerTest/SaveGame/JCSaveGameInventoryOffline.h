// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Item/InventorySystem/JCInventoryStructLibrary.h"
#include "JCSaveGameInventoryOffline.generated.h"



class UJCItemDataBase;
/**
 * 
 */
UCLASS()
class DEDICATEDSERVERTEST_API UJCSaveGameInventoryOffline : public USaveGame
{
	GENERATED_BODY()

	UJCSaveGameInventoryOffline();

public:
	UPROPERTY(VisibleAnywhere, Category = Basic)
	FInventorySerialize InventorySerializeData;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	FString SaveSlotName;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 UserIndex;
};


