// Fill out your copyright notice in the Description page of Project Settings.

#include "Item/InventorySystem/JCInventoryComponent.h"
#include "JCInventoryFunctionLibrary.h"
#include "Item/InventorySystem/JCInvenItemInstance.h"
#include "Item/Data/JCItemData_Inventory.h"
#include "Item/Data/JCItemData_EquipBase.h"
#include "Item/JCGameItemBase.h"
#include "Item/JCItemDefinitionBase.h"
#include "Item/FunctionComponent/JCItemComponent_PickUp.h"
#include "Character/JCCharacter.h"

#include "JCLog.h"
#include "Net/UnrealNetwork.h"
#include "PlayerController/JCPlayerController.h"
#include "PlayerState/JCPlayerState.h"

#include "Item/JCCanInteractActor.h"
#include "HUD/JCHUD.h"
#include "UserWidget/JCUserWidget.h"
#include "Character/Components/Interact/JCInteractComponentBase.h"

#include "SaveGame/JCSaveGameInventoryOffline.h"
#include "Kismet/GameplayStatics.h"

#include "Engine/ActorChannel.h"

#include "GameFramework/PawnMovementComponent.h"
#include "Engine/AssetManager.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

#include "GameFramework/Actor.h"

#include "GameplayTagContainer.h"
#include "ActiveGameplayEffectHandle.h"

bool FInvenSlot::IsOnMaxStackSize() const
{
	if (ItemInstance == nullptr)
	{
		return false;
	}

	if (ItemInstance->InvenItemData->bCanBeStacked)
	{
		if (Quantity >= ItemInstance->InvenItemData->MaxStackSize)
		{
			return true;
		}

		return false;
	}

	return false;
}

int32 FInvenSlot::GetMissingStackQuantity() const
{
	if (ItemInstance == nullptr)
	{
		return 0;
	}

	if (ItemInstance->InvenItemData->bCanBeStacked)
	{
		return ItemInstance->InvenItemData->MaxStackSize - Quantity;
	}

	return 0;
}

void FInvenSlot::SetQuantity(const int32 _quantity)
{
	if (ItemInstance == nullptr)
	{
		return;
	}
	
	if (ItemInstance->InvenItemData->bCanBeStacked)
	{
		Quantity = FMath::Clamp(_quantity, 0, ItemInstance->InvenItemData->MaxStackSize);
	}
	else
	{
		Quantity = FMath::Clamp(_quantity, 0, 1);
	}
}

void FInvenSlot::UpdateQuantity(const int32 _quantity)
{
	if (ItemInstance == nullptr)
	{
		return;
	}
	
	if (ItemInstance->InvenItemData->bCanBeStacked)
	{
		Quantity = FMath::Clamp(Quantity + _quantity, 0, ItemInstance->InvenItemData->MaxStackSize);
	}
	else
	{
		Quantity = FMath::Clamp(Quantity + _quantity, 0, 1);
	}
}

void FInvenSlot::EmptyData(UJCInventoryComponent* _ownerInventory)
{
	ItemInstance = nullptr;
	Quantity = 0;
	OwnerInventory = _ownerInventory;
}

bool FInvenSlot::IsEmpty() const
{
	return (ItemInstance == nullptr && Quantity == 0 && OwnerInventory != nullptr);
}

bool FInvenSlot::IsOccupied() const
{
	return (ItemInstance != nullptr && Quantity > 0 && OwnerInventory != nullptr);
}

bool FInvenSlot::IsValidSlot() const
{
	return (OwnerInventory != nullptr && Quantity >= 0);
}

UJCInventoryComponent::UJCInventoryComponent():IsDropItemPhysicsOn(true)
{
	PrimaryComponentTick.bCanEverTick = false;

	SetIsReplicatedByDefault(true);

	GridSize = FInvenPoint2D(1, 1);
	CellSize = 50.0f;
	
	DefaultMoney = 100;
	Money = 0;
	
	CurrentWeight = 0.0f;
	MaxWeight = 0.0f;

	bUseScaledMaxWeight = true;
	PickupSpawnRadiusFromPlayer = 200.0f;
}

bool FStartupInvenItem::operator == (const FStartupInvenItem& Other) const
{
	return Other.StartItem == StartItem && Other.Quantity == Quantity;
}

bool FStartupInvenItem::operator != (const FStartupInvenItem& Other) const
{
	return Other.StartItem != StartItem && Other.Quantity != Quantity;
}

void UJCInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UJCInventoryComponent, TargetInventoryType);
	DOREPLIFETIME(UJCInventoryComponent, GridSize);
	DOREPLIFETIME(UJCInventoryComponent, CellSize);
	DOREPLIFETIME(UJCInventoryComponent, Cells);

	DOREPLIFETIME(UJCInventoryComponent, Slots);

	DOREPLIFETIME(UJCInventoryComponent, CurrentWeight);
	DOREPLIFETIME(UJCInventoryComponent, bUseScaledMaxWeight);
	DOREPLIFETIME(UJCInventoryComponent, MaxWeight);
	DOREPLIFETIME(UJCInventoryComponent, Money);

	DOREPLIFETIME(UJCInventoryComponent, EquipmentSlots);

	DOREPLIFETIME(UJCInventoryComponent, OverlappedCanInteractActorArr);
	DOREPLIFETIME(UJCInventoryComponent, CanTraceRootActor);
}

bool UJCInventoryComponent::ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags)
{
	bool isSomethingReplicated = Super::ReplicateSubobjects(Channel, Bunch, RepFlags);

	for (const FInvenSlot& invenSlot : Slots)
	{
		isSomethingReplicated |= Channel->ReplicateSubobject(invenSlot.ItemInstance, *Bunch, *RepFlags);
	}

	for (const FInvenEquipmentSlot& equipSlot : EquipmentSlots)
	{
		isSomethingReplicated |= Channel->ReplicateSubobject(equipSlot.Data.ItemInstance, *Bunch, *RepFlags);
	}

	return isSomethingReplicated;
}

void UJCInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	Initialize();
}

UJCInvenItemInstance* UJCInventoryComponent::CreateItemInstance(const TArray<UJCItemDataBase*>& _itemDataArr)
{
	if (_itemDataArr.IsEmpty())
	{
		return nullptr;
	}

	UJCItemData_Inventory* itemData_Inventory = FindItemDataByClass<UJCItemData_Inventory>(_itemDataArr);

	if (!IsValid(itemData_Inventory))
	{
		return nullptr;
	}

	UJCInvenItemInstance* ItemInstance = NewObject<UJCInvenItemInstance>(GetOwner(), itemData_Inventory->InvenItemInstanceClass);
	check(ItemInstance != nullptr);

	ItemInstance->ItemDataArr = _itemDataArr;
	ItemInstance->OwnerInventory = this;

	ItemInstance->NativeOnConstruct();
	ItemInstance->OnConstruct();

	if (ItemInstance->InvenItemData == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid InvenItemData data asset. Please select an InvenItemData data asset in %s"), *GetNameSafe(ItemInstance));
	}

	if (ItemInstance->InvenItemData && ItemInstance->InvenItemData->InvenItemInstanceClass == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid ItemInstance class. Please select an ItemInstance class in %s"), *GetNameSafe(ItemInstance->InvenItemData));
	
	}

	if (ItemInstance->InvenItemData != nullptr && ItemInstance->InvenItemData->ItemType == EInvenItemType::Equipment && ItemInstance->EquipItemData == nullptr) //장비인데 EquipmentData가 없을때만 경고 메시지.
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid EquipItemData data asset. Please select an EquipItemData data asset in %s"), *GetNameSafe(ItemInstance->InvenItemData));
	}

	if (ItemInstance->EquipItemData && ItemInstance->EquipItemData->ItemBaseSubclassToEquip == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid ItemBaseSubclass. Please select an ItemBaseSubclass class in %s"), *GetNameSafe(ItemInstance->EquipItemData));

	}

	return ItemInstance;
}

UJCItemDataBase* UJCInventoryComponent::FindItemDataByClass(TSubclassOf<UJCItemDataBase> _ItemDataClass, const TArray<UJCItemDataBase*>& _itemDataArr) const
{
	if (_ItemDataClass != nullptr)
	{
		for (TObjectPtr<UJCItemDataBase> ItemData : _itemDataArr)
		{
			if (ItemData && ItemData->IsA(_ItemDataClass))
			{
				return ItemData;
			}
		}
	}

	return nullptr;
}

bool UJCInventoryComponent::IsWithinBoundaries(const FInvenPoint2D& Coordinates) const
{
	const bool bIsWithinBoundaries = Coordinates.X >= 0 && Coordinates.Y >= 0 && Coordinates.X < GridSize.X && Coordinates.Y < GridSize.Y;
	return bIsWithinBoundaries;
}

bool UJCInventoryComponent::IsFreeCell(const FInvenPoint2D& Coordinates)
{
	if (!IsWithinBoundaries(Coordinates))
	{
		return false;
	}

	for (const FInvenSlot& Slot: Slots)
	{
		for (const FInvenPoint2D& Cell: Slot.ItemInstance->SizeInCells)
		{
			const bool bIsNotFree = (Cell + Slot.ItemInstance->TopLeftCoordinates == Coordinates);
			if (bIsNotFree)
			{
				return false;
			}
		}
	}

	return true;
}

bool UJCInventoryComponent::DoesItemFit(const UJCInvenItemInstance* _sourceItemInstance, const FInvenPoint2D& _targetCoordinates)
{
	for (const FInvenPoint2D& Cell: _sourceItemInstance->SizeInCells)
	{
		if (!IsFreeCell(FInvenPoint2D(_targetCoordinates + Cell)))
		{
			UJCInvenItemInstance* targetItemInstance = GetSlotByCoordinates(_targetCoordinates + Cell, _sourceItemInstance).ItemInstance;

			if (IsValid(targetItemInstance) && targetItemInstance != _sourceItemInstance) //프리셀이 아닌 사유가 다른 아이템이 그곳에 있는것이라면
			{
				return false;
			}

			if (!IsWithinBoundaries(_targetCoordinates + Cell)) //프리셀이 아닌사유가 그냥 범위 밖이면 당연 안됨.
			{
				return false;				
			}

		}
	}

	return true;
}

FInvenPoint2D UJCInventoryComponent::GetFreeCell()
{
	for (const FInvenPoint2D& Cell: Cells)
	{
		if (IsFreeCell(Cell))
		{
			return Cell;
		}
	}

	return FInvenPoint2D(INDEX_NONE, INDEX_NONE);
}

FInvenPoint2D UJCInventoryComponent::GetFreeCellWhereItemCanFit(const UJCInvenItemInstance* _sourceItemInstance)
{
	for (const FInvenPoint2D& Cell: Cells)
	{
		const bool bItemCanFit = IsFreeCell(Cell) && DoesItemFit(_sourceItemInstance, Cell);
		if (bItemCanFit)
		{
			return Cell;
		}
	}

	return FInvenPoint2D(INDEX_NONE, INDEX_NONE);
}

bool UJCInventoryComponent::IsFull() const
{
	return CurrentWeight >= MaxWeight;
}

bool UJCInventoryComponent::DoesItemExist(const UJCItemData_Inventory* InvenItemData)
{
	for (const FInvenSlot& Slot: Slots)
	{
		if (Slot.ItemInstance->InvenItemData == InvenItemData)
		{
			return true;
		}
	}

	return false;
}

int32 UJCInventoryComponent::CountItemQuantity(const UJCItemData_Inventory* InvenItemData)
{
	int32 quantity = 0;
	
	for (const FInvenSlot& Slot: Slots)
	{
		if (Slot.ItemInstance->InvenItemData == InvenItemData)
		{
			quantity += Slot.Quantity;
		}
	}

	return quantity;
}

FInvenSlot UJCInventoryComponent::GetSlotByCoordinates(const FInvenPoint2D& Coordinates, const UJCInvenItemInstance* _itemInstanceToExclude /*= nullptr*/)
{
	int32 index = GetSlotIndexByCoordinates(Coordinates, _itemInstanceToExclude);

	if (index != INDEX_NONE && index < Slots.Num())
	{
		return Slots[index];
	}

	/*for (const FInvenSlot& Slot: Slots)
	{
		for (const FInvenPoint2D& Cell: Slot.ItemInstance->SizeInCells)
		{
			const bool bIsWithinThisSlot = (Slot.ItemInstance->TopLeftCoordinates + Cell == Coordinates);
			if (bIsWithinThisSlot)
			{
				return Slot;
			}
		}
	}*/

	return FInvenSlot();
}




int32 UJCInventoryComponent::GetSlotIndexByCoordinates(const FInvenPoint2D& Coordinates, const UJCInvenItemInstance* _itemInstanceToExclude /*= nullptr*/)
{
	int32 Index = INDEX_NONE;
	
	for (const FInvenSlot& Slot: Slots)
	{
		Index++;

		for (const FInvenPoint2D& Cell : Slot.ItemInstance->SizeInCells)
		{
			const bool bIsWithinThisSlot = (Slot.ItemInstance->TopLeftCoordinates + Cell == Coordinates);
			if (bIsWithinThisSlot)
			{
				if (Slot.ItemInstance != _itemInstanceToExclude)
				{
					return Index;
				}
			}
		}
	}

	return INDEX_NONE;
}

bool UJCInventoryComponent::CanCarryItem(const UJCItemData_Inventory* InvenItemData, const int32 _quantity) const
{
	float EstimatedWeight;

	if (InvenItemData->bUseScaledWeight)
	{
		EstimatedWeight = _quantity * InvenItemData->GetScaledWeight();
	}
	else
	{
		EstimatedWeight = _quantity * InvenItemData->Weight;
	}

	return (CurrentWeight + EstimatedWeight <= MaxWeight);
}

void UJCInventoryComponent::Initialize()
{
	OwningPlayerController = Cast<AJCPlayerController>(GetOwner());
	
	if (bUseScaledMaxWeight)
	{
		MaxWeight = GridSize.X * GridSize.Y;
	}

	CurrentWeight = 0.0f;
	Cells.Empty();

	for (int32 I = 0; I < GridSize.X; I++)
	{
		for (int32 J = 0; J < GridSize.Y; J++)
		{
			Cells.Add(FInvenPoint2D(I, J));
		}
	}

	ENetMode currentNetMode = GetNetMode();

	if(currentNetMode == NM_DedicatedServer || currentNetMode == NM_Standalone) //클라에서는 OnRep_Slots를 통해 동기화 되었을것.
	{
		Slots.Empty();
		
	}

	if (IsValid(OwningPlayerController))
	{
		OwningPlayerController->GetOnPossessDel().AddUniqueDynamic(this, &UJCInventoryComponent::InitializeOnPossess);

		InitializeOnPossess();
	}
	else {
		
		/*if (TargetInventoryType == ETargetInventoryType::Stash)
		{
			AJCGameState* gameState = Cast<AJCGameState>(GetWorld()->GetGameState());

			if (IsValid(gameState))
			{
				gameState->SetStashComponent(this);
			}

			if(currentNetMode == NM_Client || currentNetMode == NM_Standalone)
			{
				UJCSaveGameInventoryOffline* loadedInventoryData = nullptr;
				
				LoadFromSavedInventorySlotsOffline(loadedInventoryData);

				OnInventoryUpdated.AddUniqueDynamic(this, &UJCInventoryComponent::SaveCurrentInventorySlotsOffline);
			}

		} else {*/

			AddStartupItems();
		//}
	}

	NotifyInventoryInitialized();
}

