// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item/Data/JCItemDataBase.h"
#include "Library/JCEnumLibrary.h"
#include "JCItemData_EquipBase.generated.h"

/**
 * 
 */
class AJCGameItemBase;

UCLASS()
class DEDICATEDSERVERTEST_API UJCItemData_EquipBase : public UJCItemDataBase
{
	GENERATED_BODY()

public:

	

	//WeaponBase->AJCGameItemBase로 바꾸는데 필요한 데이터 임시적으로 추가
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AJCGameItemBase> ItemBaseSubclassToEquip;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ToolTip = "무기 인경우, WeaponType을 정합니다. 무기가 아니지만 장착할수 있는경우 None으로 설정."))
	EWeaponType WeaponType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ToolTip = "장착 슬롯에서 사용할 Image"))
	FSlateBrush ImageEquip;
};
