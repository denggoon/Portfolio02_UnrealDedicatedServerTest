// Fill out your copyright notice in the Description page of Project Settings.

#include "Item/InventorySystem/JCInvenItemInstance.h"

#include "Item/InventorySystem/JCInventoryComponent.h"
#include "Item/InventorySystem/JCInvenItemInstance.h"
#include "Item/Data/JCItemDataBase.h"
#include "Item/Data/JCItemData_Inventory.h"
#include "Item/Data/JCItemData_EquipBase.h"

#include "Net/UnrealNetwork.h"

UJCInvenItemInstance::UJCInvenItemInstance()
{

}

void UJCInvenItemInstance::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UJCInvenItemInstance, OwnerInventory);

	DOREPLIFETIME(UJCInvenItemInstance, ItemDataArr);
	DOREPLIFETIME(UJCInvenItemInstance, InvenItemData);
	DOREPLIFETIME(UJCInvenItemInstance, EquipItemData);

	//DOREPLIFETIME_CONDITION_NOTIFY(UJCInvenItemInstance, TopLeftCoordinates, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME(UJCInvenItemInstance, TopLeftCoordinates);
	
	DOREPLIFETIME(UJCInvenItemInstance, SizeInCells);
	DOREPLIFETIME(UJCInvenItemInstance, Size);
		
	//DOREPLIFETIME_CONDITION_NOTIFY(UJCInvenItemInstance, bIsRotated, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME(UJCInvenItemInstance, bIsRotated);
}

void UJCInvenItemInstance::NativeOnConstruct()
{
	InvenItemData = FindItemDataByClass<UJCItemData_Inventory>();
	EquipItemData = FindItemDataByClass<UJCItemData_EquipBase>();

	if(IsValid(InvenItemData))
	{
		//InvenItemData->LoadDataTable(GetWorld());

		Size = InvenItemData->Size;
		SizeInCells = InvenItemData->GetSizeInCells();
	}

	if (IsValid(EquipItemData))
	{
		//EquipItemData->LoadDataTable(GetWorld());
	}

	bIsRotated = false;
}

bool UJCInvenItemInstance::ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags)
{
	return false;
}

void UJCInvenItemInstance::Rotate()
{
	if (!InvenItemData->CanBeRotated())
	{
		return;
	}

	if (bIsRotated)
	{
		Size = InvenItemData->Size;
		bIsRotated = false;
		SizeInCells = InvenItemData->GetSizeInCells();

		NotifyItemRotated();
		return;
	}

	SizeInCells.Empty();
	Size = FInvenPoint2D(InvenItemData->Size.Y, InvenItemData->Size.X);

	for (const FInvenPoint2D& Point: InvenItemData->GetSizeInCells())
	{
		SizeInCells.Add(FInvenPoint2D(Point.Y, Point.X));
	}

	bIsRotated = true;
	NotifyItemRotated();
}

bool UJCInvenItemInstance::IsRotated() const
{
	return bIsRotated;
}

void UJCInvenItemInstance::ResetRotation()
{
	Size = InvenItemData->Size;
	bIsRotated = false;
	SizeInCells = InvenItemData->GetSizeInCells();
}

void UJCInvenItemInstance::NotifyItemRotated()
{
	OnRotated();
	OnItemRotated.Broadcast();
}

UJCItemDataBase* UJCInvenItemInstance::FindItemDataByClass(TSubclassOf<UJCItemDataBase> _ItemDataClass)const
{
	if (_ItemDataClass != nullptr)
	{
		for (TObjectPtr<UJCItemDataBase> ItemData : ItemDataArr)
		{
			if (ItemData && ItemData->IsA(_ItemDataClass))
			{
				return ItemData;
			}
		}
	}

	return nullptr;
}
