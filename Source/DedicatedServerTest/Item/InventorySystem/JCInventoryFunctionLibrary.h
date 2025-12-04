// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item/InventorySystem/JCInventoryComponent.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "JCInventoryFunctionLibrary.generated.h"

/**
 * UJCInventoryFunctionLibrary
 */
UCLASS()
class DEDICATEDSERVERTEST_API UJCInventoryFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category = "Inventory")
	static bool IsValidSlot(const FInvenSlot& Slot);
	
	UFUNCTION(BlueprintPure, Category = "Inventory")
	static bool IsEmptySlot(const FInvenSlot& Slot);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	static bool IsOccupiedSlot(const FInvenSlot& Slot);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	static bool IsSlotOnMaxStackSize(const FInvenSlot& Slot);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	static int32 GetSlotMissingStackQuantity(const FInvenSlot& Slot);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	static bool IsValidEquipmentSlot(const FInvenEquipmentSlot& EquipmentSlot);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	static bool DoesItemHaveValidEquipmentSlot(const UJCItemData_Inventory* InvenItemData);
	
};
