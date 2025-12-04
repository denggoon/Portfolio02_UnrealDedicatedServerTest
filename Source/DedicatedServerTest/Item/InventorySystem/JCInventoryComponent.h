// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Library/JCEnumLibrary.h"
//#include "Library/JCStructLibrary.h"
#include "JCInventoryStructLibrary.h"
#include "JCInventoryComponent.generated.h"

class UJCItemDefinitionBase;
class UJCItemData_Inventory;
class UJCItemData_EquipBase;
class UJCInvenItemInstance;
class UJCInventoryComponent;
class UJCInvenGridWidget;
class AJCGameItemBase;
class IJCCanInteractActor;

class AJCPlayerController;
class AJCCharacter;
class UJCSaveGameInventoryOffline;
class UJCInvenSlotWidget;
class UJCInvenEquipmentSlotWidget;

/**
 * UJCInventoryComponent
 */
UCLASS(Abstract, Blueprintable, BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DEDICATEDSERVERTEST_API UJCInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	
	UJCInventoryComponent();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual bool ReplicateSubobjects(class UActorChannel *Channel, class FOutBunch *Bunch, FReplicationFlags *RepFlags) override;

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	UJCInvenItemInstance* CreateItemInstance(const TArray<UJCItemDataBase*>& _itemDataArr);

	UFUNCTION(BlueprintCallable, meta = (DeterminesOutputType = _ItemDataClass))
	UJCItemDataBase* FindItemDataByClass(TSubclassOf<UJCItemDataBase> _ItemDataClass, const TArray<UJCItemDataBase*>& _itemDataArr)const;

	template <typename ResultClass>
	ResultClass* FindItemDataByClass(const TArray<UJCItemDataBase*>& _itemDataArr) const
	{
		return (ResultClass*)FindItemDataByClass(ResultClass::StaticClass(), _itemDataArr);
	}

	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool IsWithinBoundaries(const FInvenPoint2D& Coordinates) const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool IsFreeCell(const FInvenPoint2D& Coordinates);
	
	UFUNCTION(BlueprintPure, Category = "Inventory", meta =(AutoCreateRefTerm = "_sourceCoordinates"))
	bool DoesItemFit(const UJCInvenItemInstance* _sourceItemInstance, const FInvenPoint2D& _targetCoordinates);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	FInvenPoint2D GetFreeCell();
	
	UFUNCTION(BlueprintPure, Category = "Inventory")
	FInvenPoint2D GetFreeCellWhereItemCanFit(const UJCInvenItemInstance* _sourceItemInstance);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool IsFull() const;
	
	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool DoesItemExist(const UJCItemData_Inventory* _invenItemData);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 CountItemQuantity(const UJCItemData_Inventory* _invenItemData);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	FInvenSlot GetSlotByCoordinates(const FInvenPoint2D& Coordinates, const UJCInvenItemInstance* _itemInstanceToExclude = nullptr);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetSlotIndexByCoordinates(const FInvenPoint2D& Coordinates, const UJCInvenItemInstance* _itemInstanceToExclude = nullptr);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool CanCarryItem(const UJCItemData_Inventory* _invenItemData, const int32 _quantity) const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void Initialize();

	UFUNCTION()
	void InitializeOnPossess();

	/** Loot Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* LootAction;

	/** Toggle Inventory Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* ToggleInventoryAction;

	UFUNCTION(Server, Reliable)
	void ServerRequestLoot();

	UFUNCTION()
	void Loot();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void UpdateWeaponInventory();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void AddStartupItems();
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddNewItem(TArray<UJCItemDataBase*>& _itemDataArr, const int32 _quantity, int32& _addedQuantity, bool _usePreferredCoordinates = false, FInvenPoint2D _preferredCoordinates = FInvenPoint2D(), bool _isRotated = false);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddExistingItem(UJCInvenItemInstance* ItemInstance, int32 _quantity, int32& _addedQuantity, bool _usePreferredCoordinates = false, FInvenPoint2D _preferredCoordinates = FInvenPoint2D());
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItem(UJCItemData_Inventory* _invenItemData, int32 _quantity, int32& _removedQuantity);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItemOnSlot(const FInvenSlot& Slot, int32 _quantity, int32& _removedQuantity);

public: //Client > Server RPC 요청은 Owner 밖에 할수 없기 때문에, 내것이 아닌 다른 인벤토리에 무언가를 하게 하려면 클라 > 내 인벤토리로 RPC 호출 > 서버 환경에서 다른 인벤토리에게 행동 요청 순으로 요청해야한다.
	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Inventory")
	void ServerMoveItemOnSlot(UJCInventoryComponent* _executingInventory, FInvenPoint2D _coordinates, const FInvenPoint2D& _destination, bool _isRotated = false);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Inventory")
	void ServerStackItemStackOnSlot(UJCInventoryComponent* _executingInventory, FInvenPoint2D _coordinates, const FInvenPoint2D& Destination, int32 _quantity);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Inventory")
	void ServerEquipItemOnSlot(UJCInventoryComponent* _executingInventory, FInvenPoint2D _coordinates, UJCInventoryComponent* _sourceInventory, uint8 _equipSlotNo, bool _isSwap = false, uint8 _sourceEquipSlotNo = 0);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Inventory")
	void ServerUnequipItem(UJCInventoryComponent* _executingInventory, uint8 _equipSlotNo, UJCInventoryComponent* _targetInventory, bool _usePreferredCoordinates, FInvenPoint2D _preferredCoordinates, bool _isRotated = false);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Inventory")
	void ServerDropItemOnSlot(UJCInventoryComponent* _executingInventory, FInvenPoint2D _coordinates, uint8 _equipSlotNo = 0);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Inventory")
	void ServerTransferItemOnSlot(UJCInventoryComponent* _executingInventory, FInvenPoint2D _coordinates, UJCInventoryComponent* _targetInventory, bool _isStack, bool _usePreferredCoordinates, FInvenPoint2D _preferredCoordinates, bool _isRotated = false);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Inventory")
	void ServerUseItemOnSlot(FInvenPoint2D _coordinates); //내 인벤에 있는 아이템만 사용할수 있기 때문에 별도의 _executingInventory가 존재 하지 않음.
		
	FTimerHandle ItemConsumeTimerHandle;
	
	UFUNCTION(Client, Reliable, BlueprintCallable, Category = "Inventory")
	void ClientNotifyItemWaitingForDelayBeforeUse(UJCItemData_Inventory* _itemDataInven, int32 _quantity);

	FTimerHandle DetectItemCancelTickTimerHandle;

	bool IsLootingInProgress = false; //상자를 루팅중인가?

	UFUNCTION()
	void DetectCancelItemUseTick();

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Inventory")
	void ServerCancelCurrentReadyToUseItemOnSlot(); //사용 대기중인 아이템을 취소 시키는 요청

	UFUNCTION()
	void PreUseItemOnSlot(FInvenSlot _slot); //UseItemOnSlot을 사용하기 전에 해야할 일을 수행하는 함수


public:
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool MoveItemOnSlot(FInvenPoint2D _coordinates, const FInvenPoint2D& _destination, bool _isRotated = false);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void StackItemStackOnSlot(FInvenPoint2D _coordinates, const FInvenPoint2D& Destination, int32 _quantity);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool EquipItemOnSlot(FInvenPoint2D _coordinates, UJCInventoryComponent* _sourceInventory, uint8 _equipSlotNo, bool _isSwap = false, uint8 _sourceEquipSlotNo = 0);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool UnequipItem(uint8 _equipSlotNo, UJCInventoryComponent* _targetInventory, bool _usePreferredCoordinates, FInvenPoint2D _preferredCoordinates, bool _isRotated);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool DropItemOnSlot(FInvenPoint2D _coordinates, uint8 _equipSlotNo = 0);

	AJCGameItemBase* ExecuteDropItemPhysics_Player(APlayerController* _PC, const FInvenSlot _DataCopy);
	AJCGameItemBase* ExecuteDropItemPhysics_ItemContainer(const FInvenSlot _DataCopy);
	AJCGameItemBase* CheckDropItemVector(FVector _startVector, FVector _endVector, AActor* _ownerActor, const FInvenSlot _dataCopy);


	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool TransferItemOnSlot(FInvenPoint2D _coordinates, UJCInventoryComponent* _targetInventory, bool _isStack, bool _usePreferredCoordinates, FInvenPoint2D _preferredCoordinates, bool _isRotated);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool LootItem(class AJCGameItemBase* _gameItem, int32& _lootedQuantity);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SpawnItem(TArray<UJCItemDataBase*>& _itemDataArr, const int32 _quantity, const FTransform& Transform);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void UseItemOnSlot(FInvenSlot Slot);//(const FInvenSlot& Slot);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool SetMoney(int32 _value);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddMoney(int32 _value);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveMoney(int32 _value);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetMoney();

	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool IsValidEquipmentSlots();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetEmptyEquipmentSlotNo();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetEmptyEquipmentQuickSlotNo();

	UFUNCTION(BlueprintPure, Category = "Inventory")
	FInvenEquipmentSlot GetEquipmentSlotByType(uint8 _equipSlotNo);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetEquipmentSlotIndexByType(uint8 _equipSlotNo);


	/** Internal functions used in native code (c++ only) */
	bool AddExistingItem_Internal(const UJCInvenItemInstance* _invenItemInstance, int32 _quantity, int32& _addedQuantity);
	// void RemoveItemOnSlot_Internal();
	// void RemoveItem_Internal();
	
	UFUNCTION()
	void SetOverlappedCanInteractActor(TScriptInterface<IJCCanInteractActor> _overlappedCanInteractActor, bool _overlap);

	//가까운 아이템 기준으로 Sort - 불필요 할 시 삭제
	UFUNCTION()
	void SortOverlappedCanInteractActor();

	UFUNCTION()
	void ExecuteInteractFunction(TScriptInterface<IJCCanInteractActor> _OverlappedCanInteractActor);


	//임시

	//UFUNCTION(Client, Reliable)
	//void ClientResetMapingContext(AJCCharacter* _playerCharBase);
	//void ResetMapingContext(AJCCharacter* _playerCharBase);

	UFUNCTION()
	void OnRep_OverlappedCanInteractActor(TArray<TScriptInterface<IJCCanInteractActor>> _lastCanInteractActor);

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Inventory Initialized"), Category = "Inventory")
	void K2_OnInventoryInitialized();

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Money Changed"), Category = "Inventory")
	void K2_OnMoneyChanged();

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Inventory Updated"), Category = "Inventory")
	void K2_OnInventoryUpdated();

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Inventory Insufficient Space"), Category = "Inventory")
	void K2_OnInventoryInsufficientSpace();

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Inventory Weight Changed"), Category = "Inventory")
	void K2_OnInventoryWeightChanged();

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Inventory Item Added"), Category = "Inventory")
	void K2_OnInventoryItemAdded(UJCItemData_Inventory* _invenItemData, int32 _quantity);

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Inventory Item Removed"), Category = "Inventory")
	void K2_OnInventoryItemRemoved(UJCItemData_Inventory* _invenItemData, int32 _quantity);

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Equip Slots Updated"), Category = "Inventory")
	void K2_OnEquipSlotsUpdated();

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Inventory Item Equipped"), Category = "Inventory")
	void K2_OnInventoryItemEquipped(UJCItemData_EquipBase* _equipItemData, uint8 _equipSlotNo, int32 _quantity);
	
	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Inventory Item Unequipped"), Category = "Inventory")
	void K2_OnInventoryItemUnequipped(UJCItemData_EquipBase* _equipItemData, uint8 _equipSlotNo, int32 _quantity);

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Inventory Item Used"), Category = "Inventory")
	void K2_OnInventoryItemUsed(UJCItemData_Inventory* _invenItemData, int32 _quantity);


public:
	UPROPERTY(Replicated, EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	ETargetInventoryType TargetInventoryType;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	UJCInvenGridWidget* GridWidget;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	FInvenPoint2D GridSize;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadOnly, meta = (ClampMin = 1.0f, UIMin = 1.0f), Category = "Inventory")
	float CellSize;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Inventory")
	TArray<FInvenPoint2D> Cells;

	UPROPERTY(Replicated, BlueprintReadOnly, ReplicatedUsing = OnRep_Slots, Category = "Inventory")
	TArray<FInvenSlot> Slots;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Inventory")
	float CurrentWeight;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	uint8 bUseScaledMaxWeight : 1;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadOnly, meta = (ClampMin = 1.0f, UIMin = 1.0f, EditCondition = "!bUseScaledMaxWeight"), Category = "Inventory")
	float MaxWeight;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = 0, UIMin = 0), Category = "Inventory")
	int32 DefaultMoney;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = 1, UIMin = 1), Category = "Inventory")
	float PickupSpawnRadiusFromPlayer;

	UPROPERTY(Replicated, BlueprintReadWrite, meta = (ClampMin = 0, UIMin = 0), Category = "Inventory")
	int32 Money;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FStartupInvenItem> StartupItems;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	int32 EquipSlotNo;

	UPROPERTY(Replicated, BlueprintReadOnly, ReplicatedUsing = OnRep_EquipmentSlots, Category = "Inventory")
	TArray<FInvenEquipmentSlot> EquipmentSlots;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	bool IsDropItemPhysicsOn;

	UPROPERTY(ReplicatedUsing = OnRep_OverlappedCanInteractActor)
	TArray<TScriptInterface<IJCCanInteractActor>> OverlappedCanInteractActorArr;

	UPROPERTY(Replicated)
	TScriptInterface<IJCCanInteractActor> CanTraceRootActor;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory")
	float InteractDelayTime;

	UPROPERTY(BlueprintAssignable)	
	FInventoryEvent OnInventoryInitialized;

	UPROPERTY(BlueprintAssignable)	
	FInventoryEvent OnInventoryUpdated;

	UPROPERTY(BlueprintAssignable)	
	FInventoryEvent OnInsufficientSpace;

	UPROPERTY(BlueprintAssignable)	
	FInventoryEvent OnWeightChanged;

	UPROPERTY(BlueprintAssignable)	
	FInventoryItemEvent OnItemAdded;

	UPROPERTY(BlueprintAssignable)	
	FInventoryItemEvent OnItemRemoved;

	UPROPERTY(BlueprintAssignable)
	FInventoryEvent OnMoneyChanged;

	UPROPERTY(BlueprintAssignable)	
	FInventoryEvent OnEquipSlotsUpdated;

	UPROPERTY(BlueprintAssignable)
	FInventoryEquipmentEvent OnItemEquipped;

	UPROPERTY(BlueprintAssignable)
	FInventoryEquipmentEvent OnItemUnequipped;

	UPROPERTY(BlueprintAssignable)
	FInventoryItemEvent OnItemUsed;

