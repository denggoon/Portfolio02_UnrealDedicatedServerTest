// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item/InventorySystem/JCInventoryComponent.h"
#include "UserWidget/JCUserWidget.h"
#include "JCInvenCellWidget.generated.h"

class UJCInvenGridWidget;

/**
 * UJCInvenCellWidget
 */
UCLASS()
class DEDICATEDSERVERTEST_API UJCInvenCellWidget : public UJCUserWidget
{
	GENERATED_BODY()

public:

	UJCInvenCellWidget(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, Category = "Cell")
	void SetCellData(const FInvenPoint2D& InCoordinates, float InSize, UJCInvenGridWidget* InParentWidget);

	UFUNCTION(BlueprintImplementableEvent, Category = "Grid")
	void OnCellDataReceived();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Grid")
	void SetCellColor(const FSlateBrush& NewColor);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Grid")
	void SetCellSize(const float NewSize);

	UFUNCTION()
	void OnItemRotated();
	
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Cell")
	FInvenPoint2D Coordinates;
	
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Cell")
	float CellSize;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Cell")
	UJCInvenGridWidget* ParentWidget;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cell")
	FSlateBrush DefaultColor;
	

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cell")
	FSlateBrush HoveredColor;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cell")
	FSlateBrush ClickedColor;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Cell")
	FSlateBrush LastStateColor;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Cell")
	uint8 bMouseWasDragging : 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cell")
	FSlateBrush ValidPlacementColor;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cell")
	FSlateBrush InvalidPlacementColor;

	UPROPERTY(Transient)
	UDragDropOperation* CachedDragDropOperation;


	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	
};
