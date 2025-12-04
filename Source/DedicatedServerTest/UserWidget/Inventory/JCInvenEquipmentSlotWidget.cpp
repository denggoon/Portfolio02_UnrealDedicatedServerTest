// Fill out your copyright notice in the Description page of Project Settings.

#include "JCInvenEquipmentSlotWidget.h"

#include "JCInvenGridWidget.h"
#include "JCInvenCellWidget.h"
#include "JCInvenSlotWidget.h"
#include "JCInvenDraggedSlotWidget.h"
#include "JCInvenEquipmentWidget.h"
#include "JCPlayerInventoryWidget.h"
#include "JCInvenGridWidget.h"
#include "JCPlayerInventoryWidget.h"

#include "Item/InventorySystem/JCInvenItemInstance.h"
#include "Item/Data/JCItemData_EquipBase.h"
#include "Item/Data/JCItemData_Inventory.h"

#include "Blueprint/DragDropOperation.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/GridSlot.h"

#include "JCLog.h"

UJCInvenEquipmentSlotWidget::UJCInvenEquipmentSlotWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	EquipmentSlotNo = EQUIP_INVEN_SLOT_NO_NONE;
}

void UJCInvenEquipmentSlotWidget::SetEquipmentSlotData(const FInvenEquipmentSlot& InEquipmentSlot, UJCInvenEquipmentWidget* _equipmentWidget)
{
	ParentWidget = _equipmentWidget;
	
	EquipmentSlot = InEquipmentSlot;

	EquipmentSlotNo = EquipmentSlot.EquipSlotNo;

	OnEquipmentSlotDataReceived();
}

FReply UJCInvenEquipmentSlotWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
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

FReply UJCInvenEquipmentSlotWidget::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	bMouseWasDragging = false;
	SetSlotColor(LastStateColor);
	return FReply::Handled();
}

void UJCInvenEquipmentSlotWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	SetSlotColor(HoveredColor);
	LastStateColor = HoveredColor;
}

void UJCInvenEquipmentSlotWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	SetSlotColor(DefaultColor);
	LastStateColor = DefaultColor;
}

void UJCInvenEquipmentSlotWidget::NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragCancelled(InDragDropEvent, InOperation);

	SetSlotColor(DefaultColor);
	LastStateColor = DefaultColor;
}

void UJCInvenEquipmentSlotWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);

	bMouseWasDragging = true;

	if(EquipmentSlot.Data.IsOccupied())
	{
		if (ParentWidget->Inventory->TargetInventoryType != ETargetInventoryType::Player)
		{
			return;
		}

		if (!IsValid(ParentWidget->Inventory->GridWidget))
		{
			PRINT_ERROR("###UJCInvenEquipmentSlotWidget::NativeOnDragDetected - 본 인벤토리에 의해 관리되는 Grid가 등록되지 않았습니다.");
			return;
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
						GridSlot->SetLayer(-1);
					}
				}
			}
		}

		UJCInvenDraggedSlotWidget* invenDraggedSlotWidget = CreateWidget<UJCInvenDraggedSlotWidget>(GetOwningPlayer(), InvenDraggedSlotWidgetClass);
		check(invenDraggedSlotWidget != nullptr);

		invenDraggedSlotWidget->SetDraggedSlotData(EquipmentSlot.Data, EquipmentSlot.Data.OwnerInventory->GridWidget, EquipmentSlot, ParentWidget);
		invenDraggedSlotWidget->SetDraggedSlotSize(EquipmentSlot.Data.OwnerInventory->CellSize);

		UDragDropOperation* DragDropOperation = NewObject<UDragDropOperation>(GetOwningPlayer());
		check(DragDropOperation != nullptr);

		invenDraggedSlotWidget->InventorySlot.ItemInstance->OnItemRotated.AddUniqueDynamic(this, &UJCInvenEquipmentSlotWidget::AdjustDraggedWidgetPosition);
		CurrentDraggedWidget = invenDraggedSlotWidget;
		CurrentDragDropOperation = DragDropOperation;

		DragDropOperation->DefaultDragVisual = invenDraggedSlotWidget;
		DragDropOperation->Pivot = EDragPivot::TopLeft;

		AdjustDraggedWidgetPosition();

		invenDraggedSlotWidget->AssignCustomEventToDragDropOperation(DragDropOperation);

		OutOperation = DragDropOperation;
	}
}

void UJCInvenEquipmentSlotWidget::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragEnter(InGeometry, InDragDropEvent, InOperation);

	const UJCInvenDraggedSlotWidget* invenDraggedSlotWidget = Cast<UJCInvenDraggedSlotWidget>(InOperation->DefaultDragVisual);

	bool isValidPlacement = false;

	if (IsValid(invenDraggedSlotWidget->InventorySlot.ItemInstance->EquipItemData))
	{
		isValidPlacement = true;

		if (invenDraggedSlotWidget->InventorySlot.ItemInstance->EquipItemData->WeaponType == EWeaponType::Melee && this->EquipmentSlotNo != EQUIP_INVEN_SLOT_MELEE)
		{
			isValidPlacement = false;
		
			//근접무기는 3번슬롯에만 장착가능
		}

		if (invenDraggedSlotWidget->InventorySlot.ItemInstance->EquipItemData->WeaponType != EWeaponType::Melee && this->EquipmentSlotNo == EQUIP_INVEN_SLOT_MELEE)
		{
			isValidPlacement = false;

			//근접무기를 제외한 나머지 무기는 3번슬롯을 제외한 다른 슬롯에만 장착가능.
		}

		if (invenDraggedSlotWidget->InventorySlot.ItemInstance->EquipItemData->WeaponType == EWeaponType::Throwable && this->EquipmentSlotNo < EQUIP_INVEN_SLOT_QUICKSLOT_START)
		{
			isValidPlacement = false; //투척류 무기라면, 4번 슬롯 미만엔 장착할수 없습니다.
		}

		if (invenDraggedSlotWidget->InventorySlot.ItemInstance->EquipItemData->WeaponType != EWeaponType::Throwable && this->EquipmentSlotNo >= EQUIP_INVEN_SLOT_QUICKSLOT_START)
		{
			isValidPlacement = false; //투척류 무기를 제외한 나머지 무기는 4번 이상의 슬롯에 장착할 수 없습니다.
		}

		if (invenDraggedSlotWidget->InventorySlot.OwnerInventory->TargetInventoryType == ETargetInventoryType::NPC && EquipmentSlot.Data.IsOccupied())
		{
			isValidPlacement = false; //드래그해온 아이템의 소속 인벤토리가 상점 인벤토리이고 장착하려는 슬롯이 비어있지 않은경우 장착 불가.
		}
	}
	else {

		isValidPlacement = false;
	}

	if (isValidPlacement)
	{
		SetSlotColor(ValidPlacementColor);
	}
	else {
		SetSlotColor(InvalidPlacementColor);
	}
}


