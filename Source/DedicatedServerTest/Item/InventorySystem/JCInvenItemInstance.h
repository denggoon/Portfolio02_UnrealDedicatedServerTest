// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Item/InventorySystem/JCInventoryStructLibrary.h"
#include "JCInvenItemInstance.generated.h"

class UJCItemDataBase;
class UJCItemData_EquipBase;
class UJCInventoryComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FItemEvent);

/**
 * UJCInvenItemInstance
 */
UCLASS(BlueprintType, Blueprintable)
class DEDICATEDSERVERTEST_API UJCInvenItemInstance : public UObject
{
	GENERATED_BODY()

public:

	UJCInvenItemInstance();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void NativeOnConstruct();

	virtual bool IsSupportedForNetworking() const override { return true; }

	virtual bool ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags);

	UFUNCTION(BlueprintImplementableEvent, Category = "ItemInstance")
	void OnConstruct();
	
public:
	UFUNCTION(BlueprintImplementableEvent, Category = "ItemInstance")
	void OnRotated();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "ItemInstance")
	void OnUsed();

	UFUNCTION(BlueprintCallable, Category = "ItemInstance")
	void Rotate();

	UFUNCTION(BlueprintPure, Category = "ItemInstance")
	bool IsRotated() const;

	UFUNCTION(BlueprintCallable, Category = "ItemInstance")
	void ResetRotation();
	
	void NotifyItemRotated();

public:
	
	//아이템 데이터 오브젝트의 ClassReference를 토대로 Object 반환
	UFUNCTION(BlueprintCallable, meta = (DeterminesOutputType = _ItemDataClass))
	UJCItemDataBase* FindItemDataByClass(TSubclassOf<UJCItemDataBase> _ItemDataClass)const;

	template <typename ResultClass>
	ResultClass* FindItemDataByClass() const
	{
		return (ResultClass*)FindItemDataByClass(ResultClass::StaticClass());
	}


public:

	UPROPERTY(Replicated, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "ItemInstance")
	UJCInventoryComponent* OwnerInventory;

	UPROPERTY(Replicated, EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "ItemInstance")
	TArray<UJCItemDataBase*> ItemDataArr;

	UPROPERTY(Replicated, EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "ItemInstance")
	UJCItemData_Inventory* InvenItemData;

	UPROPERTY(Replicated, EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "ItemInstance")
	UJCItemData_EquipBase* EquipItemData;
	
public:
	UPROPERTY(Replicated, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "ItemInstance")
	FInvenPoint2D TopLeftCoordinates;

	UPROPERTY(Replicated, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "ItemInstance")
	TArray<FInvenPoint2D> SizeInCells;

	UPROPERTY(Replicated, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "ItemInstance")
	FInvenPoint2D Size;

	UPROPERTY(Replicated, BlueprintReadOnly, meta = (AllowPrivateAccess = true), Category = "ItemInstance")
	uint8 bIsRotated : 1;

	UPROPERTY(BlueprintAssignable)
	FItemEvent OnItemRotated;
	
};
