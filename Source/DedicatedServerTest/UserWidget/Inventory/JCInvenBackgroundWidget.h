// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UserWidget/JCUserWidget.h"
#include "JCInvenBackgroundWidget.generated.h"

/**
 * UJCInvenBackgroundWidget
 */
UCLASS()
class DEDICATEDSERVERTEST_API UJCInvenBackgroundWidget : public UJCUserWidget
{
	GENERATED_BODY()

public:

	UJCInvenBackgroundWidget(const FObjectInitializer& ObjectInitializer);


	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;	
	
};
