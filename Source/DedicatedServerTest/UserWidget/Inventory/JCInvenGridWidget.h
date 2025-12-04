// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UserWidget/JCUserWidget.h"
#include "Item/InventorySystem/JCInventoryComponent.h"
#include "JCInvenGridWidget.generated.h"

class UJCInvenCellWidget;
class UJCInvenSlotWidget;
class UJCPlayerInventoryWidget;
class UJCInventoryComponent;

/**
 * UJCInvenGridWidget
 */
UCLASS()
class DEDICATEDSERVERTEST_API UJCInvenGridWidget : public UJCUserWidget
{
	GENERATED_BODY()

public:

	UJCInvenGridWidget(const FObjectInitializer& ObjectInitializer);


	void NativeOnInventoryDataReceived();

	int32 GetCellIndex(const FInvenPoint2D& Coordinates);
	
	
	UFUNCTION(BlueprintCallable, Category = "Grid", meta = (DefaultToSelf = "_parentWidget"))
	void SetInventoryData(UJCInventoryComponent* NewInventory, UJCPlayerInventoryWidget* _parentWidget);

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void OnPrePopulateData();

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void OnInventoryDataReceived();

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void OnCellWidgetCreated(UJCInvenCellWidget* Widget);

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void OnSlotWidgetCreated(UJCInvenSlotWidget* Widget);

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void OnSlotWidgetRemoved(UJCInvenSlotWidget* Widget);

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void SetWeight(float CurrentWeight, float MaxWeight);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid")
	TSubclassOf<UJCInvenCellWidget> InvenCellWidgetClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid")
	TSubclassOf<UJCInvenSlotWidget> SlotWidgetClass;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Grid")
	TArray<UJCInvenSlotWidget*> SlotsWidgets;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Grid")
	TArray<UJCInvenCellWidget*> CellsWidgets;

	UPROPERTY(BlueprintReadOnly)
	UJCPlayerInventoryWidget* ParentWidget;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Grid")
	UJCInventoryComponent* Inventory;


	UFUNCTION()
	void OnInventoryUpdated();
	
	UFUNCTION()
	void OnInventoryWeightChanged();
	
};
