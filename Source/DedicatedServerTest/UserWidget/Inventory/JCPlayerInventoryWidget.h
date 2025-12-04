// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UserWidget/JCUserWidget.h"
#include "../../Item/InventorySystem/JCInventoryStructLibrary.h"
#include "JCPlayerInventoryWidget.generated.h"

/**
 * 
 */

 class UJCInvenGridWidget;
 class UTexture2D;

UCLASS()
class DEDICATEDSERVERTEST_API UJCPlayerInventoryWidget : public UJCUserWidget
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TArray<UJCInvenGridWidget*> GridWidgets;

public:

	TArray<UJCInvenGridWidget*>& GetGridWidgets() { return GridWidgets; }

	UFUNCTION(BlueprintCallable)
	void SetSelectedTeamIndex(uint8 _index);

	UFUNCTION(BlueprintCallable)
	void SetSelectedSkinIndex(int _index);
	UFUNCTION(BlueprintImplementableEvent)
	void ShowInvenItemInfo(bool _visible, FInvenSlot _invenSlot);

	UFUNCTION(BlueprintImplementableEvent)
	void ShowEquipItemInfo(bool _visible, FInvenEquipmentSlot _equipSlot);

	// 멀티 플레이시 현재 데스크탑 이름을 NickName 으로 사용하던것을 임시로 입력해서 사용한다...
	UFUNCTION(BlueprintCallable)
	void SetPlayerNickName(FString NickName);
};