void UJCInvenEquipmentSlotWidget::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InDragDropEvent, InOperation);

	SetSlotColor(DefaultColor);
	LastStateColor = DefaultColor;
}

bool UJCInvenEquipmentSlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	bMouseWasDragging = false;

	APlayerController* pc = GetOwningPlayer();
	UJCInventoryComponent* playerInvenComp = Cast<UJCInventoryComponent>(pc->GetComponentByClass(UJCInventoryComponent::StaticClass()));

	const UJCInvenDraggedSlotWidget* invenDraggedSlotWidget = Cast<UJCInvenDraggedSlotWidget>(InOperation->DefaultDragVisual);

	for (UJCInvenCellWidget* invenCellWidget : invenDraggedSlotWidget->ParentWidget->CellsWidgets)
	{
		invenCellWidget->SetCellColor(invenCellWidget->DefaultColor);
	}

	UJCPlayerInventoryWidget* playerInvenWidget = ParentWidget->ParentWidget;

	for (UJCInvenGridWidget* gridWidget : playerInvenWidget->GetGridWidgets())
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

	if (IsValid(playerInvenComp))
	{
		//Parent_Equip 이 없으면 인벤토리 슬롯 > 무기슬롯, 있으면 무기 슬롯 간의 교체이다.
		playerInvenComp->ServerEquipItemOnSlot(playerInvenComp, invenDraggedSlotWidget->InventorySlot.ItemInstance->TopLeftCoordinates, invenDraggedSlotWidget->ParentWidget->Inventory,
													EquipmentSlotNo, invenDraggedSlotWidget->ParentWidget_Equip != nullptr, invenDraggedSlotWidget->InventoryEquipSlot.EquipSlotNo);
	}

	return true;
}

void UJCInvenEquipmentSlotWidget::NativeOnSlotLeftClick()
{
	
}

void UJCInvenEquipmentSlotWidget::NativeOnSlotRightClick()
{
	APlayerController* pc = GetOwningPlayer();
	UJCInventoryComponent* playerInvenComp = Cast<UJCInventoryComponent>(pc->GetComponentByClass(UJCInventoryComponent::StaticClass()));

	if (IsValid(playerInvenComp))
	{
		//Parent_Equip 이 없으면 인벤토리 슬롯 > 무기슬롯, 있으면 무기 슬롯 간의 교체이다.
		playerInvenComp->ServerUnequipItem(playerInvenComp, EquipmentSlotNo, playerInvenComp, false, FInvenPoint2D(0,0));
	}
}

void UJCInvenEquipmentSlotWidget::AdjustDraggedWidgetPosition()
{
	if (!IsValid(CurrentDraggedWidget) || !IsValid(CurrentDragDropOperation))
	{
		return;
	}

	float offsetX = -1.0f / (CurrentDraggedWidget->InventorySlot.ItemInstance->Size.X * 2);
	float offsetY = -1.0f / (CurrentDraggedWidget->InventorySlot.ItemInstance->Size.Y * 2);

	CurrentDragDropOperation->Offset = FVector2D(offsetX, offsetY);
}

FReply UJCInvenEquipmentSlotWidget::NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		if (IsValid(ParentWidget))
		{
			UJCPlayerInventoryWidget* playerInven = ParentWidget->ParentWidget;
			if (IsValid(playerInven))
			{
				if (EquipmentSlot.IsValidSlot())
				{
					if (EquipmentSlot.Data.IsValidSlot())
					{
						if (EquipmentSlot.Data.ItemInstance != nullptr)
						{
							if (EquipmentSlot.Data.ItemInstance->InvenItemData != nullptr)
							{
								UTexture2D* IconTexture = Cast<UTexture2D>(EquipmentSlot.Data.ItemInstance->InvenItemData->Image.GetResourceObject());

								playerInven->ShowEquipItemInfo(true, EquipmentSlot);

									//EquipmentSlot.Data.ItemInstance->InvenItemData->Name,
									//EquipmentSlot.Data.ItemInstance->InvenItemData->Description,
									//FText::FromString(StaticEnum<EInvenItemType>()->GetNameStringByValue(static_cast<int64>(EquipmentSlot.Data.ItemInstance->InvenItemData->Type))),
									//IconTexture, EquipmentSlot.Data.ItemInstance->InvenItemData->ItemGrade);
							}
						}
					}
				}
			}
		}
	}

	return FReply::Handled();
}

void UJCInvenEquipmentSlotWidget::ClearCurrentDragWidget()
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