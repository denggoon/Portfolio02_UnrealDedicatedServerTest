// Fill out your copyright notice in the Description page of Project Settings.

#include "JCInvenDraggedSlotWidget.h"

#include "JCInvenCellWidget.h"
#include "JCInvenGridWidget.h"
#include "Item/InventorySystem/JCInvenItemInstance.h"
#include "InputMappingContext.h"
#include "Character/JCCharacter.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

UJCInvenDraggedSlotWidget::UJCInvenDraggedSlotWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	//CurrentInputActionBinding = CurrentInputActionBinding();
	RotateInputAction = TEXT("RotateItem");
}

void UJCInvenDraggedSlotWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UEnhancedInputLocalPlayerSubsystem* subsystem = GetOwningLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (subsystem == nullptr)
	{
		return;
	}

	// Key매핑
	subsystem->AddMappingContext(MappingContextAsset, 0);

	AJCCharacter* playerCharBase = Cast<AJCCharacter>(GetOwningPlayerPawn());

	if (IsValid(playerCharBase))
	{
		UEnhancedInputComponent* inputCmp = Cast<UEnhancedInputComponent>(playerCharBase->InputComponent);
		if (inputCmp != nullptr)
		{
			if(IsValid(InputActionForRotation))
			{
				//CurrentInputActionBinding = 
				inputCmp->BindAction(InputActionForRotation, ETriggerEvent::Triggered, this, &UJCInvenDraggedSlotWidget::OnRotateItem);
			}
		}
	}
}

void UJCInvenDraggedSlotWidget::NativeDestruct()
{
	Super::NativeDestruct();

	UEnhancedInputLocalPlayerSubsystem* subsystem = GetOwningLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (subsystem == nullptr)
	{
		return;
	}

	// Key매핑
	subsystem->RemoveMappingContext(MappingContextAsset);

	AJCCharacter* playerCharBase = Cast<AJCCharacter>(GetOwningPlayerPawn());

	if (IsValid(playerCharBase))
	{
		UInputComponent* inputCmp = Cast<UInputComponent>(playerCharBase->InputComponent);
		if (inputCmp != nullptr)
		{
			if (IsValid(InputActionForRotation))
			{
				inputCmp->ClearBindingsForObject(this);
			}
		}
	}
}

void UJCInvenDraggedSlotWidget::SetDraggedSlotData(const FInvenSlot& InSlot, UJCInvenGridWidget* InParentWidget, const FInvenEquipmentSlot& InEquipSlot, UJCInvenEquipmentWidget* InParentEquipWidget)
{
	InventorySlot = InSlot;

	//InventorySlot.ItemInstance->TopLeftCoordinates = FInvenPoint2D(-1,-1);

	ParentWidget = InParentWidget;

	InventoryEquipSlot = InEquipSlot;
	ParentWidget_Equip = InParentEquipWidget;
	
	OnDraggedSlotDataReceived();
}

void UJCInvenDraggedSlotWidget::OnRotateItem()
{
	if (InventorySlot.ItemInstance->Size.X == 1 && InventorySlot.ItemInstance->Size.Y == 1)
	{
		return;
	}

	for (UJCInvenCellWidget* JCInvenCellWidget: ParentWidget->CellsWidgets)
	{
		JCInvenCellWidget->SetCellColor(JCInvenCellWidget->DefaultColor);
	}
	
	InventorySlot.ItemInstance->Rotate();
	OnDraggedSlotDataReceived();
	OnRotate();
}
