// Fill out your copyright notice in the Description page of Project Settings.

#include "JCInvenBackgroundWidget.h"
#include "JCInvenCellWidget.h"
#include "JCInvenGridWidget.h"
#include "JCInvenDraggedSlotWidget.h"
#include "JCInvenSlotWidget.h"
#include "Blueprint/DragDropOperation.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/GridSlot.h"
#include "JCPlayerInventoryWidget.h"
#include "Item/InventorySystem/JCInvenItemInstance.h"

UJCInvenBackgroundWidget::UJCInvenBackgroundWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	
}

bool UJCInvenBackgroundWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	const UJCInvenDraggedSlotWidget* invenDraggedSlotWidget = Cast<UJCInvenDraggedSlotWidget>(InOperation->DefaultDragVisual);

	APlayerController* pc = GetOwningPlayer();
	UJCInventoryComponent* playerInvenComp = Cast<UJCInventoryComponent>(pc->GetComponentByClass(UJCInventoryComponent::StaticClass()));
	
	for (UJCInvenCellWidget* invenCellWidget: invenDraggedSlotWidget->ParentWidget->CellsWidgets)
	{
		invenCellWidget->SetCellColor(invenCellWidget->DefaultColor);
	}

	UJCPlayerInventoryWidget* playerInven = invenDraggedSlotWidget->ParentWidget->ParentWidget;

	if (IsValid(playerInven))
	{
		for (UJCInvenGridWidget* gridWidget : playerInven->GetGridWidgets())
		{
			for (UJCInvenSlotWidget* invenSlotWidget : gridWidget->SlotsWidgets)
			{
				UGridSlot* GridSlot = UWidgetLayoutLibrary::SlotAsGridSlot(invenSlotWidget);
				if (GridSlot)
				{
					GridSlot->SetLayer(1);
				}
			}
		}
	}

	if (invenDraggedSlotWidget->ParentWidget->Inventory->TargetInventoryType == ETargetInventoryType::Stash || invenDraggedSlotWidget->ParentWidget->Inventory->TargetInventoryType == ETargetInventoryType::NPC)
	{
		return true;
	}

	if (invenDraggedSlotWidget->ParentWidget_Equip != nullptr) //ParentEquip이 있으면 장비, 아니면 일반 아이템
	{
		playerInvenComp->ServerDropItemOnSlot(invenDraggedSlotWidget->ParentWidget->Inventory, FInvenPoint2D(-1,-1), invenDraggedSlotWidget->InventoryEquipSlot.EquipSlotNo);
	}
	else {
		playerInvenComp->ServerDropItemOnSlot(invenDraggedSlotWidget->ParentWidget->Inventory, invenDraggedSlotWidget->InventorySlot.ItemInstance->TopLeftCoordinates, invenDraggedSlotWidget->InventoryEquipSlot.EquipSlotNo);
	}
	

	return true;
}