public:
	
	void NotifyInventoryInitialized();

	UFUNCTION(Client, Reliable)
	void ClientNotifyInventoryInitialized();

	void NotifyInventoryUpdated();

	UFUNCTION()
	void OnRep_Slots();
		
	void NotifyInventoryInsufficientSpace();

	UFUNCTION(Client, Reliable)
	void ClientNotifyInventoryInsufficientSpace();

	void NotifyInventoryWeightChanged();
	UFUNCTION(Client, Reliable)
	void ClientNotifyInventoryWeightChanged(float _weight);

	void NotifyInventoryItemAdded(UJCItemData_Inventory* _invenItemData, int32 _quantity);

	UFUNCTION(Client, Reliable)
	void ClientNotifyInventoryItemAdded(UJCItemData_Inventory* _invenItemData, int32 _quantity);

	void NotifyInventoryItemRemoved(UJCItemData_Inventory* _invenItemData, int32 _quantity);

	UFUNCTION(Client, Reliable)
	void ClientNotifyInventoryItemRemoved(UJCItemData_Inventory* _invenItemData, int32 _quantity);

	void NotifyMoneyChanged();

	UFUNCTION(Client, Reliable)
	void ClientNotifyMoneyChanged(int _money);

	void NotifyEquipSlotsUpdated();

	UFUNCTION()
	void OnRep_EquipmentSlots();

	void NotifyInventoryItemEquipped(UJCItemData_EquipBase* _invenItemData, uint8 _equipSlotNo, int32 _quantity);

	UFUNCTION(Client, Reliable)
	void ClientNotifyInventoryItemEquipped(UJCItemData_EquipBase* _invenItemData, uint8 _equipSlotNo, int32 _quantity);

	void NotifyInventoryItemUnequipped(UJCItemData_EquipBase* _invenItemData, uint8 _equipSlotNo, int32 _quantity);

	UFUNCTION(Client, Reliable)
	void ClientNotifyInventoryItemUnequipped(UJCItemData_EquipBase* _invenItemData, uint8 _equipSlotNo, int32 _quantity);

	void NotifyInventoryItemUsed(UJCItemData_Inventory* _invenItemData, int32 _quantity);

	UFUNCTION(Client, Reliable)
	void ClientNotifyInventoryItemUsed(UJCItemData_Inventory* _invenItemData, int32 _quantity);

	UFUNCTION(Client, Reliable)
	void ClientInventoryDelayOpenUI(float _delayTime);

	UFUNCTION(Client, Reliable)
	void Client_ChangeCanTraceRootActor(bool _Flag);

	//CanTraceRootActor이 한 프레임 늦게 변경되기 때문에 추가
	UFUNCTION(Client, Reliable)
	void Client_SetTraceOverlayMaterial(const TScriptInterface<IJCCanInteractActor>& _canTraceRootActor, bool _Flag);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastForceUpdateSlotCoordinatesAtIndex(int32 _index, FInvenPoint2D _coordinates, bool _isRotated);

