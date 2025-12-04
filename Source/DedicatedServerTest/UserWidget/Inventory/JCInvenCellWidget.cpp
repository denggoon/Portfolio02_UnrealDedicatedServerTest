// Fill out your copyright notice in the Description page of Project Settings.

#include "JCInvenCellWidget.h"
#include "JCInvenDraggedSlotWidget.h"
#include "JCInvenGridWidget.h"
#include "Item/InventorySystem/JCInvenItemInstance.h"
#include "Item/Data/JCItemData_Inventory.h"
#include "JCInvenSlotWidget.h"
#include "Blueprint/DragDropOperation.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/GridSlot.h"
#include "JCLog.h"
#include "PlayerController/JCPlayerController.h"
#include "JCPlayerInventoryWidget.h"

UJCInvenCellWidget::UJCInvenCellWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	
}

void UJCInvenCellWidget::SetCellData(const FInvenPoint2D& InCoordinates, const float InSize, UJCInvenGridWidget* InParentWidget)
{
	ParentWidget = InParentWidget;
	Coordinates = InCoordinates;
	CellSize = InSize;

	OnCellDataReceived();
}

void UJCInvenCellWidget::OnItemRotated()
{
	const UJCInvenDraggedSlotWidget* invenDraggedSlotWidget = Cast<UJCInvenDraggedSlotWidget>(CachedDragDropOperation->DefaultDragVisual);

	if (invenDraggedSlotWidget->InventorySlot.ItemInstance->Size.X == 1 && invenDraggedSlotWidget->InventorySlot.ItemInstance->Size.Y == 1)
	{
		return; //1X1 짜리는 회전이 필요 없다.
	}

	for (UJCInvenCellWidget* invenCellWidget: ParentWidget->CellsWidgets)
	{
		invenCellWidget->SetCellColor(invenCellWidget->DefaultColor);
	}

	if (ParentWidget->Inventory->DoesItemFit(invenDraggedSlotWidget->InventorySlot.ItemInstance, Coordinates))
	{
		for (const FInvenPoint2D& Cell: invenDraggedSlotWidget->InventorySlot.ItemInstance->SizeInCells)
		{
			FInvenPoint2D TargetCell = Cell + Coordinates;
			const int32 CellIndex = ParentWidget->GetCellIndex(TargetCell);

			if (CellIndex > INDEX_NONE)
			{
				ParentWidget->CellsWidgets[CellIndex]->SetCellColor(ValidPlacementColor);
			}
		}
	}
	else
	{
		bool isStack = false;

		FInvenSlot invenSlot = ParentWidget->Inventory->GetSlotByCoordinates(Coordinates);

		if (invenSlot.IsOccupied()) //옴기려는 셀에 슬롯 데이터가 있는지 확인.
		{
			bool isSameItemData = invenSlot.ItemInstance->InvenItemData == invenDraggedSlotWidget->InventorySlot.ItemInstance->InvenItemData;

			if (isSameItemData) //같은 데이터면,
			{
				isStack = invenSlot.ItemInstance->InvenItemData->bCanBeStacked; //스택을 시도.
			}
		}

		for (const FInvenPoint2D& Cell: invenDraggedSlotWidget->InventorySlot.ItemInstance->SizeInCells)
		{
			FInvenPoint2D TargetCell = Cell + Coordinates;
			const int32 CellIndex = ParentWidget->GetCellIndex(TargetCell);

			if (CellIndex > INDEX_NONE)
			{
				if (isStack)
				{
					ParentWidget->CellsWidgets[CellIndex]->SetCellColor(ValidPlacementColor);
				} else {
					ParentWidget->CellsWidgets[CellIndex]->SetCellColor(InvalidPlacementColor);
				}
			}
		}
	}
	/*if (ParentWidget->Inventory->DoesItemFit(JCInvenDraggedSlotWidget->InventorySlot.ItemInstance, Coordinates))
	{
		for (const FInvenPoint2D& Cell: JCInvenDraggedSlotWidget->InventorySlot.ItemInstance->SizeInCells)
		{
			FInvenPoint2D TargetCell = Cell + Coordinates;
			const int32 CellIndex = ParentWidget->GetCellIndex(TargetCell);

			if (CellIndex > INDEX_NONE)
			{
				ParentWidget->CellsWidgets[CellIndex]->SetCellColor(ValidPlacementColor);
			}
		}
	}
	else
	{
		for (const FInvenPoint2D& Cell: JCInvenDraggedSlotWidget->InventorySlot.ItemInstance->SizeInCells)
		{
			FInvenPoint2D TargetCell = Cell + Coordinates;
			const int32 CellIndex = ParentWidget->GetCellIndex(TargetCell);

			if (CellIndex > INDEX_NONE)
			{
				ParentWidget->CellsWidgets[CellIndex]->SetCellColor(InvalidPlacementColor);
			}
		}
	}*/
	
}

