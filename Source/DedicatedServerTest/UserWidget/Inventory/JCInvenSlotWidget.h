// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item/InventorySystem/JCInventoryComponent.h"
#include "UserWidget/JCUserWidget.h"
#include "JCInvenSlotWidget.generated.h"

class UJCInvenGridWidget;
class UJCInvenDraggedSlotWidget;

/**
 * UJCInvenSlotWidget
 */
UCLASS()
class DEDICATEDSERVERTEST_API UJCInvenSlotWidget : public UJCUserWidget
{
	GENERATED_BODY()

public:

	UJCInvenSlotWidget(const FObjectInitializer& ObjectInitializer);


	UFUNCTION(BlueprintCallable, Category = "Slot")
	void SetSlotData(const FInvenSlot& InInventorySlot, UJCInvenGridWidget* InParentWidget);

	UFUNCTION(BlueprintImplementableEvent, Category = "Slot")
	void OnSlotDataReceived();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Slot")
	void SetSlotSize(const float NewSize);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Slot")
	void SetSlotColor(const FSlateBrush& NewColor);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Slot")
	void OnDragStarted();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Slot")
	void OnDragCompleted(bool bCancelled);

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	virtual FReply NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	void NativeOnSlotLeftClick();
	void NativeOnSlotRightClick();
	

	UFUNCTION(BlueprintImplementableEvent, Category = "Slot")
	void OnSlotRightClick();

	UFUNCTION(BlueprintImplementableEvent, Category = "Slot")
	void OnSlotLeftClick();

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Slot")
	UJCInvenGridWidget* ParentWidget;
	
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Slot")
	FInvenSlot InventorySlot;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Slot")
	FSlateBrush DefaultColor;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Slot")
	FSlateBrush HoveredColor;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Slot")
	FSlateBrush ClickedColor;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Slot")
	FSlateBrush LastStateColor;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Slot")
	uint8 bMouseWasDragging : 1;
	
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
