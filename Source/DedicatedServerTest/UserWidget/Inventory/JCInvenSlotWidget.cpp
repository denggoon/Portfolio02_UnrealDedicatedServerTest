// Fill out your copyright notice in the Description page of Project Settings.

#include "JCInvenSlotWidget.h"
#include "JCPlayerInventoryWidget.h"
#include "JCInvenCellWidget.h"
#include "JCInvenDraggedSlotWidget.h"
#include "JCInvenGridWidget.h"
#include "Item/InventorySystem/JCInvenItemInstance.h"
#include "Item/Data/JCItemData_Inventory.h"

#include "Blueprint/DragDropOperation.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/GridSlot.h"

UJCInvenSlotWidget::UJCInvenSlotWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	
}

void UJCInvenSlotWidget::SetSlotData(const FInvenSlot& InInventorySlot, UJCInvenGridWidget* InParentWidget)
{
	InventorySlot = InInventorySlot;
	ParentWidget = InParentWidget;
	
	OnSlotDataReceived();
}

FReply UJCInvenSlotWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		FReply Reply = FReply::Handled();
		bMouseWasDragging = false;
		SetSlotColor(ClickedColor);
		NativeOnSlotLeftClick();
		OnSlotLeftClick();
		
		const TSharedPtr<SWidget> WidgetDetectingDrag = GetCachedWidget();
		Reply.DetectDrag(WidgetDetectingDrag.ToSharedRef(), EKeys::LeftMouseButton);	
		return Reply;
	}
	else if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		bMouseWasDragging = false;
		SetSlotColor(ClickedColor);
		NativeOnSlotRightClick();
		OnSlotRightClick();
		return FReply::Handled();
	}
	else
	{
		bMouseWasDragging = false;
		return FReply::Handled();
	}
}

FReply UJCInvenSlotWidget::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	bMouseWasDragging = false;
	SetSlotColor(LastStateColor);
	return FReply::Handled();
}

void UJCInvenSlotWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	SetSlotColor(HoveredColor);
	LastStateColor = HoveredColor;
}

void UJCInvenSlotWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	SetSlotColor(DefaultColor);
	LastStateColor = DefaultColor;
}

void UJCInvenSlotWidget::NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragCancelled(InDragDropEvent, InOperation);

	SetSlotColor(DefaultColor);
	LastStateColor = DefaultColor;

	UJCPlayerInventoryWidget* playerInven = ParentWidget->ParentWidget;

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

	OnDragCompleted(true);
}

void UJCInvenSlotWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);

	bMouseWasDragging = true;

	UJCPlayerInventoryWidget* playerInven = ParentWidget->ParentWidget;

	if(IsValid(playerInven))
	{
		for(UJCInvenGridWidget* gridWidget : playerInven->GetGridWidgets())
		{
			for (UJCInvenSlotWidget* invenSlotWidget : gridWidget->SlotsWidgets)
			{
				UGridSlot* GridSlot = UWidgetLayoutLibrary::SlotAsGridSlot(invenSlotWidget);
				if (GridSlot)
				{
					GridSlot->SetLayer(-1);
				}
			}
		}
	}

	OnDragStarted();

	UJCInvenDraggedSlotWidget* invenDraggedSlotWidget = CreateWidget<UJCInvenDraggedSlotWidget>(GetOwningPlayer(), InvenDraggedSlotWidgetClass);
	check(invenDraggedSlotWidget != nullptr);

	invenDraggedSlotWidget->SetDraggedSlotData(InventorySlot, ParentWidget);
	invenDraggedSlotWidget->SetDraggedSlotSize(ParentWidget->Inventory->CellSize);
	
	UDragDropOperation* DragDropOperation = NewObject<UDragDropOperation>(GetOwningPlayer());
	check(DragDropOperation != nullptr);

	invenDraggedSlotWidget->InventorySlot.ItemInstance->OnItemRotated.AddUniqueDynamic(this, &UJCInvenSlotWidget::AdjustDraggedWidgetPosition);
	CurrentDraggedWidget = invenDraggedSlotWidget;
	CurrentDragDropOperation = DragDropOperation;

	DragDropOperation->DefaultDragVisual = invenDraggedSlotWidget;
	DragDropOperation->Pivot = EDragPivot::TopLeft;

	AdjustDraggedWidgetPosition();

	invenDraggedSlotWidget->AssignCustomEventToDragDropOperation(DragDropOperation);

	OutOperation = DragDropOperation;
}