FReply UJCInvenCellWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		bMouseWasDragging = false;
		SetCellColor(ClickedColor);
		return FReply::Handled();
	}
	/*else if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		bMouseWasDragging = false;
		SetCellColor(ClickedColor);
		return FReply::Handled();
	}*/
	else
	{
		bMouseWasDragging = false;
		return FReply::Handled();
	}
}

FReply UJCInvenCellWidget::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	bMouseWasDragging = false;
	SetCellColor(LastStateColor);
	return FReply::Handled();
}

void UJCInvenCellWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	SetCellColor(HoveredColor);
	LastStateColor = HoveredColor;
}

void UJCInvenCellWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	SetCellColor(DefaultColor);
	LastStateColor = DefaultColor;
}

void UJCInvenCellWidget::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragEnter(InGeometry, InDragDropEvent, InOperation);

	CachedDragDropOperation = InOperation;

	const UJCInvenDraggedSlotWidget* invenDraggedSlotWidget = Cast<UJCInvenDraggedSlotWidget>(InOperation->DefaultDragVisual);
	invenDraggedSlotWidget->InventorySlot.ItemInstance->OnItemRotated.AddDynamic(this, &ThisClass::OnItemRotated);

	for (UJCInvenCellWidget* invenCellWidget: ParentWidget->CellsWidgets)
	{
		invenCellWidget->SetCellColor(invenCellWidget->DefaultColor);
	}

	if (ParentWidget->Inventory->DoesItemFit(invenDraggedSlotWidget->InventorySlot.ItemInstance, Coordinates))
	{
		for (const FInvenPoint2D& Cell: invenDraggedSlotWidget->InventorySlot.ItemInstance->SizeInCells)
		{
			FInvenPoint2D TargetCell = Cell + Coordinates;
			const int32 CellIndex = ParentWidget->GetCellIndex(TargetCell);

			if (CellIndex > INDEX_NONE)
			{
				ParentWidget->CellsWidgets[CellIndex]->SetCellColor(ValidPlacementColor);
			}
		}
	}
	else
	{
		bool isStack = false;

		FInvenSlot invenSlot = ParentWidget->Inventory->GetSlotByCoordinates(Coordinates);

		if (invenSlot.IsOccupied()) //옴기려는 셀에 슬롯 데이터가 있는지 확인.
		{
			bool isSameItemData = invenSlot.ItemInstance->InvenItemData == invenDraggedSlotWidget->InventorySlot.ItemInstance->InvenItemData;

			if (isSameItemData) //같은 데이터면,
			{
				isStack = invenSlot.ItemInstance->InvenItemData->bCanBeStacked; //스택을 시도.
			}
		}

		for (const FInvenPoint2D& Cell: invenDraggedSlotWidget->InventorySlot.ItemInstance->SizeInCells)
		{
			FInvenPoint2D TargetCell = Cell + Coordinates;
			const int32 CellIndex = ParentWidget->GetCellIndex(TargetCell);

			if (CellIndex > INDEX_NONE)
			{
				if (isStack)
				{
					ParentWidget->CellsWidgets[CellIndex]->SetCellColor(ValidPlacementColor);
				} else {
					ParentWidget->CellsWidgets[CellIndex]->SetCellColor(InvalidPlacementColor);
				}
			}
		}
	}
}

void UJCInvenCellWidget::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InDragDropEvent, InOperation);

	const UJCInvenDraggedSlotWidget* JCInvenDraggedSlotWidget = Cast<UJCInvenDraggedSlotWidget>(InOperation->DefaultDragVisual);

	for (UJCInvenCellWidget* JCInvenCellWidget: ParentWidget->CellsWidgets)
	{
		JCInvenCellWidget->SetCellColor(JCInvenCellWidget->DefaultColor);
	}

	JCInvenDraggedSlotWidget->InventorySlot.ItemInstance->OnItemRotated.RemoveAll(this);
	//ParentWidget->Inventory->Slots.Add(JCInvenDraggedSlotWidget->InventorySlot); //TODO: Wtf is this?
}

void UJCInvenCellWidget::NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragCancelled(InDragDropEvent, InOperation);

	const UJCInvenDraggedSlotWidget* JCInvenDraggedSlotWidget = Cast<UJCInvenDraggedSlotWidget>(InOperation->DefaultDragVisual);

	for (UJCInvenCellWidget* JCInvenCellWidget: ParentWidget->CellsWidgets)
	{
		JCInvenCellWidget->SetCellColor(JCInvenCellWidget->DefaultColor);
	}
	
	JCInvenDraggedSlotWidget->InventorySlot.ItemInstance->OnItemRotated.RemoveAll(this);
	//PRINT_WARNING("OnItemRotate Delegates: %d", JCInvenDraggedSlotWidget->InventorySlot.ItemInstance->OnItemRotated.GetAllObjects().Num());

	//ParentWidget->Inventory->Slots.Add(JCInvenDraggedSlotWidget->InventorySlot); //이제 Slots 관련 처리는 서버에서 하기 때문에 Remove 하지 않음.
}

