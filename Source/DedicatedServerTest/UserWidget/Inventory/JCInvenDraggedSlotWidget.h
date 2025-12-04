// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item/InventorySystem/JCInventoryComponent.h"
#include "UserWidget/JCUserWidget.h"

//#include "Input/JCInputComponent.h"

#include "JCInvenDraggedSlotWidget.generated.h"

class UJCInvenGridWidget;
class UJCInvenEquipmentWidget;
class UInputMappingContext;
class UInputAction;
class UInputMappingContext;

/**
 * UJCInvenDraggedSlotWidget
 */
UCLASS()
class DEDICATEDSERVERTEST_API UJCInvenDraggedSlotWidget : public UJCUserWidget
{
	GENERATED_BODY()

public:

	UJCInvenDraggedSlotWidget(const FObjectInitializer& ObjectInitializer);
	
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	UFUNCTION(BlueprintCallable, Category = "DraggedSlot")
	void SetDraggedSlotData(const FInvenSlot& InSlot, UJCInvenGridWidget* InParentWidget, const FInvenEquipmentSlot& InEquipSlot = FInvenEquipmentSlot(), UJCInvenEquipmentWidget* InParentEquipWidget = nullptr);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "DraggedSlot")
	void OnDraggedSlotDataReceived();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "DraggedSlot")
	void SetDraggedSlotSize(float NewSize);
	
	UFUNCTION(BlueprintImplementableEvent, Category = "DraggedSlot")
	void OnRotate();

	UPROPERTY(Transient, BlueprintReadOnly, Category = "DraggedSlot")
	UJCInvenEquipmentWidget* ParentWidget_Equip;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "DraggedSlot")
	FInvenEquipmentSlot InventoryEquipSlot;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "DraggedSlot")
	UJCInvenGridWidget* ParentWidget;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "DraggedSlot")
	FInvenSlot InventorySlot;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DraggedSlot")
	FName RotateInputAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DraggedSlot")
	FSlateBrush ValidPlacementColor;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DraggedSlot")
	FSlateBrush InvalidPlacementColor;
	
	UFUNCTION(BlueprintCallable)
	void OnRotateItem();
	
	FOnInputAction RotateItemCallback;

	UPROPERTY(EditDefaultsOnly)
	UInputMappingContext* MappingContextAsset;

	UFUNCTION(BlueprintImplementableEvent)
	void AssignCustomEventToDragDropOperation(UDragDropOperation* _operationCreated);

	UPROPERTY(EditDefaultsOnly)
	UInputAction* InputActionForRotation;

	//FEnhancedInputActionEventBinding& CurrentInputActionBinding;
	
};
