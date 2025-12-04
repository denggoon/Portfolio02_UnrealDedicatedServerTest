#pragma once

#include "CoreMinimal.h"

#include "JCInventoryStructLibrary.generated.h"

class UJCInventoryComponent;
class UJCInvenItemInstance;
class AJCGameItemBase;
class UJCItemData_Inventory;
class UJCItemData_EquipBase;
//class AJCWeaponBase;

/**
 * Delegates
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FInventoryEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FInventoryItemEvent, UJCItemData_Inventory*, _invenItemData, int32, _quantity);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FInventoryEquipmentEvent, UJCItemData_EquipBase*, _equipItemData, uint8, _equipSlotNo, int32, _quantity);

/**
 * Point2D 
 */
USTRUCT(BlueprintType)
struct  FInvenPoint2D
{
	GENERATED_BODY()

	FInvenPoint2D()
	{
		X = 0;
		Y = 0;
	}

	FInvenPoint2D(const int32 InX, const int32 InY)
	{
		X = InX;
		Y = InY;
	}
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = 0, UIMin = 0))
	int32 X;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = 0, UIMin = 0))
	int32 Y;

	bool operator == (const FInvenPoint2D& Other) const
	{
		return Other.X == X && Other.Y == Y;
	}

	FInvenPoint2D operator + (const FInvenPoint2D& Other) const
	{
		return FInvenPoint2D(Other.X + X, Other.Y + Y);
	}

	bool operator > (const FInvenPoint2D& Other) const
	{
		return Other.X > X && Other.Y > Y;
	}

	bool operator >= (const FInvenPoint2D& Other) const
	{
		return Other.X >= X && Other.Y >= Y;
	}

	bool operator < (const FInvenPoint2D& Other) const
	{
		return (Other.X < X && Other.Y < Y);
	}

	bool operator <= (const FInvenPoint2D& Other) const
	{
		return (Other.X <= X && Other.Y <= Y);
	}
};

/**
 * Slot
 */
USTRUCT(BlueprintType)
struct  FInvenSlot 
{
	GENERATED_BODY()

	FInvenSlot()
	{
		OwnerInventory = nullptr;
		ItemInstance = nullptr;
		Quantity = 0;
	}

	FInvenSlot(UJCInvenItemInstance* _invenItemInstance, const int32 _quantity , UJCInventoryComponent* _ownerInventory)
	{
		OwnerInventory = _ownerInventory;
		ItemInstance = _invenItemInstance;
		Quantity = _quantity;
	}

	UPROPERTY(BlueprintReadOnly)
	UJCInvenItemInstance* ItemInstance;

	UPROPERTY(BlueprintReadOnly)
	int32 Quantity;

	UPROPERTY(BlueprintReadOnly)
	UJCInventoryComponent* OwnerInventory;


	bool operator == (const FInvenSlot& Other) const
	{
		return Other.ItemInstance == ItemInstance && Other.Quantity == Quantity;
	}

	bool operator != (const FInvenSlot& Other) const
	{
		return Other.ItemInstance != ItemInstance && Other.Quantity != Quantity;
	}
	
	bool IsOnMaxStackSize() const;
	int32 GetMissingStackQuantity() const;

	void SetQuantity(int32 _quantity);
	void UpdateQuantity(int32 _quantity);

	void EmptyData(UJCInventoryComponent* _ownerInventory = nullptr);

	bool IsEmpty() const;
	bool IsOccupied() const;
	bool IsValidSlot() const;
	
};

/**
 * Startup Item
 */
USTRUCT(BlueprintType)
struct  FStartupInvenItem
{
	GENERATED_BODY()

	FStartupInvenItem()
	{
		StartItem = nullptr;
		Quantity = 0;
	}

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<AJCGameItemBase> StartItem;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = 0, UIMin = 0))
	int32 Quantity;

	bool operator == (const FStartupInvenItem& Other) const;

	bool operator != (const FStartupInvenItem& Other) const;
	
};

/**
 * InventoryType
 */
UENUM(BlueprintType)
enum class ETargetInventoryType : uint8
{
	None								UMETA(DisplayName = "None"),
	Stash								UMETA(DisplayName = "Stash"),
	ItemContainer						UMETA(DisplayName = "ItemContainer"),
	NPC									UMETA(DisplayName = "NPC"),
	Player								UMETA(DisplayName = "Player"),

};

