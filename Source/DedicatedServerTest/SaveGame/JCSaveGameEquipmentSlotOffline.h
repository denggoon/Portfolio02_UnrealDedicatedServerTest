// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Item/InventorySystem/JCInventoryStructLibrary.h"
#include "JCSaveGameEquipmentSlotOffline.generated.h"

/**
 * 
 */
UCLASS()
class DEDICATEDSERVERTEST_API UJCSaveGameEquipmentSlotOffline : public USaveGame
{
	GENERATED_BODY()

	UJCSaveGameEquipmentSlotOffline();

public:
	UPROPERTY(VisibleAnywhere, Category = Basic)
	FEquipmentSlotSerialize EquipmentSlotSerializeData;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	FString SaveSlotName;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 UserIndex;
	
};