void UJCInventoryComponent::InitializeOnPossess()
{
	/*AJCGameMode* wwGameMode = Cast<AJCGameMode>(GetWorld()->GetAuthGameMode());

	FInventoryRulesForMode inventoryRulesForMode;
	if (IsValid(wwGameMode))
	{
		inventoryRulesForMode = wwGameMode->InventoryRulesForMode;
	}*/

	if (OwningPlayerController->GetLocalPlayer() == GetWorld()->GetFirstLocalPlayerFromController() && GetNetMode() != NM_DedicatedServer)
	{
		UJCSaveGameInventoryOffline* loadedInventoryData = nullptr;

		if (GetNetMode() == NM_Standalone)
		{
			AJCHUD* gameHUD = Cast<AJCHUD>(OwningPlayerController->GetHUD());

			if (IsValid(gameHUD))
			{
				OnItemAdded.AddUniqueDynamic(gameHUD, &AJCHUD::NotifyOnItemAdded);
				OnInsufficientSpace.AddUniqueDynamic(gameHUD, &AJCHUD::NotifyOnInventoryInsufficientSpace);
				//gameHUD->OnToggleInventoryWidgetDel.AddUniqueDynamic(this, &UJCInventoryComponent::OnToggleInventoryWidget);
			}

			//if(!inventoryRulesForMode.LoadInvenStatusFromCamp) //캠프로부터 인벤상황을 불러오는게 아니면, 데이터를 선삭제한다.
			//{
			//	DeleteDefaultInventorySlots();
			//}

			if (!LoadFromSavedInventorySlotsOffline(loadedInventoryData))
			{
				AddStartupItems();
			}
						
			SaveCurrentInventorySlotsOffline();
			OnInventoryUpdated.AddUniqueDynamic(this, &UJCInventoryComponent::SaveCurrentInventorySlotsOffline);
			OnMoneyChanged.AddUniqueDynamic(this, &UJCInventoryComponent::SaveCurrentInventorySlotsOffline);
			
		}
	}
	
	if (GetNetMode() == NM_DedicatedServer)
	{
		ClientNotifyPossessionComplete(); // inventoryRulesForMode);
	}

	if (IsValid(OwningPlayerController))
	{
		OwningPlayerCharacterBase = OwningPlayerController->GetPossessedCharacter();
	}

	if (GetNetMode() == NM_Client)
	{
		if (IsValid(OwningPlayerCharacterBase))
		{
			OwningPlayerCharacterBase->GetOnSetupPlayerInputComponent().AddUniqueDynamic(this, &UJCInventoryComponent::OnInitializeSetupPlayerInputComponent);
			OnInitializeSetupPlayerInputComponent();
		}

		return;
	}

	if (IsValid(OwningPlayerCharacterBase))
	{
		OnInitializeSetupPlayerInputComponent();
		/*UJCEquipManagingComponent* equipComp = Cast<UJCEquipManagingComponent>(OwningPlayerCharacterBase->GetComponentByClass(UJCEquipManagingComponent::StaticClass()));

		if (IsValid(equipComp))
		{
			equipComp->GetOnWeaponInventoryUpdated().AddUniqueDynamic(this, &UJCInventoryComponent::UpdateWeaponInventory);

			UpdateWeaponInventory();
		}*/
	}

	OnItemAdded.AddUniqueDynamic(this, &UJCInventoryComponent::ApplyGameplayEffectFromInvenItemData_Acquire);
	OnItemRemoved.AddUniqueDynamic(this, &UJCInventoryComponent::RemoveGameplayEffectFromInvenItemData_Acquire);

	OnItemUsed.AddUniqueDynamic(this, &UJCInventoryComponent::ApplyGameplayEffectFromInvenItemData_Used);
}

void UJCInventoryComponent::ServerRequestLoot_Implementation()
{
	SortOverlappedCanInteractActor();

	if (!OverlappedCanInteractActorArr.IsEmpty())
	{
		ExecuteInteractFunction(OverlappedCanInteractActorArr[0]);
	}
}

void UJCInventoryComponent::Loot()
{
	PRINT_WARNING("Loot Request");

	ServerRequestLoot();
}

void UJCInventoryComponent::UpdateWeaponInventory()
{
	EquipmentSlots.Empty();

	//if (IsValid(OwningPlayerController))
	//{
	//	if (IsValid(OwningPlayerCharacterBase))
	//	{
	//		UJCEquipManagingComponent* equipComp = Cast<UJCEquipManagingComponent>(OwningPlayerCharacterBase->GetComponentByClass(UJCEquipManagingComponent::StaticClass()));

	//		if (IsValid(equipComp))
	//		{
	//			EquipSlotNo = equipComp->GetWeaponSlotNo();

	//			for (int i=0; i< EquipSlotNo; i++)
	//			{
	//				AJCWeaponBase* weaponBase = equipComp->GetWeaponAtSlot(i);

	//				FInvenEquipmentSlot invenEquipSlot;
	//				invenEquipSlot.Data.OwnerInventory = this;
	//				invenEquipSlot.EquipSlotNo = i + 1;

	//				if(IsValid(weaponBase))
	//				{
	//					UJCItemDefinitionBase* itemDefinition = weaponBase->GetItemDefinition();

	//					if (IsValid(itemDefinition))
	//					{
	//						invenEquipSlot.Data.ItemInstance = CreateItemInstance(itemDefinition->GetItemDataArr());
	//					}
	//					else {
	//						PRINT_ERROR("###UJCInventoryComponent::UpdateWeaponInventory - weapon %s has no ItemDefinitionSet to its weaponBase.", *weaponBase->GetName());
	//					}
	//					
	//					invenEquipSlot.Data.Quantity = 1;

	//				}
	//				else {
	//					//PRINT_WARNING("###UJCInventoryComponent::UpdateWeaponInventory - there is not weapon at slot %d.", i);
	//				}

	//				EquipmentSlots.Add(invenEquipSlot);
	//			}
	//		}
	//	}
	//}

	NotifyEquipSlotsUpdated();
}

void UJCInventoryComponent::AddStartupItems()
{
	if (GetNetMode() == NM_Client)
	{
		return; 
	}
	
	if (TargetInventoryType == ETargetInventoryType::Stash)
	{
		//창고는 변경사항이 계속 저장되기 때문에 Startup Items를 설정해둘수 없습니다.
		return;
	}

	for (const FStartupInvenItem& StartupItem: StartupItems)
	{
		if (!StartupItem.StartItem)continue;

		int32 _addedQuantity = 0;
		TObjectPtr<AJCGameItemBase> startGameItem = Cast<AJCGameItemBase>(StartupItem.StartItem->GetDefaultObject());
		check(startGameItem != nullptr);

		AddNewItem(startGameItem->GetItemDefinition()->GetItemDataArr(), StartupItem.Quantity, _addedQuantity);
	}

	SetMoney(DefaultMoney);
}

bool UJCInventoryComponent::AddNewItem(TArray<UJCItemDataBase*>& _itemDataArr, const int32 _quantity, int32& _addedQuantity, bool _usePreferredCoordinates, FInvenPoint2D _preferredCoordinates, bool _isRotated)
{
	_addedQuantity = 0;

	if (_itemDataArr.IsEmpty())
	{
		return false;
	}

	UJCItemData_Inventory* invenItemData = FindItemDataByClass<UJCItemData_Inventory>(_itemDataArr);
	
	if (!IsValid(invenItemData))
	{
		return false;
	}

	if (invenItemData->bDoesNotStoreOnInventory)
	{
		_addedQuantity = _quantity;

		NotifyInventoryItemAdded(invenItemData, _addedQuantity);

		return true;
	}

	if (_quantity <= 0)
	{
		return false;
	}

	if (IsFull())
	{
		NotifyInventoryInsufficientSpace();
		return false;
	}
	
	int32 remainingQuantity = _quantity;

	if(!_usePreferredCoordinates) //선호하는 아이템의 좌표 위치가 없을때에만, 기존에 인벤토리에 해당 아이템이 존재하고, 스택을 수행해야하는지를 확인할 필요가 있다.
	{
		if (invenItemData->bCanBeStacked)
		{
			if (DoesItemExist(invenItemData))
			{
				for (FInvenSlot& Slot: Slots)
				{
					const bool bCanStack = !Slot.IsOnMaxStackSize() && Slot.ItemInstance->InvenItemData == invenItemData;
					if (bCanStack)
					{
						const int32 missingStackQuantity = Slot.GetMissingStackQuantity();

						if (remainingQuantity <= missingStackQuantity)
						{
							if (!CanCarryItem(invenItemData, missingStackQuantity))
							{
								NotifyInventoryUpdated();
								NotifyInventoryInsufficientSpace();
								return false;
							}
					
							Slot.UpdateQuantity(remainingQuantity);
							_addedQuantity += remainingQuantity;
							remainingQuantity = 0;
					
							NotifyInventoryUpdated();
							NotifyInventoryWeightChanged();
							NotifyInventoryItemAdded(invenItemData, _addedQuantity);
							return true;
						}

						if (!CanCarryItem(invenItemData, missingStackQuantity))
						{
							NotifyInventoryUpdated();
							NotifyInventoryInsufficientSpace();
							return false;
						}
				
						Slot.UpdateQuantity(missingStackQuantity);
						_addedQuantity += missingStackQuantity;
						remainingQuantity -= missingStackQuantity;
					}
				}
			}

			while (remainingQuantity >= invenItemData->MaxStackSize) //해당 아이템에 대한 남은 양이 스택이 가능한 수보다 많은 경우, 하나더 생성.
			{
				UJCInvenItemInstance* NewItemInstance = CreateItemInstance(_itemDataArr);
				check(NewItemInstance != nullptr);

				FInvenPoint2D CoordsWhereItemCanFit = GetFreeCellWhereItemCanFit(NewItemInstance);
				if (IsWithinBoundaries(CoordsWhereItemCanFit) && CanCarryItem(invenItemData, invenItemData->MaxStackSize))
				{
					NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFit;
				
					FInvenSlot NewSlot = FInvenSlot(NewItemInstance, invenItemData->MaxStackSize, this);
					Slots.Add(NewSlot);

					_addedQuantity += invenItemData->MaxStackSize;
					remainingQuantity -= invenItemData->MaxStackSize;
				}
				else
				{
					// try to rotate the InvenItemData and see if it fits
					if (invenItemData->CanBeRotated())
					{
						NewItemInstance->Rotate();
						FInvenPoint2D CoordsWhereItemCanFitRotated = GetFreeCellWhereItemCanFit(NewItemInstance);

						if (IsWithinBoundaries(CoordsWhereItemCanFitRotated) && CanCarryItem(invenItemData, invenItemData->MaxStackSize))
						{
							NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFitRotated;

							FInvenSlot NewSlot = FInvenSlot(NewItemInstance, invenItemData->MaxStackSize, this);
							Slots.Add(NewSlot);

							_addedQuantity += invenItemData->MaxStackSize;
							remainingQuantity -= invenItemData->MaxStackSize;
						}
						else
						{
							NotifyInventoryUpdated();
							NotifyInventoryInsufficientSpace();
							return false;
						}
					}
					else
					{
						NotifyInventoryUpdated();
						NotifyInventoryInsufficientSpace();
						return false;
					}
				}
			}
		
			if (remainingQuantity > 0)
			{
				UJCInvenItemInstance* NewItemInstance = CreateItemInstance(_itemDataArr);
				check(NewItemInstance != nullptr);

				const FInvenPoint2D CoordsWhereItemCanFit = GetFreeCellWhereItemCanFit(NewItemInstance);
				if (IsWithinBoundaries(CoordsWhereItemCanFit) && CanCarryItem(invenItemData, remainingQuantity))
				{
					NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFit;

					const FInvenSlot NewSlot = FInvenSlot(NewItemInstance, remainingQuantity, this);
					Slots.Add(NewSlot);

					_addedQuantity += remainingQuantity;

					NotifyInventoryUpdated();
					NotifyInventoryWeightChanged();
					NotifyInventoryItemAdded(invenItemData, remainingQuantity);

					return true;
				}
				else
				{
					// try to rotate the InvenItemData and see if it fits
					if (invenItemData->CanBeRotated())
					{
						NewItemInstance->Rotate();
						const FInvenPoint2D CoordsWhereItemCanFitRotated = GetFreeCellWhereItemCanFit(NewItemInstance);

						if (IsWithinBoundaries(CoordsWhereItemCanFitRotated) && CanCarryItem(invenItemData, remainingQuantity))
						{
							NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFitRotated;

							const FInvenSlot NewSlot = FInvenSlot(NewItemInstance, remainingQuantity, this);
							Slots.Add(NewSlot);

							_addedQuantity += remainingQuantity;

							NotifyInventoryUpdated();
							NotifyInventoryWeightChanged();
							NotifyInventoryItemAdded(invenItemData, remainingQuantity);

							return true;
						}
						else
						{
							NotifyInventoryUpdated();
							NotifyInventoryInsufficientSpace();
							return false;
						}
					}
					else
					{
						NotifyInventoryUpdated();
						NotifyInventoryInsufficientSpace();
						return false;
					}
				}
			}

			NotifyInventoryUpdated();
			NotifyInventoryWeightChanged();
			NotifyInventoryItemAdded(invenItemData, _addedQuantity);

			return true;
		}
	}

	while (remainingQuantity > 0)
	{
		UJCInvenItemInstance* NewItemInstance = CreateItemInstance(_itemDataArr);
		check(NewItemInstance != nullptr);

		if (_isRotated)
		{
			NewItemInstance->Rotate();
		}

		FInvenPoint2D CoordsWhereItemCanFit = _preferredCoordinates;

		if (_usePreferredCoordinates) 
		{
			//선호하는 위치가 있는경우, 해당 위치에 넣을수 있는지 확인해보고, 없으면 실패 처리.
			if (!DoesItemFit(NewItemInstance, CoordsWhereItemCanFit))
			{
				return false;
			}
		}
		else {
			//선호하는 위치가 없는경우, 자동으로 들어갈만한 위치를 잡는다.
			CoordsWhereItemCanFit = GetFreeCellWhereItemCanFit(NewItemInstance);
		}

		if (IsWithinBoundaries(CoordsWhereItemCanFit) && CanCarryItem(invenItemData, 1))
		{
			NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFit;

			FInvenSlot NewSlot; 

			if (_usePreferredCoordinates && invenItemData->bCanBeStacked)
			{
				NewSlot = FInvenSlot(NewItemInstance, remainingQuantity, this);

				_addedQuantity += remainingQuantity;
				remainingQuantity = 0;
			} else {

				NewSlot = FInvenSlot(NewItemInstance, 1, this);
				_addedQuantity += 1;
				remainingQuantity -= 1;
			}

			Slots.Add(NewSlot);
		}
		else
		{
			// try to rotate the InvenItemData and see if it fits
			if (invenItemData->CanBeRotated())
			{
				NewItemInstance->Rotate();
				const FInvenPoint2D CoordsWhereItemCanFitRotated = GetFreeCellWhereItemCanFit(NewItemInstance);

				if (IsWithinBoundaries(CoordsWhereItemCanFitRotated) && CanCarryItem(invenItemData, 1))
				{
					NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFitRotated;

					const FInvenSlot NewSlot = FInvenSlot(NewItemInstance, 1, this);
					Slots.Add(NewSlot);

					_addedQuantity += 1;
					remainingQuantity -= 1;
				}
				else
				{
					NotifyInventoryUpdated();
					NotifyInventoryInsufficientSpace();
					return false;
				}
			}
			else
			{
				NotifyInventoryUpdated();
				NotifyInventoryInsufficientSpace();
				return false;
			}
		}
	}

	NotifyInventoryUpdated();
	NotifyInventoryWeightChanged();
	NotifyInventoryItemAdded(invenItemData, _addedQuantity);

	return true;
}

