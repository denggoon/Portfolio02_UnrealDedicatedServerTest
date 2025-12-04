// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/Data/JCItemData_Inventory.h"
#include "Item/JCGameItemBase.h"
#include "Item/InventorySystem/JCInvenItemInstance.h"
//#include "JCGameInstance.h"
//#include "Manager/JCDataTableManagerSubsystem.h"
#include "Kismet/GameplayStatics.h"

UJCItemData_Inventory::UJCItemData_Inventory()
{
	InvenItemInstanceClass = UJCInvenItemInstance::StaticClass();

	bUseScaledWeight = true;
	bCanBeRotated = false;
	bCanBeStacked = false;

	Weight = 0.0f;
	MaxStackSize = 2;

	Size = FInvenPoint2D(1, 1);

	PrimaryEquipmentSlotNo = EQUIP_INVEN_SLOT_NO_NONE;

	ConsumedQuantityPerUsage = 1;

	PickupStaticMeshScale = FVector(0.25f);
}

FPrimaryAssetId UJCItemData_Inventory::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(AssetType, GetFName());
}

FString UJCItemData_Inventory::GetIdentifierString() const
{
	return GetPrimaryAssetId().ToString();
}

FString UJCItemData_Inventory::GetAssetName() const
{
	return GetPrimaryAssetId().PrimaryAssetName.ToString();
}

TArray<FInvenPoint2D> UJCItemData_Inventory::GetSizeInCells() const
{
	TArray<FInvenPoint2D> SizeInCells;

	for (int32 I = 0; I < Size.X; I++)
	{
		for (int32 J = 0; J < Size.Y; J++)
		{
			SizeInCells.Add(FInvenPoint2D(I, J));
		}
	}

	return SizeInCells;
}

bool UJCItemData_Inventory::CanBeRotated() const
{
	return (Size.X != Size.Y || bCanBeRotated);
}

float UJCItemData_Inventory::GetScaledWeight() const
{
	if (bCanBeStacked)
	{
		return ((Size.X * Size.Y) / MaxStackSize);
	}

	return (Size.X * Size.Y);
}