bool UJCInvenCellWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	const UJCInvenDraggedSlotWidget* invenDraggedSlotWidget = Cast<UJCInvenDraggedSlotWidget>(InOperation->DefaultDragVisual);

	APlayerController* pc = GetOwningPlayer();;
	UJCInventoryComponent* playerInvenComp = Cast<UJCInventoryComponent>(pc->GetComponentByClass(UJCInventoryComponent::StaticClass()));

	UJCInventoryComponent* ownerInventoryComp = invenDraggedSlotWidget->InventorySlot.OwnerInventory; //드래그 중인 슬롯 위젯의 원래 소속 인벤토리
	UJCInventoryComponent* currentInventoryComp = ParentWidget->Inventory; //드래그해서 놓으려는 현재 셀의 소속 인벤토리

	//드래그 중인 슬롯의 원래 셀 위치의 색을 기본값으로 되돌리기
	for (UJCInvenCellWidget* invenCellWidget: invenDraggedSlotWidget->ParentWidget->CellsWidgets) 
	{
		invenCellWidget->SetCellColor(invenCellWidget->DefaultColor);
	}

	if (ownerInventoryComp != currentInventoryComp)
	{ 
		for (UJCInvenCellWidget* invenCellWidget : ParentWidget->CellsWidgets)
		{
			invenCellWidget->SetCellColor(invenCellWidget->DefaultColor);
		}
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

	invenDraggedSlotWidget->InventorySlot.ItemInstance->OnItemRotated.RemoveAll(this); //드래그중이기 때문에, 회전시에 하기로한 행동들은 전부 취소
	//PRINT_WARNING("OnItemRotate Delegates: %d", invenDraggedSlotWidget->InventorySlot.ItemInstance->OnItemRotated.GetAllObjects().Num());
	
	if(invenDraggedSlotWidget->InventoryEquipSlot.EquipSlotNo == EQUIP_INVEN_SLOT_NO_NONE)
	{
		if (ownerInventoryComp == currentInventoryComp)  //작업을 수행하는 인벤토리가 동일한 인벤토리에서 일어나는 것이면, 슬롯 이동을 수행.
		{
			if(invenDraggedSlotWidget->ParentWidget->Inventory->DoesItemFit(invenDraggedSlotWidget->InventorySlot.ItemInstance, Coordinates))
			{
				playerInvenComp->ServerMoveItemOnSlot(ownerInventoryComp, invenDraggedSlotWidget->InventorySlot.ItemInstance->TopLeftCoordinates, Coordinates, invenDraggedSlotWidget->InventorySlot.ItemInstance->IsRotated());
			}
			else {
				//빈공간이 아니면, 스택을 시도.

				playerInvenComp->ServerStackItemStackOnSlot(ownerInventoryComp,
															invenDraggedSlotWidget->InventorySlot.ItemInstance->TopLeftCoordinates,
															Coordinates,
															invenDraggedSlotWidget->InventorySlot.Quantity);
			}
		} else {

			//다른 인벤토리로 옴기는것이면, 기본적으로 이동을 시도.

			bool isStack = false;

			FInvenSlot invenSlot = currentInventoryComp->GetSlotByCoordinates(Coordinates);

			if (invenSlot.IsOccupied()) //옴기려는 셀에 슬롯 데이터가 있는지 확인.
			{
				bool isSameItemData = invenSlot.ItemInstance->InvenItemData == invenDraggedSlotWidget->InventorySlot.ItemInstance->InvenItemData;

				if (isSameItemData) //같은 데이터면,
				{
					isStack = invenSlot.ItemInstance->InvenItemData->bCanBeStacked; //스택을 시도.
				}
			}
			
			playerInvenComp->ServerTransferItemOnSlot(ownerInventoryComp, invenDraggedSlotWidget->InventorySlot.ItemInstance->TopLeftCoordinates, currentInventoryComp, isStack, true, Coordinates, invenDraggedSlotWidget->InventorySlot.ItemInstance->IsRotated());
		}
	}
	else {

			playerInvenComp->ServerUnequipItem(playerInvenComp, invenDraggedSlotWidget->InventoryEquipSlot.EquipSlotNo, currentInventoryComp, true, Coordinates, invenDraggedSlotWidget->InventorySlot.ItemInstance->IsRotated());
	}
	
	return true;
}