bool UJCInventoryComponent::AddExistingItem(UJCInvenItemInstance* _invenItemInstance, const int32 _quantity, int32& _addedQuantity, bool _usePreferredCoordinates, FInvenPoint2D _preferredCoordinates)
{
	_addedQuantity = 0;
	UJCItemData_Inventory* invenItemData = _invenItemInstance->InvenItemData;
	
	if (IsFull())
	{
		NotifyInventoryInsufficientSpace(); //인벤토리 공간이 부족함을 알림.
		return false;
	}
	
	if (invenItemData == nullptr)
	{
		return false;
	}

	if (invenItemData->bDoesNotStoreOnInventory)
	{
		_addedQuantity = _quantity;
		
		NotifyInventoryItemAdded(invenItemData, _addedQuantity);

		return true;
	}
	
	int32 remainingQuantity = _quantity;
	
	if (invenItemData->bCanBeStacked) //아이템이 스택이 가능한 아이템인 경우,
	{
		if(_usePreferredCoordinates) //우선 선호 위치가 있다면 해당 위치의 슬롯을 찾아서 스택.
		{
			FInvenSlot targetSlot = GetSlotByCoordinates(_preferredCoordinates);
			const int32 targetIndex = Slots.Find(targetSlot); 
			//GetSlotByCoordintates 는 값을 "복사" 해오기 때문에 index를 구해서 Slots 배열에 직접 때려박는식으로 반영해야함.

			if(IsValid(targetSlot.ItemInstance) && targetIndex != INDEX_NONE)
			{
				const bool bCanStack = !targetSlot.IsOnMaxStackSize() && targetSlot.ItemInstance->InvenItemData == invenItemData;

				if (bCanStack)
				{
					const int32 missingStackQuantity = targetSlot.GetMissingStackQuantity();

					if (remainingQuantity <= missingStackQuantity)
					{
						if (!CanCarryItem(invenItemData, missingStackQuantity))
						{
							NotifyInventoryUpdated();
							NotifyInventoryInsufficientSpace();
							return false;
						}

						Slots[targetIndex].UpdateQuantity(remainingQuantity);
						_addedQuantity += remainingQuantity;
						remainingQuantity = 0;

						NotifyInventoryUpdated();
						NotifyInventoryWeightChanged();
						NotifyInventoryItemAdded(invenItemData, _addedQuantity);
						return true;
					}

					if (!CanCarryItem(invenItemData, missingStackQuantity))
					{
						NotifyInventoryUpdated();
						NotifyInventoryInsufficientSpace();
						return false;
					}

					Slots[targetIndex].UpdateQuantity(missingStackQuantity);
					_addedQuantity += missingStackQuantity;
					remainingQuantity -= missingStackQuantity;
				}
			}
		}

		if (DoesItemExist(invenItemData) && remainingQuantity > 0) //우선 위치에 스택을 하고나서도 아직 스택해야할 갯수가 남은경우, 해당 아이템이 인벤내에 존재하는지 검색.
		{
			for (FInvenSlot& Slot: Slots)
			{
				const bool bCanStack = !Slot.IsOnMaxStackSize() && Slot.ItemInstance->InvenItemData == invenItemData;
				if (bCanStack)
				{
					const int32 missingStackQuantity = Slot.GetMissingStackQuantity();

					if (remainingQuantity <= missingStackQuantity)
					{
						if (!CanCarryItem(invenItemData, missingStackQuantity))
						{
							NotifyInventoryUpdated();
							NotifyInventoryInsufficientSpace();
							return false;
						}
					
						Slot.UpdateQuantity(remainingQuantity);
						_addedQuantity += remainingQuantity;
						remainingQuantity = 0;
					
						NotifyInventoryUpdated();
						NotifyInventoryWeightChanged();
						NotifyInventoryItemAdded(invenItemData, _addedQuantity);
						return true;
					}
	
					if (!CanCarryItem(invenItemData, missingStackQuantity))
					{
						NotifyInventoryUpdated();
						NotifyInventoryInsufficientSpace();
						return false;
					}
				
					Slot.UpdateQuantity(missingStackQuantity);
					_addedQuantity += missingStackQuantity;
					remainingQuantity -= missingStackQuantity;
				}
			}
		}
		
	
		//추가 하려는 아이템이 인벤토리에서 허용하는 최대 스택 수를 초과하는경우, 인스턴스를 하나 더 생성하여 슬롯을 추가.
		while (remainingQuantity >= invenItemData->MaxStackSize)
		{
			UJCInvenItemInstance* NewItemInstance = CreateItemInstance(_invenItemInstance->ItemDataArr);
			check(NewItemInstance != nullptr);
	
			FInvenPoint2D CoordsWhereItemCanFit = GetFreeCellWhereItemCanFit(NewItemInstance);
			if (IsWithinBoundaries(CoordsWhereItemCanFit) && CanCarryItem(invenItemData, invenItemData->MaxStackSize))
			{
				NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFit;
				
				FInvenSlot NewSlot = FInvenSlot(NewItemInstance, invenItemData->MaxStackSize, this);
				Slots.Add(NewSlot);
	
				_addedQuantity += invenItemData->MaxStackSize;
				remainingQuantity -= invenItemData->MaxStackSize;
			}
			else
			{
				// try to rotate the InvenItemData and see if it fits
				if (invenItemData->CanBeRotated())
				{
					NewItemInstance->Rotate();
					FInvenPoint2D CoordsWhereItemCanFitRotated = GetFreeCellWhereItemCanFit(NewItemInstance);
	
					if (IsWithinBoundaries(CoordsWhereItemCanFitRotated) && CanCarryItem(invenItemData, invenItemData->MaxStackSize))
					{
						NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFitRotated;
	
						FInvenSlot NewSlot = FInvenSlot(NewItemInstance, invenItemData->MaxStackSize, this);
						Slots.Add(NewSlot);
	
						_addedQuantity += invenItemData->MaxStackSize;
						remainingQuantity -= invenItemData->MaxStackSize;
					}
					else
					{
						NotifyInventoryUpdated();
						NotifyInventoryInsufficientSpace();
						return false;
					}
				}
				else
				{
					NotifyInventoryUpdated();
					NotifyInventoryInsufficientSpace();
					return false;
				}
			}
		}
		
		if (remainingQuantity > 0)
		{
			UJCInvenItemInstance* NewItemInstance = CreateItemInstance(_invenItemInstance->ItemDataArr);
			check(NewItemInstance != nullptr);
	
			const FInvenPoint2D CoordsWhereItemCanFit = GetFreeCellWhereItemCanFit(NewItemInstance);
			if (IsWithinBoundaries(CoordsWhereItemCanFit) && CanCarryItem(invenItemData, remainingQuantity))
			{
				NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFit;
	
				const FInvenSlot NewSlot = FInvenSlot(NewItemInstance, remainingQuantity, this);
				Slots.Add(NewSlot);
	
				_addedQuantity += remainingQuantity;
	
				NotifyInventoryUpdated();
				NotifyInventoryWeightChanged();
				NotifyInventoryItemAdded(invenItemData, remainingQuantity);
	
				return true;
			}
			else
			{
				// try to rotate the InvenItemData and see if it fits
				if (invenItemData->CanBeRotated())
				{
					NewItemInstance->Rotate();
					const FInvenPoint2D CoordsWhereItemCanFitRotated = GetFreeCellWhereItemCanFit(NewItemInstance);
	
					if (IsWithinBoundaries(CoordsWhereItemCanFitRotated) && CanCarryItem(invenItemData, remainingQuantity))
					{
						NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFitRotated;
	
						const FInvenSlot NewSlot = FInvenSlot(NewItemInstance, remainingQuantity, this);
						Slots.Add(NewSlot);
	
						_addedQuantity += remainingQuantity;
	
						NotifyInventoryUpdated();
						NotifyInventoryWeightChanged();
						NotifyInventoryItemAdded(invenItemData, remainingQuantity);
	
						return true;
					}
					else
					{
						NotifyInventoryUpdated();
						NotifyInventoryInsufficientSpace();
						return false;
					}
				}
				else
				{
					NotifyInventoryUpdated();
					NotifyInventoryInsufficientSpace();
					return false;
				}
			}
		}
	
		NotifyInventoryUpdated();
		NotifyInventoryWeightChanged();
		NotifyInventoryItemAdded(invenItemData, _addedQuantity);
	
		return true;
	}
	
	while (remainingQuantity > 0)
	{
		UJCInvenItemInstance* NewItemInstance = CreateItemInstance(_invenItemInstance->ItemDataArr);
		check(NewItemInstance != nullptr);
	
		const FInvenPoint2D CoordsWhereItemCanFit = GetFreeCellWhereItemCanFit(NewItemInstance);
		if (IsWithinBoundaries(CoordsWhereItemCanFit) && CanCarryItem(invenItemData, 1))
		{
			NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFit;
	
			const FInvenSlot NewSlot = FInvenSlot(NewItemInstance, 1, this);
			Slots.Add(NewSlot);
	
			_addedQuantity += 1;
			remainingQuantity -= 1;
		}
		else
		{
			// try to rotate the InvenItemData and see if it fits
			if (invenItemData->CanBeRotated())
			{
				NewItemInstance->Rotate();
				const FInvenPoint2D CoordsWhereItemCanFitRotated = GetFreeCellWhereItemCanFit(NewItemInstance);
	
				if (IsWithinBoundaries(CoordsWhereItemCanFitRotated) && CanCarryItem(invenItemData, 1))
				{
					NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFitRotated;
	
					const FInvenSlot NewSlot = FInvenSlot(NewItemInstance, 1, this);
					Slots.Add(NewSlot);
	
					_addedQuantity += 1;
					remainingQuantity -= 1;
				}
				else
				{
					NotifyInventoryUpdated();
					NotifyInventoryInsufficientSpace();
					return false;
				}
			}
			else
			{
				NotifyInventoryUpdated();
				NotifyInventoryInsufficientSpace();
				return false;
			}
		}
	}
	
	NotifyInventoryUpdated();
	NotifyInventoryWeightChanged();
	NotifyInventoryItemAdded(invenItemData, _addedQuantity);

	return true;
}

bool UJCInventoryComponent::RemoveItem(UJCItemData_Inventory* _invenItemData, const int32 _quantity, int32& _removedQuantity)
{
	_removedQuantity = 0;

	if (_invenItemData == nullptr)
	{
		return false;
	}

	if (_quantity <= 0)
	{
		return false;
	}

	if (!DoesItemExist(_invenItemData))
	{
		return false;
	}

	const int32 existingQuantity = CountItemQuantity(_invenItemData);
	int32 pendingQuantity = _quantity;

	if (_quantity >= existingQuantity)
	{
		for (auto It = Slots.CreateIterator(); It; ++It)
		{
			if (_invenItemData == It->ItemInstance->InvenItemData)
			{
				_removedQuantity += It->Quantity;
				It.RemoveCurrent();
			}
		}

		NotifyInventoryUpdated();
		NotifyInventoryWeightChanged();
		NotifyInventoryItemRemoved(_invenItemData, _removedQuantity);
		return true;
	}

	if (_invenItemData->bCanBeStacked)
	{
		for (auto It = Slots.CreateIterator(); It; ++It)
		{
			if (_invenItemData == It->ItemInstance->InvenItemData && pendingQuantity > 0)
			{
				if (pendingQuantity >= It->Quantity)
				{
					_removedQuantity += It->Quantity;
					pendingQuantity -= It->Quantity;
					It.RemoveCurrent();
				}
				else
				{
					It->UpdateQuantity(-pendingQuantity);
					_removedQuantity += pendingQuantity;
					pendingQuantity = 0;
					break;
				}
			}
		}

		NotifyInventoryUpdated();
		NotifyInventoryWeightChanged();
		NotifyInventoryItemRemoved(_invenItemData, _removedQuantity);
		return true;
	}

	// Removing non-stackable items
	for (auto It = Slots.CreateIterator(); It; ++It)
	{
		if (_invenItemData == It->ItemInstance->InvenItemData && pendingQuantity > 0)
		{
			_removedQuantity += It->Quantity;
			pendingQuantity -= It->Quantity;
			It.RemoveCurrent();
		}
	}

	NotifyInventoryUpdated();
	NotifyInventoryWeightChanged();
	NotifyInventoryItemRemoved(_invenItemData, _removedQuantity);
	return true;
}

