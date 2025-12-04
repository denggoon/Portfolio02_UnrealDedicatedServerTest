// Fill out your copyright notice in the Description page of Project Settings.

#include "JCInvenGridWidget.h"
#include "Item/InventorySystem/JCInventoryComponent.h"
#include "JCInvenCellWidget.h"
#include "JCInvenSlotWidget.h"
#include "JCPlayerInventoryWidget.h"

UJCInvenGridWidget::UJCInvenGridWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	
}

void UJCInvenGridWidget::SetInventoryData(UJCInventoryComponent* NewInventory, UJCPlayerInventoryWidget* _parentWidget)
{
	OnPrePopulateData();
	
	Inventory = NewInventory;
	ParentWidget = _parentWidget;

	NativeOnInventoryDataReceived();
	OnInventoryDataReceived();
}

void UJCInvenGridWidget::OnInventoryUpdated()
{
	// allow blueprints to remove existing slots from the grid before clearing slots array
	for (UJCInvenSlotWidget* invenSlotWidget: SlotsWidgets)
	{
		OnSlotWidgetRemoved(invenSlotWidget);
	}
	
	SlotsWidgets.Empty();

	for (const FInvenSlot& CurrentSlot: Inventory->Slots)
	{
		UJCInvenSlotWidget* invenSlotWidget = CreateWidget<UJCInvenSlotWidget>(GetOwningPlayer(), SlotWidgetClass);
		check(invenSlotWidget != nullptr);

		invenSlotWidget->SetSlotData(CurrentSlot, this);

		SlotsWidgets.Add(invenSlotWidget);
		OnSlotWidgetCreated(invenSlotWidget);
	}

	UE_LOG(LogTemp, Warning, TEXT("OnInventoryUpdated()"));
}

void UJCInvenGridWidget::OnInventoryWeightChanged()
{
	SetWeight(Inventory->CurrentWeight, Inventory->MaxWeight);
}

void UJCInvenGridWidget::NativeOnInventoryDataReceived()
{
	// if (Inventory == nullptr)
	// {
	// 	return;
	// }
	
	if (!Inventory->OnInventoryUpdated.IsAlreadyBound(this, &ThisClass::OnInventoryUpdated))
	{
		Inventory->OnInventoryUpdated.AddDynamic(this, &ThisClass::OnInventoryUpdated);
	}

	if (!Inventory->OnWeightChanged.IsAlreadyBound(this, &ThisClass::OnInventoryWeightChanged))
	{
		Inventory->OnWeightChanged.AddDynamic(this, &ThisClass::OnInventoryWeightChanged);
	}
	
	CellsWidgets.Empty();
	
	for (const FInvenPoint2D& Cell: Inventory->Cells)
	{
		UJCInvenCellWidget* invenCellWidget = CreateWidget<UJCInvenCellWidget>(GetOwningPlayer(), InvenCellWidgetClass);
		check(invenCellWidget != nullptr);

		invenCellWidget->SetCellData(Cell, Inventory->CellSize, this);
		
		CellsWidgets.Add(invenCellWidget);
		OnCellWidgetCreated(invenCellWidget);
	}

	SlotsWidgets.Empty();

	for (const FInvenSlot& CurrentSlot: Inventory->Slots)
	{
		UJCInvenSlotWidget* invenSlotWidget = CreateWidget<UJCInvenSlotWidget>(GetOwningPlayer(), SlotWidgetClass);
		check(invenSlotWidget != nullptr);

		invenSlotWidget->SetSlotData(CurrentSlot, this);

		SlotsWidgets.Add(invenSlotWidget);
		OnSlotWidgetCreated(invenSlotWidget);
	}

	SetWeight(Inventory->CurrentWeight, Inventory->MaxWeight);
}

int32 UJCInvenGridWidget::GetCellIndex(const FInvenPoint2D& Coordinates)
{
	int32 Index = -1;
	for (const UJCInvenCellWidget* Cell: CellsWidgets)
	{
		Index++;
		if (Cell->Coordinates == Coordinates)
		{
			return Index;
		}
	}

	return INDEX_NONE;
}
