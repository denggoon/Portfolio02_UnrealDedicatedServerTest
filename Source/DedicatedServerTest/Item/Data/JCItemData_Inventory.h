// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Item/Data/JCItemDataBase.h"
#include "Item/InventorySystem/JCInventoryStructLibrary.h"
//#include "Item/InventorySystem/JCInventoryComponent.h"

#include "JCItemData_Inventory.generated.h"

class AJCGameItemBase;
class UGameplayEffect;
class UWorld;

UCLASS()
class DEDICATEDSERVERTEST_API UJCItemData_Inventory : public UJCItemDataBase
{
	GENERATED_BODY()

public:

	UJCItemData_Inventory();

	virtual FPrimaryAssetId GetPrimaryAssetId() const override;

	UFUNCTION(BlueprintPure, Category = "JCInvenItem")
	FString GetIdentifierString() const;

	UFUNCTION(BlueprintPure, Category = "JCInvenItem")
	FString GetAssetName() const;

	UFUNCTION(BlueprintPure, Category = "JCInvenItem")
	const FPrimaryAssetType& GetAssetType() const
	{
		return AssetType;
	}

	UFUNCTION(BlueprintPure, Category = "JCInvenItem")
	TArray<FInvenPoint2D> GetSizeInCells() const;

	UFUNCTION(BlueprintPure, Category = "JCInvenItem")
	virtual bool CanBeRotated() const;

	UFUNCTION(BlueprintPure, Category = "JCInvenItem")
	float GetScaledWeight() const;

	//virtual void LoadDataTable(UWorld* World) override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "JCInvenItem")
	FPrimaryAssetType AssetType;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "JCInvenItem")
	FText Name;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "JCInvenItem")
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, Tooltip = "아이템을 표현하는 슬롯에 표시할 이미지"), Category = "JCInvenItem")
	FSlateBrush Image;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "JCInvenItem")
	EInvenItemType ItemType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "JCInvenItem")
	EItemGrade ItemGrade;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, Tooltip = "인벤토리에서 해당 아이템이 생성될때마다 개별 데이터를 저장하기 위해 사용할 클래스"), Category = "JCInvenItem")
	TSubclassOf<UJCInvenItemInstance> InvenItemInstanceClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, Tooltip = "아이템이 인벤토리에 저장되지 않는 경우 여기에 체크"), Category = "JCInvenItem")
	bool bDoesNotStoreOnInventory;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, Tooltip = "드랍이 가능한 아이템인가?"), Category = "JCInvenItem")
	uint8 bCanBeDropped : 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, EditCondition = "bCanBeDropped", Tooltip = "드랍될때 파괴되는 아이템인가?"), Category = "JCInvenItem")
	uint8 bIsDisposedWhenDropped : 1;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, EditCondition = "bCanBeDropped && !bIsDisposedWhenDropped", Tooltip = "드랍될때 레벨에 아이템을 생성하기 위해 사용할 클래스"), Category = "JCInvenItem")
	TSubclassOf<AJCGameItemBase> PickupInstanceClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "JCInvenItem")
	FString UnitPrefix;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "JCInvenItem")
	FString UnitSuffix;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, Tooltip = "스택 가능 여부"), Category = "JCInvenItem")
	uint8 bCanBeStacked : 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, ClampMin = 2, UIMin = 2, EditCondition = "bCanBeStacked"), Category = "JCInvenItem")
	int32 MaxStackSize;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "JCInvenItem")
	FInvenPoint2D Size;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "JCInvenItem")
	uint8 bUseScaledWeight : 1;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, ClampMin = 0.0f, UIMin = 0.0f, EditCondition = "!bUseScaledWeight"), Category = "JCInvenItem")
	float Weight;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, Tooltip = "회전이 가능한 아이템인가?"), Category = "JCInvenItem")
	uint8 bCanBeRotated : 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, EditCondition = "!bCanBeConsumed", Tooltip = "장착이 가능한 아이템 인가?"), Category = "JCInvenItem")
	uint8 bCanBeEquipped : 1;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, EditCondition = "bCanBeEquipped && !bCanBeConsumed"), Category = "JCInvenItem")
	uint8 PrimaryEquipmentSlotNo;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, EditCondition = "!bCanBeEquipped", Tooltip = "사용을 통해 소모할수 있는 아이템인가?"), Category = "JCInvenItem")
	uint8 bCanBeConsumed : 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, EditCondition = "bCanBeConsumed", ClampMin = 1, UIMin = 1), Category = "JCInvenItem")
	int32 ConsumedQuantityPerUsage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, Tooltip = "사용시 소요시간"), Category = "JCInvenItem")
	float ConsumeTime;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, Tooltip = "움직임으로 사용이 캔슬 가능한지?"), Category = "JCInvenItem")
	bool bCanBeCancelledByMovement;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "JCInvenItem")
	FVector PickupStaticMeshScale;

	UPROPERTY(EditAnywhere, Category = "JCInvenItem", meta = (AllowPrivateAccess = "true", ToolTip = "아이템 습득시 플레이어에게 적용될 GameplayEffect"))
	TArray<TSubclassOf<UGameplayEffect>> ItemTagGameplayEffectArrOnAcquire;

	UPROPERTY(EditAnywhere, Category = "JCInvenItem", meta = (AllowPrivateAccess = "true", ToolTip = "아이템 사용시 플레이어에게 적용될 GameplayEffect"))
	TArray<TSubclassOf<UGameplayEffect>> ItemTagGameplayEffectArrOnUse;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, Tooltip = "획득해도 저장되지 않는 아이템인가? (단서와 같은)"), Category = "JCInvenItem")
	bool bCannotSaveOffline;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, Tooltip = "판매시 가격"), Category = "JCInvenItem")
	float PriceSell;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true, Tooltip = "구매시 가격"), Category = "JCInvenItem")
	float PriceBuy;
};