bool UJCInventoryComponent::RemoveItemOnSlot(const FInvenSlot& Slot, const int32 _quantity, int32& _removedQuantity)
{
	_removedQuantity = 0;

	if (_quantity <= 0)
	{
		return false;
	}

	const int32 SlotIndex = GetSlotIndexByCoordinates(Slot.ItemInstance->TopLeftCoordinates);

	if (_quantity >= Slot.Quantity)
	{
		UJCItemData_Inventory* RemovedItem = Slot.ItemInstance->InvenItemData;
		
		_removedQuantity += Slot.Quantity;
		Slots.Remove(Slot);

		NotifyInventoryUpdated();
		NotifyInventoryWeightChanged();
		NotifyInventoryItemRemoved(RemovedItem, _removedQuantity);
		return true;
	}

	_removedQuantity += _quantity;
	Slots[SlotIndex].UpdateQuantity(-_quantity);

	NotifyInventoryUpdated();
	NotifyInventoryWeightChanged();
	NotifyInventoryItemRemoved(Slot.ItemInstance->InvenItemData, _removedQuantity);
	return true;
}

void UJCInventoryComponent::ServerMoveItemOnSlot_Implementation(UJCInventoryComponent* _executingInventory, FInvenPoint2D _coordinates, const FInvenPoint2D& _destination, bool _isRotated)
{
	_executingInventory->MoveItemOnSlot(_coordinates, _destination, _isRotated);
}

bool UJCInventoryComponent::MoveItemOnSlot(FInvenPoint2D _coordinates, const FInvenPoint2D& Destination, bool _isRotated)
{
	FInvenSlot sourceSlot = GetSlotByCoordinates(_coordinates);

	if (!sourceSlot.IsValidSlot())
	{
		return false;
	}

	if (sourceSlot.IsEmpty())
	{
		return false;
	}
	
	bool IsSourceOriginallyRotated = sourceSlot.ItemInstance->IsRotated(); //움직이려는 아이템이 원래 회전되어 있었나?

	if (_isRotated)
	{
		if(!IsSourceOriginallyRotated) //아니라면 회전.
		{
			sourceSlot.ItemInstance->Rotate();
		}
	}
	else {
		sourceSlot.ItemInstance->ResetRotation();
	}

	if (!DoesItemFit(sourceSlot.ItemInstance, Destination)) //회전 시킨 상태로 아이템이 새 위치에 들어갈수있는지 판정.
	{
		//Slots.Add(Slot); //서버에서는 클라와 다르게 드래그 될때 지웠다가 다시 Add하는게 아니기 때문에 위치만 옴김.

		if (!IsSourceOriginallyRotated) //원래 회전되어 있던 아이템이 아니면 되돌려 놓기.
		{
			sourceSlot.ItemInstance->ResetRotation();
		}

		return false;
	}

	int32 sourceSlotIndex = GetSlotIndexByCoordinates(_coordinates);

	if (sourceSlotIndex == INDEX_NONE)
	{
		return false;
	}

	Slots[sourceSlotIndex].ItemInstance->TopLeftCoordinates = Destination;
	
	if(_isRotated)
	{
		if(!Slots[sourceSlotIndex].ItemInstance->IsRotated())
		{
			Slots[sourceSlotIndex].ItemInstance->Rotate();
		}
	}
	else {
		Slots[sourceSlotIndex].ItemInstance->ResetRotation();
	}

	MulticastForceUpdateSlotCoordinatesAtIndex(sourceSlotIndex, Destination, _isRotated);
	//GetOwner()->ForceNetUpdate();

	NotifyInventoryUpdated();
	NotifyInventoryWeightChanged();
	return true;
}

void UJCInventoryComponent::ServerStackItemStackOnSlot_Implementation(UJCInventoryComponent* _executingInventory, FInvenPoint2D _coordinates, const FInvenPoint2D& Destination, int32 _quantity)
{
	_executingInventory->StackItemStackOnSlot(_coordinates, Destination, _quantity);
}

void UJCInventoryComponent::StackItemStackOnSlot(FInvenPoint2D _coordinates, const FInvenPoint2D& Destination, const int32 _quantity)
{
	if (IsFreeCell(Destination))
	{
		return;
	}

	if (!IsWithinBoundaries(Destination))
	{
		return;
	}

	FInvenSlot sourceSlot = GetSlotByCoordinates(_coordinates);

	if (!sourceSlot.IsValidSlot())
	{
		return;
	}

	if (sourceSlot.IsEmpty())
	{
		return;
	}

	if (_quantity <= 0)
	{
		return;
	}

	const FInvenSlot DestinationSlot = GetSlotByCoordinates(Destination);
	const int32 DestinationIndex = Slots.Find(DestinationSlot);
	const int32 SourceIndex = Slots.Find(sourceSlot);

	if (sourceSlot.ItemInstance->InvenItemData != DestinationSlot.ItemInstance->InvenItemData || !DestinationSlot.ItemInstance->InvenItemData->bCanBeStacked)
	{
		return;
	}

	if (DestinationSlot.IsOnMaxStackSize() || _quantity > sourceSlot.Quantity)
	{
		return;
	}

	const int32 missingStackQuantity = DestinationSlot.GetMissingStackQuantity();

	if (sourceSlot.Quantity <= _quantity)
	{
		if (_quantity <= missingStackQuantity)
		{
			Slots[DestinationIndex].UpdateQuantity(sourceSlot.Quantity);
			Slots.Remove(sourceSlot);

			NotifyInventoryWeightChanged();
			NotifyInventoryUpdated();

			return;
		}

		Slots[DestinationIndex].UpdateQuantity(missingStackQuantity);
		Slots[SourceIndex].UpdateQuantity(-missingStackQuantity);

		NotifyInventoryWeightChanged();
		NotifyInventoryUpdated();

		return;
	}

	if (_quantity <= missingStackQuantity)
	{
		Slots[DestinationIndex].UpdateQuantity(_quantity);
		Slots[SourceIndex].UpdateQuantity(-_quantity);

		NotifyInventoryWeightChanged();
		NotifyInventoryUpdated();

		return;
	}

	Slots[DestinationIndex].UpdateQuantity(missingStackQuantity);
	Slots[SourceIndex].UpdateQuantity(-missingStackQuantity);

	NotifyInventoryWeightChanged();
	NotifyInventoryUpdated();
}

void UJCInventoryComponent::ServerEquipItemOnSlot_Implementation(UJCInventoryComponent* _executingInventory, FInvenPoint2D _coordinates, UJCInventoryComponent* _sourceInventory, uint8 _equipSlotNo, bool _isSwap /*= false*/, uint8 _sourceEquipSlotNo /*= EQUIP_INVEN_SLOT_NO_NONE*/)
{
	_executingInventory->EquipItemOnSlot(_coordinates, _sourceInventory, _equipSlotNo, _isSwap, _sourceEquipSlotNo);
}

bool UJCInventoryComponent::EquipItemOnSlot(FInvenPoint2D _coordinates, UJCInventoryComponent* _sourceInventory, uint8 _equipSlotNo, bool _isSwap, uint8 _sourceEquipSlotNo)
{
	if (!IsValid(_sourceInventory))
	{
		return false;
	}

	if (EquipmentSlots.Num() <= 0)
	{
		return false;
	}

	FInvenSlot sourceSlot = _sourceInventory->GetSlotByCoordinates(_coordinates);

	const FInvenEquipmentSlot sourceEquipSlot = GetEquipmentSlotByType(_sourceEquipSlotNo);
	const int32 sourceEquipSlotIndex = GetEquipmentSlotIndexByType(_sourceEquipSlotNo);

	if (_isSwap)
	{
		sourceSlot = sourceEquipSlot.Data;
	}
	else { //무기 슬롯간의 교체가 아닌데 드래그하려는 슬롯에 문제가 있으면 교체 실패.

		if (!sourceSlot.IsValidSlot() || sourceSlot.IsEmpty())
		{
			return false;
		}
	}

	if (!IsValid(sourceSlot.ItemInstance->EquipItemData)) //드래그를 시작한 슬롯에 장비 관련 데이터가 없으면 실패.
	{
		return false;
	}

	if (sourceSlot.ItemInstance->EquipItemData->WeaponType == EWeaponType::Melee && _equipSlotNo != EQUIP_INVEN_SLOT_MELEE)
	{
		return false; //근접무기는 3번슬롯에만 장착할수 있습니다.
	}

	if (sourceSlot.ItemInstance->EquipItemData->WeaponType != EWeaponType::Melee && _equipSlotNo == EQUIP_INVEN_SLOT_MELEE)
	{
		return false; //근접무기를 제외한 나머지 무기는 3번슬롯을 제외한 나머지 슬롯에만 장착할수 있습니다.
	}

	if (sourceSlot.ItemInstance->EquipItemData->WeaponType == EWeaponType::Throwable && _equipSlotNo < EQUIP_INVEN_SLOT_QUICKSLOT_START)
	{
		return false; //투척류 무기라면, 4번 슬롯 미만엔 장착할수 없습니다.
	}

	if (sourceSlot.ItemInstance->EquipItemData->WeaponType != EWeaponType::Throwable && _equipSlotNo >= EQUIP_INVEN_SLOT_QUICKSLOT_START)
	{
		return false; //투척류 무기를 제외한 나머지 무기는 4번 이상의 슬롯에 장착할 수 없습니다.
	}

	const FInvenEquipmentSlot targetEquipSlot = GetEquipmentSlotByType(_equipSlotNo);

	if (targetEquipSlot == sourceEquipSlot)
	{
		return false;
	}

	const int32 targetEquipSlotIndex = GetEquipmentSlotIndexByType(_equipSlotNo);
	bool equipDone = false;

	bool isPlayerBuying = TargetInventoryType == ETargetInventoryType::Player && _sourceInventory->TargetInventoryType == ETargetInventoryType::NPC;
	//인벤토리간의 아이템 이동이 있을때, 이것이 NPC -> Player의 무기 슬롯으로 이동이면, 아이템 구매행위로 간주한다.
	
	bool isMoneyTransactionSuccessful = false;

	if (targetEquipSlot.Data.IsEmpty())
	{
		if (isPlayerBuying)
		{
			//구매를 하는 상황이면, 플레이어의 돈에서는 아이템 가격만큼의 돈을 차감하고, 이가 성공적인경우,
			if (RemoveMoney(sourceSlot.ItemInstance->InvenItemData->PriceBuy))
			{
				_sourceInventory->AddMoney(sourceSlot.ItemInstance->InvenItemData->PriceBuy);
				//상점 인벤토리에 돈에 아이템 가격만큼의 돈을 추가한다.

				isMoneyTransactionSuccessful = true;
			}
			else {
				return false; //구매자 쪽의 대금이 부족하면 아이템을 장착할수 없다.
			}
		}

		EquipmentSlots[targetEquipSlotIndex].Data = sourceSlot;
		
		EquipmentSlots[targetEquipSlotIndex].Data.ItemInstance->ResetRotation();

		NotifyInventoryItemEquipped(sourceSlot.ItemInstance->EquipItemData, _equipSlotNo, sourceSlot.Quantity);
		K2_OnInventoryItemEquipped(sourceSlot.ItemInstance->EquipItemData, _equipSlotNo, sourceSlot.Quantity);

		if (_isSwap)
		{
			EquipmentSlots[sourceEquipSlotIndex].Data.EmptyData();
			NotifyInventoryItemUnequipped(nullptr, _sourceEquipSlotNo, 0);
			NotifyInventoryItemUnequipped(nullptr, _sourceEquipSlotNo, 0);
		}

		_sourceInventory->Slots.Remove(sourceSlot);

		_sourceInventory->NotifyInventoryUpdated();
		_sourceInventory->NotifyInventoryWeightChanged();

		equipDone = true;

	}
	else if (targetEquipSlot.Data.IsOccupied())
	{
		if (isPlayerBuying)
		{
			//상인과의 장비 구매상태이면, 빈슬롯에만 장비를 드래그해서 구매할수있다.
			return false;
		}

		int32 _addedQuantity = 0;

		bool bIsAdded = false;
		
		if(_isSwap == false)
		{
			bIsAdded = _sourceInventory->AddExistingItem_Internal(targetEquipSlot.Data.ItemInstance, targetEquipSlot.Data.Quantity, _addedQuantity);
		}

		if (bIsAdded || _isSwap)
		{
			const FInvenSlot targetInvenSlot = EquipmentSlots[targetEquipSlotIndex].Data;

			EquipmentSlots[targetEquipSlotIndex].Data = sourceSlot;
			EquipmentSlots[targetEquipSlotIndex].Data.ItemInstance->ResetRotation();

			NotifyInventoryItemEquipped(sourceSlot.ItemInstance->EquipItemData, _equipSlotNo, sourceSlot.Quantity);
			K2_OnInventoryItemEquipped(sourceSlot.ItemInstance->EquipItemData, _equipSlotNo, sourceSlot.Quantity);

			if (_isSwap)
			{
				EquipmentSlots[sourceEquipSlotIndex].Data = targetInvenSlot;
				NotifyInventoryItemEquipped(EquipmentSlots[sourceEquipSlotIndex].Data.ItemInstance->EquipItemData, _sourceEquipSlotNo, sourceSlot.Quantity);
				K2_OnInventoryItemEquipped(EquipmentSlots[sourceEquipSlotIndex].Data.ItemInstance->EquipItemData, _sourceEquipSlotNo, sourceSlot.Quantity);
			}
			else {

				_sourceInventory->Slots.Remove(sourceSlot);
				_sourceInventory->NotifyInventoryUpdated();
				_sourceInventory->NotifyInventoryWeightChanged();
			}

			equipDone = true;
		}
	}

	if (equipDone)
	{
		if (_sourceInventory != this)
		{
			sourceSlot.ItemInstance->Rename(nullptr, this);
			sourceSlot.ItemInstance->OwnerInventory = this;
		}
	}
	else {

		if (isMoneyTransactionSuccessful) //장비엔 실패했는데 돈은 계산이 된경우, 환불.
		{
			if (AddMoney(sourceSlot.ItemInstance->InvenItemData->PriceBuy))
			{
				_sourceInventory->RemoveMoney(sourceSlot.ItemInstance->InvenItemData->PriceBuy);
			}
		}
	}

	return equipDone;
}

void UJCInventoryComponent::ServerUnequipItem_Implementation(UJCInventoryComponent* _executingInventory, uint8 _equipSlotNo, UJCInventoryComponent* _targetInventory, bool _usePreferredCoordinates, FInvenPoint2D _preferredCoordinates, bool _isRotated /*= false*/)
{
	_executingInventory->UnequipItem(_equipSlotNo, _targetInventory, _usePreferredCoordinates, _preferredCoordinates, _isRotated);
}