public:

	UFUNCTION(BlueprintCallable)
	void RegisterGrid(UJCInvenGridWidget* _gridWidget);
	
public:

	UPROPERTY()
	AJCPlayerController* OwningPlayerController;

	UPROPERTY()
	AJCCharacter* OwningPlayerCharacterBase;

	//void TryLoot();
	//
	//void ExecuteLootGameItem(AJCGameItemBase* _itemBase);
	//
	//void ExecuteLootCharacter();


	UFUNCTION(Client, Reliable)
	void ClientOnLootToggle(UJCInventoryComponent* _targetInventory);
	
	UFUNCTION(Client, Reliable)
	void ClientOnLoot(bool _flag);

	UFUNCTION(Client, Reliable)
	void ClientToggleInteractText(bool _flag);

private:

	UFUNCTION()
	void ApplyGameplayEffectFromInvenItemData_Acquire(UJCItemData_Inventory* _invenItemData, int32 _quantity);

	UFUNCTION()
	void RemoveGameplayEffectFromInvenItemData_Acquire(UJCItemData_Inventory* _invenItemData, int32 _quantity);

	UFUNCTION()
	void ApplyGameplayEffectFromInvenItemData_Used(UJCItemData_Inventory* _invenItemData, int32 _quantity);

	UFUNCTION()
	void RemoveGameplayEffectFromInvenItemData_Used(UJCItemData_Inventory* _invenItemData, int32 _quantity);

