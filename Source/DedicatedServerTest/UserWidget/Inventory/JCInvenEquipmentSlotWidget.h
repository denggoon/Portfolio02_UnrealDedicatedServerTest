// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item/InventorySystem/JCInventoryComponent.h"
#include "UserWidget/JCUserWidget.h"
#include "JCInvenEquipmentSlotWidget.generated.h"

/**
 * UJCInvenEquipmentSlotWidget
 */

 class UJCInvenEquipmentWidget;
 class UJCInvenDraggedSlotWidget;
	
UCLASS(BlueprintType)
class DEDICATEDSERVERTEST_API UJCInvenEquipmentSlotWidget : public UJCUserWidget
{
	GENERATED_BODY()

public:

	UJCInvenEquipmentSlotWidget(const FObjectInitializer& ObjectInitializer);

public:

	UFUNCTION(BlueprintCallable, Category = "EquipmentSlot")
	void SetEquipmentSlotData(const FInvenEquipmentSlot& InEquipmentSlot, UJCInvenEquipmentWidget* _equipmentWidget);
	
	UFUNCTION(BlueprintImplementableEvent, Category = "EquipmentSlot")
	void OnEquipmentSlotDataReceived();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Slot")
	void SetSlotColor(const FSlateBrush& NewColor);

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
	virtual void NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	virtual FReply NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	void NativeOnSlotLeftClick();
	void NativeOnSlotRightClick();

	UFUNCTION(BlueprintImplementableEvent, Category = "Slot")
	void OnSlotRightClick();

	UFUNCTION(BlueprintImplementableEvent, Category = "Slot")
	void OnSlotLeftClick();

public:
	UPROPERTY(Transient)
	UDragDropOperation* CachedDragDropOperation;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ExposeOnSpawn = true), Category = "EquipmentSlot")
	uint8 EquipmentSlotNo;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "EquipmentSlot")
	FInvenEquipmentSlot EquipmentSlot;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Slot")
	UJCInvenEquipmentWidget* ParentWidget;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EquipmentSlot")
	FSlateBrush DefaultColor;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EquipmentSlot")
	FSlateBrush HoveredColor;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "EquipmentSlot")
	FSlateBrush ClickedColor;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "EquipmentSlot")
	FSlateBrush LastStateColor;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "EquipmentSlot")
	uint8 bMouseWasDragging : 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cell")
	FSlateBrush ValidPlacementColor;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cell")
	FSlateBrush InvalidPlacementColor;


public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Slot")
	TSubclassOf<UJCInvenDraggedSlotWidget> InvenDraggedSlotWidgetClass;

	UPROPERTY()
	UJCInvenDraggedSlotWidget* CurrentDraggedWidget;

	UPROPERTY()
	UDragDropOperation* CurrentDragDropOperation;

	UFUNCTION()
	void AdjustDraggedWidgetPosition();

	void ClearCurrentDragWidget();
	
};