bool UJCInventoryComponent::UnequipItem(uint8 _equipSlotNo, UJCInventoryComponent* _targetInventory, bool _usePreferredCoordinates, FInvenPoint2D _preferredCoordinates, bool _isRotated)
{
	if (_equipSlotNo == EQUIP_INVEN_SLOT_NO_NONE)
	{
		return false;
	}

	const FInvenEquipmentSlot TargetSlot = GetEquipmentSlotByType(_equipSlotNo);

	if (TargetSlot.Data.IsOccupied())
	{
		const int32 EquipmentSlotIndex = GetEquipmentSlotIndexByType(_equipSlotNo);
		
		int32 _addedQuantity = 0;
		bool bIsProcessDone = false;
		
		if(IsValid(_targetInventory))
		{
			bool isPlayerSelling = TargetInventoryType == ETargetInventoryType::Player && _targetInventory->TargetInventoryType == ETargetInventoryType::NPC;

			//인벤토리간의 아이템 이동이 있을때, 이것이 NPC -> Player의 무기 슬롯으로 이동이면, 아이템 구매로 간주한다.

			if (isPlayerSelling)
			{
				if (_targetInventory->RemoveMoney(TargetSlot.Data.ItemInstance->InvenItemData->PriceSell))
				{
					AddMoney(TargetSlot.Data.ItemInstance->InvenItemData->PriceSell);
				}
				else {
					return false; //판매자 쪽이든, 구매자 쪽이든 대금이 부족하면 아이템을 장착할수 없다.
				}
			}

			bIsProcessDone = _targetInventory->AddNewItem(TargetSlot.Data.ItemInstance->ItemDataArr, TargetSlot.Data.Quantity, _addedQuantity, _usePreferredCoordinates, _preferredCoordinates, _isRotated);

			if (!bIsProcessDone && isPlayerSelling) //아이템 추가에 실패할시 환불
			{
				if (_targetInventory->AddMoney(TargetSlot.Data.ItemInstance->InvenItemData->PriceSell))
				{
					RemoveMoney(TargetSlot.Data.ItemInstance->InvenItemData->PriceSell);
				}
			}
		}
		else {
			bIsProcessDone = true;
			_addedQuantity = TargetSlot.Data.Quantity;
		}

		if (bIsProcessDone && _addedQuantity == TargetSlot.Data.Quantity)
		{
			//EquipmentSlots[EquipmentSlotIndex].Data.OwnerInventory = nullptr;
			EquipmentSlots[EquipmentSlotIndex].Data.ItemInstance = nullptr;
			EquipmentSlots[EquipmentSlotIndex].Data.Quantity = 0;

			NotifyInventoryItemUnequipped(TargetSlot.Data.ItemInstance->EquipItemData, _equipSlotNo, TargetSlot.Data.Quantity);
			K2_OnInventoryItemUnequipped(TargetSlot.Data.ItemInstance->EquipItemData, _equipSlotNo, TargetSlot.Data.Quantity);

			if(IsValid(_targetInventory))
			{
				_targetInventory->NotifyInventoryUpdated();
				_targetInventory->NotifyInventoryWeightChanged();
			}

			return true;
		}
	}

	return false;
}

void UJCInventoryComponent::ServerDropItemOnSlot_Implementation(UJCInventoryComponent* _executingInventory, FInvenPoint2D _coordinates, uint8 _equipSlotNo)
{
	_executingInventory->DropItemOnSlot(_coordinates, _equipSlotNo);
}

bool UJCInventoryComponent::DropItemOnSlot(FInvenPoint2D _coordinates, uint8 _equipSlotNo)
{
	bool isEquipItem = false;

	FInvenSlot Slot = GetSlotByCoordinates(_coordinates);
	FInvenEquipmentSlot equipSlot;

	if (!Slot.IsValidSlot() || Slot.IsEmpty() || !Slot.IsOccupied())
	{
		equipSlot = GetEquipmentSlotByType(_equipSlotNo);

		if(equipSlot.Data.IsOccupied())
		{
			Slot = equipSlot.Data;
			isEquipItem = true;

		} else {

			return false;
		}
	}

	if (!Slot.ItemInstance->InvenItemData->bCanBeDropped)
	{
		return false;
	}

	if (!Slot.ItemInstance->InvenItemData->PickupInstanceClass)
	{
		return false;
	}

	const FInvenSlot DataCopy = Slot;
	
	int32 removedQuantity = 0;
    bool bIsRemoved = false;
	
	if (isEquipItem)
	{
		bIsRemoved = UnequipItem(_equipSlotNo, nullptr, false, FInvenPoint2D(), DataCopy.ItemInstance->IsRotated()); //밖에 버리는거기때문에 버리는 대상이 없다.

	} else {
		bIsRemoved = RemoveItemOnSlot(Slot, Slot.Quantity, removedQuantity);
	}

    if (bIsRemoved)
    {
		if (Slot.ItemInstance->InvenItemData->bIsDisposedWhenDropped)
		{
			return true;
		}

		FVector SpawnLocation;
		AJCGameItemBase* spawnedPickup = nullptr;

		//플레이어 인벤토리, 아이템 컨테이너 인벤토리에서 아이템 버리기 분기처리
		if (IsValid(OwningPlayerController))
		{
			spawnedPickup = ExecuteDropItemPhysics_Player(OwningPlayerController, DataCopy);
		}
		else
		{
			spawnedPickup = ExecuteDropItemPhysics_ItemContainer(DataCopy);
		}

		if (IsValid(spawnedPickup))
		{
			spawnedPickup->SetActorScale3D(DataCopy.ItemInstance->InvenItemData->PickupStaticMeshScale);

			UJCItemComponent_PickUp* pickupComp = spawnedPickup->GetPickupComponent();

			if (IsValid(pickupComp))
			{
				pickupComp->SetPickupData(DataCopy.ItemInstance, DataCopy.Quantity);
				return true;
			}
		}
		return false;
	}

	return false;
}

AJCGameItemBase* UJCInventoryComponent::ExecuteDropItemPhysics_Player(APlayerController* _PC, const FInvenSlot _DataCopy)
{
	AJCCharacter* charBase = Cast<AJCCharacter>(_PC->GetPawn());

	if (!IsValid(charBase))
	{
		return nullptr;
	}

	FVector start = charBase->GetActorLocation();
	FVector end = start + charBase->GetActorForwardVector() * PickupSpawnRadiusFromPlayer;

	return CheckDropItemVector(
						start,
						end,
						charBase,
						_DataCopy);
}

AJCGameItemBase* UJCInventoryComponent::ExecuteDropItemPhysics_ItemContainer(const FInvenSlot _DataCopy)
{
	if (!IsValid(GetOwner()))
	{
		return nullptr;
	}	

	FVector start = GetOwner()->GetActorLocation() + (GetOwner()->GetActorUpVector() * 70.0f);
	FVector end = start + (GetOwner()->GetActorForwardVector() * PickupSpawnRadiusFromPlayer);

	return CheckDropItemVector(
							start,
							end,					
							GetOwner(),
							_DataCopy);
}

AJCGameItemBase* UJCInventoryComponent::CheckDropItemVector(FVector _startVector, FVector _endVector, AActor* _ownerActor, const FInvenSlot _dataCopy)
{
	AJCGameItemBase* spawnedPickup = nullptr;

	FActorSpawnParameters spawnParams;
	spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	FCollisionQueryParams collisionParams;


	collisionParams.AddIgnoredActor(_ownerActor);

	if (IsDropItemPhysicsOn)
	{
		FHitResult outHit;
		FTransform arrowSpawnTransform;

		GetWorld()->LineTraceSingleByChannel(
			outHit,
			_startVector,
			_endVector,
			ECC_Visibility,
			collisionParams);

		//DrawDebugLine(
		//			GetWorld(),
		//			_startVector,
		//			_endVector,
		//			FColor(255, 0, 0),
		//			false, 3, 0,
		//			12.333);

		float spawnForwardVal = PickupSpawnRadiusFromPlayer;
		if (outHit.bBlockingHit)
		{
			//아이템 드롭할 때 0~PickupSpawnRadiusFromPlayer 사이의 값 구하기 -10은 임시적인 여유 거리
			spawnForwardVal = FMath::Clamp(outHit.Distance - 10.0f, 10.0f, PickupSpawnRadiusFromPlayer);
		}

		//spawnLocation = start;
		//spawnLocation += _PC->PlayerCameraManager->GetActorForwardVector() * PickupSpawnRadiusFromPlayer;
		FVector spawnLocation = _startVector;

		spawnLocation += _ownerActor->GetActorForwardVector() * spawnForwardVal;

		spawnedPickup = GetWorld()->SpawnActor<AJCGameItemBase>(_dataCopy.ItemInstance->InvenItemData->PickupInstanceClass, spawnLocation, FRotator(), spawnParams);
		check(spawnedPickup != nullptr);

		spawnedPickup->ItemDropForce();
	}
	else
	{
		//if (IsValid(GetOwner()))
		//{
		//	//spawnLocation = charBase->GetItemDropPosition();
		//	spawnLocation += GetOwner()->GetActorForwardVector() * PickupSpawnRadiusFromPlayer;
		//}
		//spawnedPickup = GetWorld()->SpawnActor<AJCGameItemBase>(_DataCopy.ItemInstance->InvenItemData->PickupInstanceClass, spawnLocation, FRotator(), spawnParams);
		//check(spawnedPickup != nullptr);
	}
	return spawnedPickup;
}

void UJCInventoryComponent::ServerTransferItemOnSlot_Implementation(UJCInventoryComponent* _executingInventory, FInvenPoint2D _coordinates, UJCInventoryComponent* _targetInventory, bool _isStack, bool _usePreferredCoordinates, FInvenPoint2D _preferredCoordinates, bool _isRotated)
{
	_executingInventory->TransferItemOnSlot(_coordinates, _targetInventory, _isStack, _usePreferredCoordinates, _preferredCoordinates, _isRotated);
}

bool UJCInventoryComponent::TransferItemOnSlot(FInvenPoint2D _coordinates, UJCInventoryComponent* _targetInventory, bool _isStack, bool _usePreferredCoordinates, FInvenPoint2D _preferredCoordinates, bool _isRotated)
{
	FInvenSlot _slot = GetSlotByCoordinates(_coordinates);

	if (!_slot.IsValidSlot())
	{
		return false;
	}

	if (_slot.IsEmpty())
	{
		return false;
	}

	if (!_slot.ItemInstance->InvenItemData->bCanBeDropped)
	{
		return false;
	}

	if (!IsValid(_targetInventory))
	{
		return false;
	}

	const FInvenSlot DataCopy = _slot;
	
	int addedQuantity = 0;

	bool bCanAddItem = true; 
	//아이템을 인벤토리에 추가할수 있는가? (판매/구매 프로세스인경우, 돈이 부족하다거나의 이유로 불가할수 있다.
	//기본적으로 판매/구매 프로세스가 아니면, 인벤토리간의 아이템 이동은 자유롭다.

	bool bHasAddedItemToTargetInventory = false; //인벤토리에 아이템을 추가하는데 성공하였는가?
	
	bool isPlayerBuying = TargetInventoryType == ETargetInventoryType::NPC && _targetInventory->TargetInventoryType == ETargetInventoryType::Player;
	bool isPlayerSelling = TargetInventoryType == ETargetInventoryType::Player && _targetInventory->TargetInventoryType == ETargetInventoryType::NPC;

	//인벤토리간의 아이템 이동이 있을때, 이것이 NPC <-> Player 간의 이동이면, 아이템 판매/구매로 간주한다.

	bool isMoneyTransactionSuccessful = false;

	if (isPlayerBuying)
	{
		if(_targetInventory->RemoveMoney(DataCopy.ItemInstance->InvenItemData->PriceBuy))
		{
			AddMoney(DataCopy.ItemInstance->InvenItemData->PriceBuy);
			isMoneyTransactionSuccessful = true;
		}
		else {
			bCanAddItem = false; //판매자 쪽이든, 구매자 쪽이든 대금이 부족하면 아이템을 추가할수 없다.
		}
	}
	else if (isPlayerSelling)
	{
		if(_targetInventory->RemoveMoney(DataCopy.ItemInstance->InvenItemData->PriceSell))
		{
			AddMoney(DataCopy.ItemInstance->InvenItemData->PriceSell);
			isMoneyTransactionSuccessful = true;
		}
		else {
			bCanAddItem = false; //판매자 쪽이든, 구매자 쪽이든 대금이 부족하면 아이템을 추가할수 없다.
		}
	}

	if(bCanAddItem) //아이템이 추가가 가능한 상태면
	{
		if (_isStack) //기존에 있는 아이템에 스택을 하는경우
		{
			bHasAddedItemToTargetInventory = _targetInventory->AddExistingItem(DataCopy.ItemInstance, _slot.Quantity, addedQuantity, _usePreferredCoordinates, _preferredCoordinates); //기존에 존재하는 아이템에 추가 시도.
		} else {
			bHasAddedItemToTargetInventory = _targetInventory->AddNewItem(DataCopy.ItemInstance->ItemDataArr, _slot.Quantity, addedQuantity, _usePreferredCoordinates, _preferredCoordinates, _isRotated); //새 인벤토리에 아이템을 좌표를 자동으로 잡아서 배치
		}
	}

	if (bHasAddedItemToTargetInventory) //새 인벤토리에 아이템을 추가하는데에 성공하면 기존 인벤토리에 있는 아이템은 삭제한다.
	{
		int32 removedQuantity = 0;

		const bool bIsRemovedFromPreviousInventory = RemoveItemOnSlot(_slot, _slot.Quantity, removedQuantity);

		if (bIsRemovedFromPreviousInventory)
		{
			return true;
		}
		else {
			PRINT_ERROR("###UJCInventoryComponent::TransferItemOnSlot - 다른 인벤토리로 아이템을 이전하는 도중에 기존의 인벤에서 아이템을 삭제하는데에 실패했습니다.");
		}
	}
	else {

		if (isMoneyTransactionSuccessful) //아이템 추가에 실패했는데 돈계산이 된경우, 환불.
		{
			if (isPlayerBuying)
			{
				if (_targetInventory->AddMoney(DataCopy.ItemInstance->InvenItemData->PriceBuy))
				{
					RemoveMoney(DataCopy.ItemInstance->InvenItemData->PriceBuy);
				}
			}
			else if (isPlayerSelling)
			{
				if (_targetInventory->AddMoney(DataCopy.ItemInstance->InvenItemData->PriceSell))
				{
					RemoveMoney(DataCopy.ItemInstance->InvenItemData->PriceSell);
				}
			}
		}

		PRINT_ERROR("###UJCInventoryComponent::TransferItemOnSlot - 다른 인벤토리로 아이템을 이전하는 도중에 새로운 인벤에 아이템을 추가하는데에 실패했습니다.");
	}

	return false;
}

