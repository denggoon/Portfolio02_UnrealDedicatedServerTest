// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/Components/Interact/JCInteractComponentBase.h"
#include "JCInteractComponent_Item.generated.h"

class IJCCanInteractActor;
class AJCCharacter;
class UJCInventoryComponent;
class AJCGameItemBase;

UCLASS()
class DEDICATEDSERVERTEST_API UJCInteractComponent_Item : public UJCInteractComponentBase
{
	GENERATED_BODY()

public:
	UJCInteractComponent_Item();
	
public:
	virtual void ExecuteInteractFunction(TScriptInterface<IJCCanInteractActor> _canInteractActor, AJCCharacter* _playerCharacterBase, UJCInventoryComponent* _inventoryComponent)override;

	void ExecuteLootGameItem(AJCGameItemBase* _itemBase, AJCCharacter* _playerCharacterBase, UJCInventoryComponent* _inventoryComponent);
};
