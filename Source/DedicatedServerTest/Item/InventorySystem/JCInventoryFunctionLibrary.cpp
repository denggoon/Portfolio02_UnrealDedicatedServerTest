// Fill out your copyright notice in the Description page of Project Settings.

#include "JCInventoryFunctionLibrary.h"
#include "Item/Data/JCItemData_Inventory.h"

bool UJCInventoryFunctionLibrary::IsValidSlot(const FInvenSlot& Slot)
{
	return Slot.IsValidSlot();
}

bool UJCInventoryFunctionLibrary::IsEmptySlot(const FInvenSlot& Slot)
{
	return Slot.IsEmpty();
}

bool UJCInventoryFunctionLibrary::IsOccupiedSlot(const FInvenSlot& Slot)
{
	return Slot.IsOccupied();
}

bool UJCInventoryFunctionLibrary::IsSlotOnMaxStackSize(const FInvenSlot& Slot)
{
	return Slot.IsOnMaxStackSize();
}

int32 UJCInventoryFunctionLibrary::GetSlotMissingStackQuantity(const FInvenSlot& Slot)
{
	return Slot.GetMissingStackQuantity();
}

bool UJCInventoryFunctionLibrary::IsValidEquipmentSlot(const FInvenEquipmentSlot& EquipmentSlot)
{
	return EquipmentSlot.IsValidSlot();
}

bool UJCInventoryFunctionLibrary::DoesItemHaveValidEquipmentSlot(const UJCItemData_Inventory* InvenItemData)
{
	if (InvenItemData == nullptr)
	{
		return false;
	}
	
	if (InvenItemData->PrimaryEquipmentSlotNo == EQUIP_INVEN_SLOT_NO_NONE)
	{
		return false;
	}

	return true;
}