bool UJCInvenSlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	bMouseWasDragging = false;

	const UJCInvenDraggedSlotWidget* invenDraggedSlotWidget = Cast<UJCInvenDraggedSlotWidget>(InOperation->DefaultDragVisual);

	APlayerController* pc = GetOwningPlayer();

	UJCInventoryComponent* playerInvenComp = Cast<UJCInventoryComponent>(pc->GetComponentByClass(UJCInventoryComponent::StaticClass()));

	UJCInventoryComponent* ownerInventoryComp = invenDraggedSlotWidget->InventorySlot.OwnerInventory; //드래그 중인 슬롯 위젯의 원래 소속 인벤토리
	UJCInventoryComponent* currentInventoryComp = ParentWidget->Inventory; //드래그해서 놓으려는 현재 셀의 소속 인벤토리

	for (UJCInvenCellWidget* invenCellWidget: invenDraggedSlotWidget->ParentWidget->CellsWidgets)
	{
		invenCellWidget->SetCellColor(invenCellWidget->DefaultColor);
	}

	UJCPlayerInventoryWidget* playerInven = ParentWidget->ParentWidget;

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
	
	if(ownerInventoryComp == currentInventoryComp) //작업을 수행하는 인벤토리가 동일한 인벤토리에서 일어나는 것이면, 스택을 수행.
	{
		playerInvenComp->ServerStackItemStackOnSlot(currentInventoryComp, invenDraggedSlotWidget->InventorySlot.ItemInstance->TopLeftCoordinates, InventorySlot.ItemInstance->TopLeftCoordinates, invenDraggedSlotWidget->InventorySlot.Quantity);
	}
	else {

		bool isSameItemData = InventorySlot.ItemInstance->InvenItemData == invenDraggedSlotWidget->InventorySlot.ItemInstance->InvenItemData;

		if(isSameItemData)
		{

			bool isStack = InventorySlot.ItemInstance->InvenItemData->bCanBeStacked;

			//작업을 수행하는 인벤토리가 서로 다른경우, 인벤간의 슬롯 이동을 수행하나, Slot에 드롭했으므로 좌표를 넘기지 않고 기존에 존재하는 아이템을 검색하여 스태킹을 시도.
			playerInvenComp->ServerTransferItemOnSlot(ownerInventoryComp, invenDraggedSlotWidget->InventorySlot.ItemInstance->TopLeftCoordinates, currentInventoryComp, isStack, true, InventorySlot.ItemInstance->TopLeftCoordinates, InventorySlot.ItemInstance->IsRotated());
		}
	}

	OnDragCompleted(false);

	CurrentDraggedWidget = nullptr;
	CurrentDragDropOperation = nullptr;

	return true;
}

void UJCInvenSlotWidget::NativeOnSlotLeftClick()
{
}

void UJCInvenSlotWidget::NativeOnSlotRightClick()
{
}

void UJCInvenSlotWidget::AdjustDraggedWidgetPosition()
{
	if (!IsValid(CurrentDraggedWidget) || !IsValid(CurrentDragDropOperation))
	{
		return;
	}

	float offsetX = -1.0f / (CurrentDraggedWidget->InventorySlot.ItemInstance->Size.X * 2);
	float offsetY = -1.0f / (CurrentDraggedWidget->InventorySlot.ItemInstance->Size.Y * 2);

	CurrentDragDropOperation->Offset = FVector2D(offsetX, offsetY);
}

void UJCInvenSlotWidget::ClearCurrentDragWidget()
{
	if (IsValid(CurrentDragDropOperation))
	{
		CurrentDragDropOperation->DefaultDragVisual->RemoveFromParent();
		CurrentDragDropOperation = nullptr;
	}

	if (IsValid(CurrentDraggedWidget))
	{
		CurrentDraggedWidget->RemoveFromParent();
		CurrentDraggedWidget = nullptr;
	}

}

FReply UJCInvenSlotWidget::NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	/*if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		if (IsValid(ParentWidget))
		{
			UJCPlayerInventoryWidget* playerInven = ParentWidget->ParentWidget;
			if (IsValid(playerInven))
			{
				if (InventorySlot.IsValidSlot())
				{
					if (InventorySlot.ItemInstance != nullptr)
					{
						if (InventorySlot.ItemInstance->InvenItemData != nullptr)
						{
							playerInven->ShowInvenItemInfo(true, InventorySlot);
						}
					}
				}
			}
		}
	}*/
	
	return FReply::Handled();
}