bool UJCInventoryComponent::LootItem(AJCGameItemBase* _gameItem, int32& _lootedQuantity)
{
	_lootedQuantity = 0;
	
	if (_gameItem == nullptr)
	{
		return false;
	}

	UJCItemComponent_PickUp* pickupComp = _gameItem->GetPickupComponent();

	if (!IsValid(pickupComp))
	{
		return false;
	}

	int32 addedQuantity = 0;
	const bool bIsLooted = AddExistingItem(pickupComp->InvenItemInstance, pickupComp->Quantity, addedQuantity);

	_lootedQuantity = addedQuantity;
	
	if (bIsLooted)
	{
		if (pickupComp->Quantity - _lootedQuantity <= 0)
		{
			pickupComp->InvenItemInstance->Rename(nullptr, GetOwner()); //아이템이 파괴되야 하는경우, InvenItemInstance의 소유권을 완전히 인벤에 넘긴다.
			pickupComp->InvenItemInstance->OwnerInventory = this;

			_gameItem->Destroy();
		}
		else
		{
			pickupComp->Quantity = FMath::Clamp((pickupComp->Quantity - _lootedQuantity), 0, INT32_MAX);
		}

		return true;
	}
	
	return false;
}

void UJCInventoryComponent::SpawnItem(TArray<UJCItemDataBase*>& _itemDataArr, const int32 _quantity, const FTransform& Transform)
{
	if (_itemDataArr.IsEmpty())
	{
		return;
	}

	UJCItemData_Inventory* itemData_Inventory = FindItemDataByClass<UJCItemData_Inventory>(_itemDataArr);

	if (!IsValid(itemData_Inventory))
	{
		return;
	}

	if (!IsValid(itemData_Inventory))
	{
		return;
	}

	if (_quantity <= 0)
	{
		return;
	}

	if (!Transform.IsValid())
	{
		return;
	}

	if (!itemData_Inventory->bCanBeDropped)
	{
		return;
	}

	if (!itemData_Inventory->PickupInstanceClass)
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	UJCInvenItemInstance* ItemInstance = CreateItemInstance(_itemDataArr);
	if (ItemInstance == nullptr)
	{
		return;
	}
	
	/*AJCInvenPickup* SpawnedPickup = GetWorld()->SpawnActor<AJCInvenPickup>(_invenItemData->PickupInstanceClass, Transform.GetLocation(), Transform.GetRotation().Rotator(), SpawnParams);
	if (SpawnedPickup)
	{
		SpawnedPickup->SetActorScale3D(_invenItemData->PickupStaticMeshScale);
		SpawnedPickup->SetPickupData(ItemInstance, _quantity);
	}*/

	AJCGameItemBase* SpawnedPickup = GetWorld()->SpawnActor<AJCGameItemBase>(itemData_Inventory->PickupInstanceClass, Transform.GetLocation(), Transform.GetRotation().Rotator(), SpawnParams);
	if (SpawnedPickup)
	{
		SpawnedPickup->SetActorScale3D(itemData_Inventory->PickupStaticMeshScale);

		UJCItemComponent_PickUp* pickupComponent = SpawnedPickup->GetPickupComponent();

		if(IsValid(pickupComponent))
		{
			pickupComponent->SetPickupData(ItemInstance, _quantity);
		}
	}
}

void UJCInventoryComponent::ServerUseItemOnSlot_Implementation(FInvenPoint2D _coordinates)
{
	FInvenSlot _slot = GetSlotByCoordinates(_coordinates);

	if (_slot.IsEmpty())
	{
		return;
	}

	if (!_slot.IsValidSlot())
	{
		return;
	}

	if (!_slot.ItemInstance->InvenItemData->bCanBeConsumed)
	{
		return;
	}

	if (_slot.Quantity < _slot.ItemInstance->InvenItemData->ConsumedQuantityPerUsage)
	{
		return;
	}

	float consumeTime = _slot.ItemInstance->InvenItemData->ConsumeTime;
	if (_slot.ItemInstance->InvenItemData->ConsumeTime > 0.0f)
	{
		FTimerDelegate consumeItemDel = FTimerDelegate::CreateUObject(this, &UJCInventoryComponent::PreUseItemOnSlot, _slot); //N초 후에 태그 복구
		GetWorld()->GetTimerManager().SetTimer(ItemConsumeTimerHandle, consumeItemDel, consumeTime, false);

		ClientNotifyItemWaitingForDelayBeforeUse(_slot.ItemInstance->InvenItemData, _slot.ItemInstance->InvenItemData->ConsumedQuantityPerUsage);
	}
	else {

		UseItemOnSlot(_slot);
	}

}

void UJCInventoryComponent::ClientNotifyItemWaitingForDelayBeforeUse_Implementation(UJCItemData_Inventory* _itemDataInven, int32 _quantity)
{
	APlayerController* playerControllerPtr = Cast<APlayerController>(GetOwner());

	if (IsValid(playerControllerPtr))
	{
		/*AJCHUD* gameHUD = Cast<AJCHUD>(playerControllerPtr->GetHUD());
		if (IsValid(gameHUD))
		{
			gameHUD->ShowItemConsumeDelayUI(_itemDataInven, _quantity);
		}*/
	}

	if (IsValid(_itemDataInven))
	{
		FTimerDelegate detectCancelDel = FTimerDelegate::CreateUObject(this, &UJCInventoryComponent::DetectCancelItemUseTick); // 매 틱마다 플레이어의 움직임을 감지.
		GetWorld()->GetTimerManager().SetTimer(DetectItemCancelTickTimerHandle, detectCancelDel, GetWorld()->GetDeltaSeconds(), true);
	}
	else {

		if (DetectItemCancelTickTimerHandle.IsValid())
		{
			GetWorld()->GetTimerManager().ClearTimer(DetectItemCancelTickTimerHandle);
		}
	}
}

void UJCInventoryComponent::DetectCancelItemUseTick()
{
	UPawnMovementComponent* movementComp = OwningPlayerCharacterBase->GetMovementComponent();

	if (IsValid(movementComp))
	{
		if (movementComp->GetLastInputVector() != FVector::ZeroVector)
		{
			ServerCancelCurrentReadyToUseItemOnSlot();
		}
	}
}

void UJCInventoryComponent::ServerCancelCurrentReadyToUseItemOnSlot_Implementation()
{
	if (ItemConsumeTimerHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(ItemConsumeTimerHandle);
	}

	ClientNotifyItemWaitingForDelayBeforeUse(nullptr, 0);
}

void UJCInventoryComponent::PreUseItemOnSlot(FInvenSlot _slot)
{
	ServerCancelCurrentReadyToUseItemOnSlot();

	UseItemOnSlot(_slot);
}

void UJCInventoryComponent::UseItemOnSlot(FInvenSlot Slot)//(const FInvenSlot& Slot)
{
	if (Slot.IsEmpty())
	{
		return;
	}

	if (!Slot.IsValidSlot())
	{
		return;
	}
	
	if (!Slot.ItemInstance->InvenItemData->bCanBeConsumed)
	{
		return;
	}

	if (Slot.Quantity < Slot.ItemInstance->InvenItemData->ConsumedQuantityPerUsage)
	{
		return;
	}

	UJCInvenItemInstance* UsedItemInstance = Slot.ItemInstance;
	const int32 UsedQuantity = UsedItemInstance->InvenItemData->ConsumedQuantityPerUsage;

	int32 removedQuantity = 0;
	const bool bIsConsumed = RemoveItemOnSlot(Slot, Slot.ItemInstance->InvenItemData->ConsumedQuantityPerUsage, removedQuantity);
	if (bIsConsumed)
	{
		UsedItemInstance->OnUsed();
		NotifyInventoryItemUsed(UsedItemInstance->InvenItemData, UsedQuantity);
	}
}

bool UJCInventoryComponent::SetMoney(int32 _value)
{
	if (_value >= 0)
	{
		Money = FMath::Clamp(_value, 0, INT32_MAX);
		NotifyMoneyChanged();
	}

	return true;
}

bool UJCInventoryComponent::AddMoney(const int32 Value)
{
	if (Value > 0)
	{
		Money = FMath::Clamp(Money + Value, 0, INT32_MAX);
		NotifyMoneyChanged();
	}

	return true;
}

bool UJCInventoryComponent::RemoveMoney(const int32 Value)
{
	if (Money < Value)
	{
		return false;
	}

	if (Value > 0)
	{
		Money = FMath::Clamp(Money - Value, 0, INT32_MAX);
		NotifyMoneyChanged();
	}

	return true;
}

int32 UJCInventoryComponent::GetMoney()
{
	return Money;
}

bool UJCInventoryComponent::IsValidEquipmentSlots()
{
	if (EquipmentSlots.Num() <= 0)
	{
		return false;
	}
	
	for (const FInvenEquipmentSlot& EquipmentSlot: EquipmentSlots)
	{
		if (EquipmentSlot.EquipSlotNo == EQUIP_INVEN_SLOT_NO_NONE)
		{
			return false;
		}
	}

	int32 CountSlotType = 0;
	
	// check if equipment slots have some duplicate entries
	for (const FInvenEquipmentSlot& PrimarySlot: EquipmentSlots)
	{
		for (const FInvenEquipmentSlot& SecondarySlot: EquipmentSlots)
		{
			if (PrimarySlot.EquipSlotNo == SecondarySlot.EquipSlotNo)
			{
				CountSlotType++;
			}
		}

		if (CountSlotType > 1)
		{
			return false;
		}
		else
		{
			CountSlotType = 0;
		}
	}

	return true;
}

int32 UJCInventoryComponent::GetEmptyEquipmentSlotNo()
{
	for (int i=0; i<EquipmentSlots.Num(); i++)
	{
		if (EquipmentSlots[i].EquipSlotNo == 3)
		{
			return 1;
		}

		if (EquipmentSlots[i].Data.IsEmpty())
		{
			return EquipmentSlots[i].EquipSlotNo;
		}
	}

	return 1;
}

int32 UJCInventoryComponent::GetEmptyEquipmentQuickSlotNo()
{
	for (int i = 2; i < EquipmentSlots.Num(); i++)
	{
		if (EquipmentSlots[i].Data.IsEmpty())
		{
			return EquipmentSlots[i].EquipSlotNo;
		}
	}

	return 3;
}

FInvenEquipmentSlot UJCInventoryComponent::GetEquipmentSlotByType(const uint8 _equipSlotNo)
{
	for (const FInvenEquipmentSlot& Slot: EquipmentSlots)
	{
		if (Slot.EquipSlotNo == _equipSlotNo)
		{
			return Slot;
		}
	}

	return FInvenEquipmentSlot();
}

int32 UJCInventoryComponent::GetEquipmentSlotIndexByType(const uint8 _equipSlotNo)
{
	int32 Index = INDEX_NONE;
	for (const FInvenEquipmentSlot& Slot: EquipmentSlots)
	{
		Index++;
		
		if (Slot.EquipSlotNo == _equipSlotNo)
		{
			return Index;
		}
	}

	return INDEX_NONE;
}

bool UJCInventoryComponent::AddExistingItem_Internal(const UJCInvenItemInstance* ItemInstance, const int32 _quantity, int32& _addedQuantity)
{
	_addedQuantity = 0;
	UJCItemData_Inventory* InvenItemData = ItemInstance->InvenItemData;
	
	if (IsFull())
	{
		NotifyInventoryInsufficientSpace();
		return false;
	}
	
	if (InvenItemData == nullptr)
	{
		return false;
	}
	
	int32 remainingQuantity = _quantity;
	
	if (InvenItemData->bCanBeStacked)
	{
		if (DoesItemExist(InvenItemData))
		{
			for (FInvenSlot& Slot: Slots)
			{
				const bool bCanStack = !Slot.IsOnMaxStackSize() && Slot.ItemInstance->InvenItemData == InvenItemData;
				if (bCanStack)
				{
					const int32 missingStackQuantity = Slot.GetMissingStackQuantity();
				
					if (remainingQuantity <= missingStackQuantity)
					{
						if (!CanCarryItem(InvenItemData, missingStackQuantity))
						{
							NotifyInventoryInsufficientSpace();
							return false;
						}
					
						Slot.UpdateQuantity(missingStackQuantity);
						_addedQuantity += missingStackQuantity;
						remainingQuantity -= missingStackQuantity;
						
						return true;
					}
	
					if (!CanCarryItem(InvenItemData, missingStackQuantity))
					{
						NotifyInventoryInsufficientSpace();
						return false;
					}
				
					Slot.UpdateQuantity(missingStackQuantity);
					_addedQuantity += missingStackQuantity;
					remainingQuantity -= missingStackQuantity;
				}
			}
		}
	
		while (remainingQuantity >= InvenItemData->MaxStackSize)
		{
			UJCInvenItemInstance* NewItemInstance = CreateItemInstance(ItemInstance->ItemDataArr);
			check(NewItemInstance != nullptr);
	
			FInvenPoint2D CoordsWhereItemCanFit = GetFreeCellWhereItemCanFit(NewItemInstance);
			if (IsWithinBoundaries(CoordsWhereItemCanFit) && CanCarryItem(InvenItemData, InvenItemData->MaxStackSize))
			{
				NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFit;
				
				FInvenSlot NewSlot = FInvenSlot(NewItemInstance, InvenItemData->MaxStackSize, this);
				Slots.Add(NewSlot);
	
				_addedQuantity += InvenItemData->MaxStackSize;
				remainingQuantity -= InvenItemData->MaxStackSize;
			}
			else
			{
				// try to rotate the InvenItemData and see if it fits
				if (InvenItemData->CanBeRotated())
				{
					NewItemInstance->Rotate();
					FInvenPoint2D CoordsWhereItemCanFitRotated = GetFreeCellWhereItemCanFit(NewItemInstance);
	
					if (IsWithinBoundaries(CoordsWhereItemCanFitRotated) && CanCarryItem(InvenItemData, InvenItemData->MaxStackSize))
					{
						NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFitRotated;
	
						FInvenSlot NewSlot = FInvenSlot(NewItemInstance, InvenItemData->MaxStackSize, this);
						Slots.Add(NewSlot);
	
						_addedQuantity += InvenItemData->MaxStackSize;
						remainingQuantity -= InvenItemData->MaxStackSize;
					}
					else
					{
						NotifyInventoryInsufficientSpace();
						return false;
					}
				}
				else
				{
					NotifyInventoryInsufficientSpace();
					return false;
				}
			}
		}
		
		if (remainingQuantity > 0)
		{
			UJCInvenItemInstance* NewItemInstance = CreateItemInstance(ItemInstance->ItemDataArr);
			check(NewItemInstance != nullptr);
	
			const FInvenPoint2D CoordsWhereItemCanFit = GetFreeCellWhereItemCanFit(NewItemInstance);
			if (IsWithinBoundaries(CoordsWhereItemCanFit) && CanCarryItem(InvenItemData, remainingQuantity))
			{
				NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFit;
	
				const FInvenSlot NewSlot = FInvenSlot(NewItemInstance, remainingQuantity, this);
				Slots.Add(NewSlot);
	
				_addedQuantity += remainingQuantity;
	
				return true;
			}
			else
			{
				// try to rotate the InvenItemData and see if it fits
				if (InvenItemData->CanBeRotated())
				{
					NewItemInstance->Rotate();
					const FInvenPoint2D CoordsWhereItemCanFitRotated = GetFreeCellWhereItemCanFit(NewItemInstance);
	
					if (IsWithinBoundaries(CoordsWhereItemCanFitRotated) && CanCarryItem(InvenItemData, remainingQuantity))
					{
						NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFitRotated;
	
						const FInvenSlot NewSlot = FInvenSlot(NewItemInstance, remainingQuantity, this);
						Slots.Add(NewSlot);
	
						_addedQuantity += remainingQuantity;
	
						return true;
					}
					else
					{
						NotifyInventoryInsufficientSpace();
						return false;
					}
				}
				else
				{
					NotifyInventoryInsufficientSpace();
					return false;
				}
			}
		}
	
		return true;
	}
	
	while (remainingQuantity > 0)
	{
		UJCInvenItemInstance* NewItemInstance = CreateItemInstance(ItemInstance->ItemDataArr);
		check(NewItemInstance != nullptr);
	
		const FInvenPoint2D CoordsWhereItemCanFit = GetFreeCellWhereItemCanFit(NewItemInstance);
		if (IsWithinBoundaries(CoordsWhereItemCanFit) && CanCarryItem(InvenItemData, 1))
		{
			NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFit;
	
			const FInvenSlot NewSlot = FInvenSlot(NewItemInstance, 1, this);
			Slots.Add(NewSlot);
	
			_addedQuantity += 1;
			remainingQuantity -= 1;
		}
		else
		{
			// try to rotate the InvenItemData and see if it fits
			if (InvenItemData->CanBeRotated())
			{
				NewItemInstance->Rotate();
				const FInvenPoint2D CoordsWhereItemCanFitRotated = GetFreeCellWhereItemCanFit(NewItemInstance);
	
				if (IsWithinBoundaries(CoordsWhereItemCanFitRotated) && CanCarryItem(InvenItemData, 1))
				{
					NewItemInstance->TopLeftCoordinates = CoordsWhereItemCanFitRotated;
	
					const FInvenSlot NewSlot = FInvenSlot(NewItemInstance, 1, this);
					Slots.Add(NewSlot);
	
					_addedQuantity += 1;
					remainingQuantity -= 1;
				}
				else
				{
					NotifyInventoryInsufficientSpace();
					return false;
				}
			}
			else
			{
				NotifyInventoryInsufficientSpace();
				return false;
			}
		}
	}

	return true;
}