public:

	UFUNCTION(Client, Reliable)
	void ClientRequestSaveCurrentInventorySlots();

	UFUNCTION()
	void SaveCurrentInventorySlotsOffline();

	UFUNCTION(Client, Reliable, BlueprintCallable)
	void ClientRequestDeleteCurrentInventorySlots();

	void DeleteDefaultInventorySlots();

private:

	bool loadingSaveFileComplete = false;
	UFUNCTION()
	bool LoadFromSavedInventorySlotsOffline(UJCSaveGameInventoryOffline*& _loadResult);

	bool ParseInventoryData(FInventorySerialize _inventorySerializeData);

	UFUNCTION()
	void LoadSavedInventoryDataAndSubmitToServer(UJCSaveGameInventoryOffline*& _loadResult);

	UFUNCTION(Server, Reliable)
	void ServerSubmitInventoryData(FInventorySerialize _inventorySerializeData);

	UFUNCTION(Client, Reliable)
	void ClientNotifyPossessionComplete();

public:
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void ToggleInventoryWidget(bool _flag);

	UFUNCTION()
	void OnToggleInventoryWidget();

	bool IsInventoryOpened;

public:
	
	bool IsMappingForInventoryDone = false;
	UFUNCTION()
	void OnInitializeSetupPlayerInputComponent();

};