/**
 * ItemType
 */
UENUM(BlueprintType)
enum class EInvenItemType : uint8
{
	None								UMETA(DisplayName = "None"),
	Equipment							UMETA(DisplayName = "Equipment"),
	Consumable							UMETA(DisplayName = "Consumable"),
	Ammunition							UMETA(DisplayName = "Ammunition"),
	ItemContainer						UMETA(DisplayName = "ItemContainer"),
};

/**
 * Startup Item
 */
USTRUCT(BlueprintType)
struct  FInvenEquipmentSlot
{
	GENERATED_BODY()

	FInvenEquipmentSlot()
	{
		EquipSlotNo = 0;
		Data = FInvenSlot();
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 EquipSlotNo;
	
	UPROPERTY(BlueprintReadWrite)
	FInvenSlot Data;
	
	bool operator == (const FInvenEquipmentSlot& Other) const
	{
		return Other.Data == Data && Other.EquipSlotNo == EquipSlotNo;
	}

	bool operator != (const FInvenEquipmentSlot& Other) const
	{
		return Other.Data != Data && Other.EquipSlotNo != EquipSlotNo;
	}

	bool IsValidSlot() const
	{
		return EquipSlotNo != 0;
	}
};

USTRUCT()
struct  FItemInstanceSerialize
{
	GENERATED_BODY()

	FItemInstanceSerialize()
	{
	}

	UPROPERTY()
	TArray<FSoftObjectPath> DataArrPaths;

	UPROPERTY()
	FInvenPoint2D TopLeftCoordinates;

	UPROPERTY()
	TArray<FInvenPoint2D> SizeInCells;

	UPROPERTY()
	FInvenPoint2D Size;

	UPROPERTY()
	uint8 bIsRotated : 1;
};

USTRUCT()
struct  FInventorySerialize
{
	GENERATED_BODY()

	FInventorySerialize()
	{
	}

	UPROPERTY()
	TArray<FInvenSlot> InvenItemSlots;

	UPROPERTY()
	TArray<FItemInstanceSerialize> InvenItemInstanceSerializeArr;

	UPROPERTY()
	int32 Money;
};


UENUM(BlueprintType)
enum class EItemGrade: uint8
{
	NONE,
	COMMON,
	UNCOMMON,
	RARE,
	HEROIC,
	LEGENDARY,
	UNIQUE
};

 USTRUCT()
 struct  FEquipmentSlotSerialize
 {
	 GENERATED_BODY()

		 FEquipmentSlotSerialize()
	 {
	 }

	 //WeaponBase->AJCGameItemBase로 바꾸는데 필요한 데이터 임시적으로 추가
	 UPROPERTY()
	 TArray<TSubclassOf<AJCGameItemBase>> DefaultWeaponsSerialize;
 };

const uint8 EQUIP_INVEN_SLOT_NO_NONE = 0;
const uint8 EQUIP_INVEN_SLOT_MELEE = 3;
const uint8 EQUIP_INVEN_SLOT_QUICKSLOT_START = 4;
const uint8 EQUIP_INVEN_SLOT_QUICKSLOT_END = 10;

//USTRUCT(BlueprintType)
//struct FInventoryRulesForMode
//{
//	GENERATED_BODY()
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (ToolTip = "이 모드에서는 항상 인벤토리 상황을 저장하는가?"))
//	bool AlwaysSaveInventory;
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (ToolTip = "이 모드에서는 항상 장착 상황을 저장하는가?"))
//	bool AlwaysSaveEquipStatus;
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (ToolTip = "이 모드에서는 캠프로부터 인벤상황을 가지고 오는가?"))
//	bool LoadInvenStatusFromCamp;
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (ToolTip = "이 모드에서는 캠프로부터 장착상황을 가지고 오는가?"))
//	bool LoadEquipStatusFromCamp;
//
//	FInventoryRulesForMode()
//	{
//		AlwaysSaveInventory = true;
//		AlwaysSaveEquipStatus = true;
//		LoadInvenStatusFromCamp = true;
//		LoadEquipStatusFromCamp = true;
//	}
//};