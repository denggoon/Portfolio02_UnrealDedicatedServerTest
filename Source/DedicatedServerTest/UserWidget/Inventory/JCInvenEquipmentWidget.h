// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UserWidget/JCUserWidget.h"
#include "JCInvenEquipmentWidget.generated.h"

/**
 * 
 */
 class UJCInventoryComponent;
 class UJCInvenEquipmentSlotWidget;
 class UJCPlayerInventoryWidget;

UCLASS()
class DEDICATEDSERVERTEST_API UJCInvenEquipmentWidget : public UJCUserWidget
{
	GENERATED_BODY()

public:

	UJCInvenEquipmentWidget(const FObjectInitializer& ObjectInitializer);

	void NativeOnInventoryDataReceived();
	
	UFUNCTION(BlueprintCallable, Category = "Grid", meta = (DefaultToSelf = "_parentWidget"))
	void SetInventoryData(UJCInventoryComponent* NewInventory, UJCPlayerInventoryWidget* _parentWidget);

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void OnPrePopulateData();

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void OnInventoryDataReceived();

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void OnEquipSlotWidgetCreated(UJCInvenEquipmentSlotWidget* _equipSlotWidget);

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void OnEquipSlotWidgetRemoved(UJCInvenEquipmentSlotWidget* _equipSlotWidget);

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void SetWeight(float CurrentWeight, float MaxWeight);

	/*UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid")
	TSubclassOf<UJCInvenEquipmentSlotWidget> EquipSlotWidgetClass;*/

	UPROPERTY(BlueprintReadWrite, Category = "Grid")
	TArray<UJCInvenEquipmentSlotWidget*> EquipSlotWidgets;

	UPROPERTY(BlueprintReadOnly)
	UJCPlayerInventoryWidget* ParentWidget;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Grid")
	UJCInventoryComponent* Inventory;


	UFUNCTION()
	void OnEquipSlotsUpdated();
	
	UFUNCTION()
	void OnEquipSlotsWeightChanged();
};