void UJCInventoryComponent::SetOverlappedCanInteractActor(TScriptInterface<IJCCanInteractActor> _overlappedCanInteractActor, bool _overlap)
{
	if (GetNetMode() == ENetMode::NM_Client)
	{
		return;
	}

	if (_overlap)
	{
		OverlappedCanInteractActorArr.Add(_overlappedCanInteractActor);
	}
	else
	{
		OverlappedCanInteractActorArr.Remove(_overlappedCanInteractActor);
	}

	if (GetNetMode() == ENetMode::NM_Standalone)
	{
		OnRep_OverlappedCanInteractActor(OverlappedCanInteractActorArr);
	}
}

//UJCGA_CheckInteractActor에서 애니메이션 실행 여부 판단을 위해 수정
void UJCInventoryComponent::SortOverlappedCanInteractActor()
{
	//if (GetNetMode() == ENetMode::NM_Client)
	//{
	//	return;
	//}
	//equipComp->DeleteInteractMappingContext();
	if (OwningPlayerCharacterBase == nullptr)
	{
		return;
	}
	
	//ClientResetMapingContext(_playerCharBase);

	if(GetNetMode() == NM_DedicatedServer || GetNetMode() == NM_Standalone)
	{
		if (OverlappedCanInteractActorArr.Num() != 0)
		{
			UE_LOG(LogTemp, Log, TEXT("SortOverlappedItem"));
			AJCCharacter* playerCharBase = OwningPlayerCharacterBase;
		
			OverlappedCanInteractActorArr.Sort([playerCharBase](const TScriptInterface<IJCCanInteractActor>& _actor1, const TScriptInterface<IJCCanInteractActor>& _actor2) {
				return Cast<AActor>(_actor1->_getUObject())->GetDistanceTo(playerCharBase) < Cast<AActor>(_actor2->_getUObject())->GetDistanceTo(playerCharBase); });
		}
	}

}

void UJCInventoryComponent::ExecuteInteractFunction(TScriptInterface<IJCCanInteractActor> _OverlappedCanInteractActor)
{
	if (_OverlappedCanInteractActor == nullptr)
	{
		return;
	}

	if (GetNetMode() == NM_DedicatedServer || GetNetMode() == NM_Standalone)
	{
		if (_OverlappedCanInteractActor != nullptr)
		{
			_OverlappedCanInteractActor.GetInterface()->GetCanInteractActorSetting().InteractComponent->ExecuteInteractFunction(_OverlappedCanInteractActor, OwningPlayerCharacterBase, this);
		}
	}
}

void UJCInventoryComponent::OnRep_OverlappedCanInteractActor(TArray<TScriptInterface<IJCCanInteractActor>> _lastCanInteractActor)
{
	APlayerController* playerControllerPtr = Cast<APlayerController>(GetOwner());

	if (IsValid(playerControllerPtr))
	{
		AJCHUD* gameHUD = Cast<AJCHUD>(playerControllerPtr->GetHUD());
		if (IsValid(gameHUD->InventoryWidget))
		{
			//인벤토리 오픈중에는 NoticeUI무시
			if (gameHUD->InventoryWidget->IsVisible())
			{
				//인벤토리 열였을 때 움직여서 Overlap이 해제되면
				gameHUD->OnToggleInteractText(false);
				return;
			}
		}
		gameHUD->OnToggleInteractText(OverlappedCanInteractActorArr.Num() != 0);
	}
}

void UJCInventoryComponent::NotifyInventoryInitialized()
{
	OnInventoryInitialized.Broadcast();
	K2_OnInventoryInitialized();

	ClientNotifyInventoryInitialized();
}

void UJCInventoryComponent::ClientNotifyInventoryInitialized_Implementation()
{
	if(GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		OnInventoryInitialized.Broadcast();
		K2_OnInventoryInitialized();
	}
}

void UJCInventoryComponent::NotifyInventoryUpdated()
{
	OnInventoryUpdated.Broadcast();
	K2_OnInventoryUpdated();

	//Client RPC 대신 OnRep_Slots 호출.
}

void UJCInventoryComponent::OnRep_Slots()
{
	if (GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		OnInventoryUpdated.Broadcast();
		K2_OnInventoryUpdated();
	}
}

void UJCInventoryComponent::NotifyInventoryInsufficientSpace()
{
	OnInsufficientSpace.Broadcast();
	K2_OnInventoryInsufficientSpace();

	ClientNotifyInventoryInsufficientSpace();
}

void UJCInventoryComponent::ClientNotifyInventoryInsufficientSpace_Implementation()
{
	if (GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		OnInsufficientSpace.Broadcast();
		K2_OnInventoryInsufficientSpace();
	}
}

void UJCInventoryComponent::NotifyInventoryWeightChanged()
{
	OnWeightChanged.Broadcast();
	K2_OnInventoryWeightChanged();

	ClientNotifyInventoryWeightChanged(CurrentWeight);
}

void UJCInventoryComponent::ClientNotifyInventoryWeightChanged_Implementation(float _weight)
{
	CurrentWeight = _weight;

	if (GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		OnWeightChanged.Broadcast();
		K2_OnInventoryWeightChanged();
	}
}

void UJCInventoryComponent::NotifyInventoryItemAdded(UJCItemData_Inventory* _invenItemData, const int32 _quantity)
{
	OnItemAdded.Broadcast(_invenItemData, _quantity);
	K2_OnInventoryItemAdded(_invenItemData, _quantity);

	ClientNotifyInventoryItemAdded(_invenItemData, _quantity);
}

void UJCInventoryComponent::ClientNotifyInventoryItemAdded_Implementation(UJCItemData_Inventory* _invenItemData, int32 _quantity)
{
	if (GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		OnItemAdded.Broadcast(_invenItemData, _quantity);
		K2_OnInventoryItemAdded(_invenItemData, _quantity);
	}
}

void UJCInventoryComponent::NotifyInventoryItemRemoved(UJCItemData_Inventory* _invenItemData, const int32 _quantity)
{
	OnItemRemoved.Broadcast(_invenItemData, _quantity);
	K2_OnInventoryItemRemoved(_invenItemData, _quantity);

	ClientNotifyInventoryItemRemoved(_invenItemData, _quantity);
}

void UJCInventoryComponent::ClientNotifyInventoryItemRemoved_Implementation(UJCItemData_Inventory* _invenItemData, int32 _quantity)
{
	if (GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		OnItemRemoved.Broadcast(_invenItemData, _quantity);
		K2_OnInventoryItemRemoved(_invenItemData, _quantity);
	}
}

void UJCInventoryComponent::NotifyMoneyChanged()
{
	OnMoneyChanged.Broadcast();
	K2_OnMoneyChanged();

	ClientNotifyMoneyChanged(Money);
}

void UJCInventoryComponent::ClientNotifyMoneyChanged_Implementation(int _money)
{
	Money = _money;

	if (GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		OnMoneyChanged.Broadcast();
		K2_OnMoneyChanged();
	}
}

void UJCInventoryComponent::NotifyEquipSlotsUpdated()
{
	OnEquipSlotsUpdated.Broadcast();
	K2_OnEquipSlotsUpdated();

	//Client RPC 대신 OnRep_EquipmentSlots 호출.
}

void UJCInventoryComponent::OnRep_EquipmentSlots()
{
	if (GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		OnEquipSlotsUpdated.Broadcast();
		K2_OnEquipSlotsUpdated();
	}
}

void UJCInventoryComponent::NotifyInventoryItemEquipped(UJCItemData_EquipBase* _equipItemData, uint8 _equipSlotNo, const int32 _quantity)
{
	OnItemEquipped.Broadcast(_equipItemData, _equipSlotNo, _quantity);
	K2_OnInventoryItemEquipped(_equipItemData, _equipSlotNo, _quantity);

	ClientNotifyInventoryItemEquipped(_equipItemData, _equipSlotNo, _quantity);
}

void UJCInventoryComponent::ClientNotifyInventoryItemEquipped_Implementation(UJCItemData_EquipBase* _equipItemData, uint8 _equipSlotNo, int32 _quantity)
{
	if (GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		OnItemEquipped.Broadcast(_equipItemData, _equipSlotNo, _quantity);
		K2_OnInventoryItemEquipped(_equipItemData, _equipSlotNo, _quantity);
	}
}

void UJCInventoryComponent::NotifyInventoryItemUnequipped(UJCItemData_EquipBase* _equipItemData, uint8 _equipSlotNo, const int32 _quantity)
{
	OnItemUnequipped.Broadcast(_equipItemData, _equipSlotNo, _quantity);
	K2_OnInventoryItemUnequipped(_equipItemData, _equipSlotNo, _quantity);

	ClientNotifyInventoryItemUnequipped(_equipItemData, _equipSlotNo, _quantity);
}

void UJCInventoryComponent::ClientNotifyInventoryItemUnequipped_Implementation(UJCItemData_EquipBase* _equipItemData, uint8 _equipSlotNo, int32 _quantity)
{
	if (GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		OnItemUnequipped.Broadcast(_equipItemData, _equipSlotNo, _quantity);
		K2_OnInventoryItemUnequipped(_equipItemData, _equipSlotNo, _quantity);
	}
}

void UJCInventoryComponent::NotifyInventoryItemUsed(UJCItemData_Inventory* _invenItemData, const int32 _quantity)
{
	OnItemUsed.Broadcast(_invenItemData, _quantity);
	K2_OnInventoryItemUsed(_invenItemData, _quantity);

	ClientNotifyInventoryItemUsed(_invenItemData, _quantity);
}

void UJCInventoryComponent::ClientNotifyInventoryItemUsed_Implementation(UJCItemData_Inventory* _invenItemData, int32 _quantity)
{
	if (GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		OnItemUsed.Broadcast(_invenItemData, _quantity);
		K2_OnInventoryItemUsed(_invenItemData, _quantity);
	}
}

void UJCInventoryComponent::ClientInventoryDelayOpenUI_Implementation(float _delayTime)
{
	APlayerController* playerControllerPtr = Cast<APlayerController>(GetOwner());

	if (IsValid(playerControllerPtr))
	{
		/*AJCInGameHUD* inGameHUD = Cast<AJCInGameHUD>(playerControllerPtr->GetHUD());
		if (IsValid(inGameHUD))
		{
			inGameHUD->StartTimer(_delayTime, "Searching");

			if (_delayTime > 0.0f)
			{
				IsLootingInProgress = true;
			}
			else {
				IsLootingInProgress = false;
			}
		}*/
	}
}


void UJCInventoryComponent::MulticastForceUpdateSlotCoordinatesAtIndex_Implementation(int32 _index, FInvenPoint2D _coordinates, bool _isRotated)
{
	if (GetNetMode() == NM_Client && GetNetMode() != NM_Standalone)
	{
		if (_index >= 0 && _index < Slots.Num())
		{
			Slots[_index].ItemInstance->TopLeftCoordinates = _coordinates;

			if (_isRotated)
			{
				if(!Slots[_index].ItemInstance->IsRotated())
				{
					Slots[_index].ItemInstance->Rotate();
				}
			}
			else {
				Slots[_index].ItemInstance->ResetRotation();
			}

			OnRep_Slots();
		}
	}
}

void UJCInventoryComponent::Client_ChangeCanTraceRootActor_Implementation(bool _Flag)
{
	//UE_LOG(LogTemp, Log, TEXT("CanTraceRootActor %d"), _Flag);
	APlayerController* playerControllerPtr = Cast<APlayerController>(GetOwner());

	if (IsValid(playerControllerPtr))
	{
		AJCHUD* gameHUD = Cast<AJCHUD>(playerControllerPtr->GetHUD());
		if (IsValid(gameHUD))
		{
			gameHUD->OnToggleInteractText(_Flag);
		}
	}
}

void UJCInventoryComponent::Client_SetTraceOverlayMaterial_Implementation(const TScriptInterface<IJCCanInteractActor>& _canTraceRootActor, bool _Flag)
{	
	if (_canTraceRootActor == nullptr)
	{
		return;
	}
	_canTraceRootActor->SetTraceOverlayMaterial(_Flag);
}

