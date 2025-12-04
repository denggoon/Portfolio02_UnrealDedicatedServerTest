// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Components/Interact/JCInteractComponent_Item.h"
#include "Item/InventorySystem/JCInventoryComponent.h"
#include "Item/JCGameItemBase.h"
#include "Item/JCItemDefinitionBase.h"
#include "Item/Data/JCItemData_Inventory.h"
#include "Item/JCCanInteractActor.h"
#include "Character/JCCharacter.h"
#include "PlayerController/JCPlayerController.h"

#include "JCLog.h"

UJCInteractComponent_Item::UJCInteractComponent_Item()
{
}

void UJCInteractComponent_Item::ExecuteInteractFunction(TScriptInterface<IJCCanInteractActor> _canInteractActor, AJCCharacter* _playerCharacterBase, UJCInventoryComponent* _inventoryComponent)
{
	Super::ExecuteInteractFunction(_canInteractActor, _playerCharacterBase, _inventoryComponent);

	if (GetNetMode() == NM_DedicatedServer || GetNetMode() == NM_Standalone)
	{
		AJCGameItemBase* lootItemBase = Cast<AJCGameItemBase>(_canInteractActor->_getUObject());

		//인터페이스로 빼야함
		if (IsValid(lootItemBase))
		{
			ExecuteLootGameItem(lootItemBase, _playerCharacterBase, _inventoryComponent);
		}
	}
}

void UJCInteractComponent_Item::ExecuteLootGameItem(AJCGameItemBase* _itemBase, AJCCharacter* _playerCharacterBase, UJCInventoryComponent* _inventoryComponent)
{
	if (GetNetMode() == NM_DedicatedServer || GetNetMode() == NM_Standalone)
	{
		if (!_itemBase->IsValidLowLevel())
		{
			PRINT_ERROR("###AJCCharacter::OnItemPickup - _pickupItemBase is null");
			return;
		}

		AJCPlayerController* playerController = Cast<AJCPlayerController>(_playerCharacterBase->GetController());
		if (!IsValid(playerController))
		{
			PRINT_ERROR("###AJCCharacter::OnItemPickup - playerController is null");
			return;
		}

		UJCItemData_Inventory* itemData_Inventory = _itemBase->GetItemDefinition()->FindItemDataByClass<UJCItemData_Inventory>();

		if (!IsValid(itemData_Inventory))
		{
			PRINT_ERROR("###AJCCharacter::itemData_Inventory - itemData_Inventory is null");
			return;
		}

		////루트 아이템, 아이템 컨테이너 다른 분기 처리에 필요
		////아직 분기 처리가 필요한 종류가 적기에 if문 사용
		if (itemData_Inventory->ItemType == EInvenItemType::ItemContainer)
		{
			UJCInventoryComponent* itemContainerInvenComp = Cast<UJCInventoryComponent>(_itemBase->GetComponentByClass(UJCInventoryComponent::StaticClass()));
			if (IsValid(itemContainerInvenComp))
			{
				_inventoryComponent->ClientOnLootToggle(itemContainerInvenComp);
			}
			else
			{
				PRINT_ERROR("JCGA_ItemPickUp::ActivateAbility 아이템 컨테이너에 인벤토리 컴포넌트가 없습니다 ");
			}
		}
		else
		{
			int rootedQuantity = 0;

			_inventoryComponent->LootItem(_itemBase, rootedQuantity);

			_inventoryComponent->ClientToggleInteractText(_inventoryComponent->OverlappedCanInteractActorArr.Num() != 0);
		}
	}

}