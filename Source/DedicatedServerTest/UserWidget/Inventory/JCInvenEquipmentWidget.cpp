// Fill out your copyright notice in the Description page of Project Settings.

#include "UserWidget/Inventory/JCInvenEquipmentWidget.h"
#include "UserWidget/Inventory/JCInvenEquipmentSlotWidget.h"
#include "Item/InventorySystem/JCInventoryComponent.h"
#include "UserWidget/Inventory/JCPlayerInventoryWidget.h"
#include "JCLog.h"

UJCInvenEquipmentWidget::UJCInvenEquipmentWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{

}

void UJCInvenEquipmentWidget::SetInventoryData(UJCInventoryComponent* NewInventory, UJCPlayerInventoryWidget* _parentWidget)
{
	OnPrePopulateData();

	Inventory = NewInventory;
	ParentWidget = _parentWidget;

	NativeOnInventoryDataReceived();
	OnInventoryDataReceived();
}

void UJCInvenEquipmentWidget::OnEquipSlotsUpdated()
{
	// allow blueprints to remove existing slots from the grid before clearing slots array
	for (UJCInvenEquipmentSlotWidget* invenSlotWidget : EquipSlotWidgets)
	{
		invenSlotWidget->EquipmentSlot.Data.EmptyData(Inventory);

		//OnEquipSlotWidgetRemoved(invenSlotWidget);
	}

	//EquipSlotWidgets.Empty();

	//for (int i = 0; i < Inventory->EquipSlotNo; i++)
	//{
	//	UJCInvenEquipmentSlotWidget* equipSlotWidget = CreateWidget<UJCInvenEquipmentSlotWidget>(GetOwningPlayer(), EquipSlotWidgetClass);
	//	check(equipSlotWidget != nullptr);
	//	EquipSlotWidgets.Add(equipSlotWidget);

	//	equipSlotWidget->EquipmentSlotType = (EInvenEquipmentSlotType)(i+1);

	//	OnEquipSlotWidgetCreated(equipSlotWidget);
	//}

	for (const FInvenEquipmentSlot& equipSlot : Inventory->EquipmentSlots)
	{
		uint8 equipSlotNo = equipSlot.EquipSlotNo;

		if (equipSlotNo == EQUIP_INVEN_SLOT_NO_NONE)
		{
			continue;
		}

		int equipSlotIndex = equipSlotNo - 1;

		if (equipSlotIndex < EquipSlotWidgets.Num())
		{
			EquipSlotWidgets[equipSlotIndex]->SetEquipmentSlotData(equipSlot, this);
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("OnEquipSlotsUpdated()"));
}

void UJCInvenEquipmentWidget::OnEquipSlotsWeightChanged()
{
	SetWeight(Inventory->CurrentWeight, Inventory->MaxWeight);
}

void UJCInvenEquipmentWidget::NativeOnInventoryDataReceived()
{
	 if (Inventory == nullptr)
	 {
	 	return;
	 }

	 if (!Inventory->OnEquipSlotsUpdated.IsAlreadyBound(this, &ThisClass::OnEquipSlotsUpdated))
	 {
		 Inventory->OnEquipSlotsUpdated.AddDynamic(this, &ThisClass::OnEquipSlotsUpdated);
	 }

	 if (!Inventory->OnWeightChanged.IsAlreadyBound(this, &ThisClass::OnEquipSlotsWeightChanged))
	 {
		 Inventory->OnWeightChanged.AddDynamic(this, &ThisClass::OnEquipSlotsWeightChanged);
	 }

	 /*EquipSlotWidgets.Empty();

	 for(int i=0; i < Inventory->EquipSlotNo; i++)
	 {
		 UJCInvenEquipmentSlotWidget* equipSlotWidget = CreateWidget<UJCInvenEquipmentSlotWidget>(GetOwningPlayer(), EquipSlotWidgetClass);
		 check(equipSlotWidget != nullptr);
		 EquipSlotWidgets.Add(equipSlotWidget);
		 OnEquipSlotWidgetCreated(equipSlotWidget);
	 }*/

	 if (EquipSlotWidgets.IsEmpty())
	 {
		PRINT_ERROR("###UJCInvenEquipmentWidget::NativeOnInventoryDataReceived - EquipSlotWidgets Array is Empty! Please assign InvenEquipSlotWidgets in WBP_EquipmentWidet's Construct Event.");
		return;
	 }

	 for (UJCInvenEquipmentSlotWidget* equipSlotWidget : EquipSlotWidgets) //슬롯에 등록된 슬롯 번호와 OwnerInventory를 제외한 모든 데이터 초기화.
	 {
		 equipSlotWidget->EquipmentSlot.Data.EmptyData(Inventory);
	 }


	for (FInvenEquipmentSlot& equipSlot : Inventory->EquipmentSlots)
	{
		uint8 equipSlotNo = equipSlot.EquipSlotNo;

		if (equipSlotNo == EQUIP_INVEN_SLOT_NO_NONE)
		{
			continue;
		}

		int equipSlotIndex = (int)equipSlotNo -1;

		if (equipSlotIndex < EquipSlotWidgets.Num())
		{
			EquipSlotWidgets[equipSlotIndex]->SetEquipmentSlotData(equipSlot, this);
		}
	}

	SetWeight(Inventory->CurrentWeight, Inventory->MaxWeight);
}