void UJCInventoryComponent::RegisterGrid(UJCInvenGridWidget* _gridWidget)
{
	GridWidget = _gridWidget;
}

//인벤이 꺼져있으면 켜고, 켜져있으면 끕니다.
void UJCInventoryComponent::ClientOnLootToggle_Implementation(UJCInventoryComponent* _targetInventory)
{	
	/*if (GetNetMode() == NM_Client)
	{
		return;
	}*/
	if (!IsValid(OwningPlayerController))
	{
		return;
	}

	IsLootingInProgress = false;

	OwningPlayerController->SetTargetInventoryComponent(_targetInventory);

	AJCHUD* wwHUD = Cast<AJCHUD>(OwningPlayerController->GetHUD());

	if (IsValid(wwHUD))
	{
		if (IsValid(wwHUD->InventoryWidget))
		{
			if (!wwHUD->InventoryWidget->IsVisible())
			{				
				ClientOnLoot(true);
			}
			else
			{
				ClientOnLoot(false);
			}
		}
		else {
			
			ClientOnLoot(true);
		}
	}
}

void UJCInventoryComponent::ClientOnLoot_Implementation(bool _flag)
{
	if (!IsValid(OwningPlayerController))
	{
		return;
	}

	ToggleInventoryWidget(_flag);
}

void UJCInventoryComponent::ToggleInventoryWidget(bool _flag)
{
	IsInventoryOpened = _flag;

	AJCHUD* wwHUD = Cast<AJCHUD>(OwningPlayerController->GetHUD());

	if (IsValid(wwHUD))
	{
		wwHUD->OnToggleInventoryWidget(_flag);
		if (_flag == false)
		{
			//인벤토리를 닫을 때 overlap되거나 trace중인 액터가 있다면 InteractText출력 아닐 시 출력 x
			wwHUD->OnToggleInteractText(OverlappedCanInteractActorArr.Num() != 0 || CanTraceRootActor != nullptr);
		}
	}
}

void UJCInventoryComponent::OnToggleInventoryWidget()
{
	//인벤토리 열고 닫힐때 인벤토리 컴포넌트에서 수행할 내용 여기에.
	IsInventoryOpened = !IsInventoryOpened;
	ToggleInventoryWidget(IsInventoryOpened);

}

void UJCInventoryComponent::OnInitializeSetupPlayerInputComponent()
{
	if (IsMappingForInventoryDone)
	{
		return;
	}

	UEnhancedInputComponent* enhancedInputComp = OwningPlayerCharacterBase->GetEnhancedInputComponent();

	if (IsValid(enhancedInputComp))
	{
		//Looting
		enhancedInputComp->BindAction(LootAction, ETriggerEvent::Started, this, &UJCInventoryComponent::Loot);
		enhancedInputComp->BindAction(ToggleInventoryAction, ETriggerEvent::Started, this, &UJCInventoryComponent::OnToggleInventoryWidget);

		IsMappingForInventoryDone = true;
	}
}

//클라에 인터렉트 텍스트 ON/OFF 요청
void UJCInventoryComponent::ClientToggleInteractText_Implementation(bool _flag)
{
	if (!IsValid(OwningPlayerController))
	{
		return;
	}

	AJCHUD* wwHUD = Cast<AJCHUD>(OwningPlayerController->GetHUD());

	if (IsValid(wwHUD))
	{
		wwHUD->OnToggleInteractText(_flag);
	}
}

void UJCInventoryComponent::ApplyGameplayEffectFromInvenItemData_Acquire(UJCItemData_Inventory* _invenItemData, int32 _quantity)
{
	if (!IsValid(OwningPlayerCharacterBase))
	{
		return;
	}

	AJCPlayerState* ingamePS = OwningPlayerCharacterBase->GetPlayerState<AJCPlayerState>();

	if (!IsValid(ingamePS))
	{
		return;
	}

	for (TSubclassOf<UGameplayEffect> gameplayEffectSubClass : _invenItemData->ItemTagGameplayEffectArrOnAcquire)
	{
		UGameplayEffect* appliedGameplayEffect;
		FGameplayTagContainer appliedTagResults;
		FActiveGameplayEffectHandle appliedGameplayEffectHandle;

		ingamePS->ApplyGameEffect(gameplayEffectSubClass, appliedGameplayEffect, appliedTagResults, appliedGameplayEffectHandle);
	}
}

void UJCInventoryComponent::RemoveGameplayEffectFromInvenItemData_Acquire(UJCItemData_Inventory* _invenItemData, int32 _quantity)
{
	if (!IsValid(OwningPlayerCharacterBase))
	{
		return;
	}

	AJCPlayerState* ingamePS = OwningPlayerCharacterBase->GetPlayerState<AJCPlayerState>();

	if (!IsValid(ingamePS))
	{
		return;
	}

	for (TSubclassOf<UGameplayEffect> gameplayEffectSubClass : _invenItemData->ItemTagGameplayEffectArrOnAcquire)
	{
		ingamePS->RemoveGameEffect(gameplayEffectSubClass);
	}
}

void UJCInventoryComponent::ApplyGameplayEffectFromInvenItemData_Used(UJCItemData_Inventory* _invenItemData, int32 _quantity)
{
	if (!IsValid(OwningPlayerCharacterBase))
	{
		return;
	}

	AJCPlayerState* ingamePS = OwningPlayerCharacterBase->GetPlayerState<AJCPlayerState>();

	if (!IsValid(ingamePS))
	{
		return;
	}

	for (TSubclassOf<UGameplayEffect> gameplayEffectSubClass : _invenItemData->ItemTagGameplayEffectArrOnUse)
	{
		UGameplayEffect* appliedGameplayEffect;
		FGameplayTagContainer appliedTagResults;
		FActiveGameplayEffectHandle appliedGameplayEffectHandle;

		ingamePS->ApplyGameEffect(gameplayEffectSubClass, appliedGameplayEffect, appliedTagResults, appliedGameplayEffectHandle);
	}
}

void UJCInventoryComponent::RemoveGameplayEffectFromInvenItemData_Used(UJCItemData_Inventory* _invenItemData, int32 _quantity)
{
	if (!IsValid(OwningPlayerCharacterBase))
	{
		return;
	}

	AJCPlayerState* ingamePS = OwningPlayerCharacterBase->GetPlayerState<AJCPlayerState>();

	if (!IsValid(ingamePS))
	{
		return;
	}

	for (TSubclassOf<UGameplayEffect> gameplayEffectSubClass : _invenItemData->ItemTagGameplayEffectArrOnUse)
	{
		ingamePS->RemoveGameEffect(gameplayEffectSubClass);
	}
}

void UJCInventoryComponent::ClientRequestSaveCurrentInventorySlots_Implementation()
{
	SaveCurrentInventorySlotsOffline();
}

void UJCInventoryComponent::SaveCurrentInventorySlotsOffline()
{
	UJCSaveGameInventoryOffline* saveGameInventoryOffline = Cast<UJCSaveGameInventoryOffline>(UGameplayStatics::CreateSaveGameObject(UJCSaveGameInventoryOffline::StaticClass()));
	saveGameInventoryOffline->SaveSlotName = FString::Printf(TEXT("InventoryData_%s"), *StaticEnum<ETargetInventoryType>()->GetNameStringByValue(static_cast<int64>(TargetInventoryType)));

	saveGameInventoryOffline->InventorySerializeData.Money = Money;

	for (int i=0; i<Slots.Num(); i++)
	{
		if (!Slots[i].IsValidSlot() || Slots[i].IsEmpty())
		{
			continue;
		}

		if (Slots[i].ItemInstance->InvenItemData->bCannotSaveOffline) //저장 불가로 설정된 아이템들은 저장할수 없습니다.
		{
			continue;
		}

		saveGameInventoryOffline->InventorySerializeData.InvenItemSlots.Add(Slots[i]);

		UJCInvenItemInstance* itemInstance = Slots[i].ItemInstance;

		if (IsValid(itemInstance))
		{
			if(!itemInstance->ItemDataArr.IsEmpty())
			{
				FItemInstanceSerialize itemInstanceSerialize;

				itemInstanceSerialize.bIsRotated = itemInstance->bIsRotated;
				itemInstanceSerialize.Size = itemInstance->Size;
				itemInstanceSerialize.SizeInCells = itemInstance->SizeInCells;
				itemInstanceSerialize.TopLeftCoordinates = itemInstance->TopLeftCoordinates;

				itemInstanceSerialize.DataArrPaths.SetNum(itemInstance->ItemDataArr.Num());

				for (int j = 0; j < itemInstance->ItemDataArr.Num(); j++)
				{
					FSoftObjectPath softObjectPath = UKismetSystemLibrary::GetSoftObjectPath(Slots[i].ItemInstance->ItemDataArr[j]);
					itemInstanceSerialize.DataArrPaths[j] = softObjectPath;
				}

				saveGameInventoryOffline->InventorySerializeData.InvenItemInstanceSerializeArr.Add(itemInstanceSerialize);

			}
		}
	}

	UGameplayStatics::SaveGameToSlot(saveGameInventoryOffline, saveGameInventoryOffline->SaveSlotName, saveGameInventoryOffline->UserIndex);
}


void UJCInventoryComponent::ClientRequestDeleteCurrentInventorySlots_Implementation()
{
	DeleteDefaultInventorySlots();
}

void UJCInventoryComponent::DeleteDefaultInventorySlots()
{
	UGameplayStatics::DeleteGameInSlot(TEXT("InventoryData_Player"), 0);
}

bool UJCInventoryComponent::LoadFromSavedInventorySlotsOffline(UJCSaveGameInventoryOffline*& _loadResult /*= nullptr*/)
{
	if (loadingSaveFileComplete)
	{
		return loadingSaveFileComplete;
	}

	UJCSaveGameInventoryOffline* loadGameInventoryOffline = Cast<UJCSaveGameInventoryOffline>(UGameplayStatics::CreateSaveGameObject(UJCSaveGameInventoryOffline::StaticClass()));
	loadGameInventoryOffline->SaveSlotName = FString::Printf(TEXT("InventoryData_%s"), *StaticEnum<ETargetInventoryType>()->GetNameStringByValue(static_cast<int64>(TargetInventoryType)));

	loadGameInventoryOffline = Cast<UJCSaveGameInventoryOffline>(UGameplayStatics::LoadGameFromSlot(loadGameInventoryOffline->SaveSlotName, loadGameInventoryOffline->UserIndex));

	if (IsValid(loadGameInventoryOffline))
	{
		loadingSaveFileComplete = ParseInventoryData(loadGameInventoryOffline->InventorySerializeData);

		if(loadingSaveFileComplete)
		{
			_loadResult = loadGameInventoryOffline;
		}
	}

	return loadingSaveFileComplete;
}

bool UJCInventoryComponent::ParseInventoryData(FInventorySerialize _inventorySerializeData)
{
	for (int j = 0; j <_inventorySerializeData.InvenItemSlots.Num(); j++)
	{
		Slots.Add(_inventorySerializeData.InvenItemSlots[j]);
	}

	Money = _inventorySerializeData.Money;

	FStreamableManager& streamable = UAssetManager::GetStreamableManager();

	for (int i = 0; i < _inventorySerializeData.InvenItemInstanceSerializeArr.Num(); i++)
	{
		FItemInstanceSerialize itemInstanceSerialize = _inventorySerializeData.InvenItemInstanceSerializeArr[i];

		TArray<UObject*> loadedAssets;

		TSharedPtr<FStreamableHandle> loadResultHandlePtr = streamable.RequestSyncLoad(itemInstanceSerialize.DataArrPaths); 
		
		if(loadResultHandlePtr.IsValid())
		{
			loadResultHandlePtr->GetLoadedAssets(loadedAssets);

			TArray<UJCItemDataBase*> dataArr;

			for (int j = 0; j < loadedAssets.Num(); j++)
			{
				dataArr.EmplaceAt(j, Cast<UJCItemDataBase>(loadedAssets[j]));
			}

			if (!dataArr.IsEmpty())
			{
				Slots[i].ItemInstance = CreateItemInstance(dataArr);
				Slots[i].OwnerInventory = this;

				Slots[i].ItemInstance->bIsRotated = itemInstanceSerialize.bIsRotated;
				Slots[i].ItemInstance->Size = itemInstanceSerialize.Size;
				Slots[i].ItemInstance->SizeInCells = itemInstanceSerialize.SizeInCells;
				Slots[i].ItemInstance->TopLeftCoordinates = itemInstanceSerialize.TopLeftCoordinates;
			}
		}
		else {
			return false;
		}
	}

	return true;
}

void UJCInventoryComponent::LoadSavedInventoryDataAndSubmitToServer(UJCSaveGameInventoryOffline*& _loadResult)
{
	if (GetNetMode() != NM_Client)
	{
		return;
	}

	UJCSaveGameInventoryOffline* loadedInventoryData = nullptr;

	if (LoadFromSavedInventorySlotsOffline(loadedInventoryData))
	{
		if(IsValid(loadedInventoryData))
		{
			ServerSubmitInventoryData(loadedInventoryData->InventorySerializeData);
		}
	}

	_loadResult = loadedInventoryData;
}

void UJCInventoryComponent::ServerSubmitInventoryData_Implementation(FInventorySerialize _inventorySerializeData)
{
	if (ParseInventoryData(_inventorySerializeData))
	{
		NotifyInventoryUpdated();
	}
}

void UJCInventoryComponent::ClientNotifyPossessionComplete_Implementation()
{
	OwningPlayerController = Cast<AJCPlayerController>(GetOwner());
	
	if (!IsValid(OwningPlayerController))
	{
		return;
	}

	OwningPlayerCharacterBase = Cast<AJCCharacter>(OwningPlayerController->GetPawn());
	
	if (!IsValid(OwningPlayerCharacterBase))
	{
		return;
	}


	AJCHUD* gameHUD = Cast<AJCHUD>(OwningPlayerController->GetHUD());

	if (IsValid(gameHUD))
	{
		OnItemAdded.AddUniqueDynamic(gameHUD, &AJCHUD::NotifyOnItemAdded);
		OnInsufficientSpace.AddUniqueDynamic(gameHUD, &AJCHUD::NotifyOnInventoryInsufficientSpace);

		//gameHUD->OnToggleInventoryWidgetDel.AddUniqueDynamic(this, &UJCInventoryComponent::ToggleInventoryWidget);
	}
	
	UJCSaveGameInventoryOffline* loadedInventoryData = nullptr;
	LoadSavedInventoryDataAndSubmitToServer(loadedInventoryData);

	OnInventoryUpdated.AddUniqueDynamic(this, &UJCInventoryComponent::SaveCurrentInventorySlotsOffline);
}