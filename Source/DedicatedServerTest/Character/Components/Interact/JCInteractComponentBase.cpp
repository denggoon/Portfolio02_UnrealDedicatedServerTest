// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Components/Interact/JCInteractComponentBase.h"
#include "Item/JCCanInteractActor.h"
#include "Character/JCCharacter.h"
#include "Item/InventorySystem/JCInventoryComponent.h"
//#include "Map/LocationSetting/JCLadderActor.h"
#include "Net/UnrealNetwork.h"

// Sets default values for this component's properties
UJCInteractComponentBase::UJCInteractComponentBase()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UJCInteractComponentBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void UJCInteractComponentBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UJCInteractComponentBase, InteractAnimationType);
}

void UJCInteractComponentBase::ExecuteInteractFunction(TScriptInterface<IJCCanInteractActor> _canInteractActor, AJCCharacter* _playerCharacterBase, UJCInventoryComponent* _inventoryComponent)
{
	//_inventoryComponent->TryLoot(_inventoryComponent->OverlappedCanInteractActorArr[0]);

	if (!IsValid(_inventoryComponent))
	{
		return;
	}
	if (!IsValid(_playerCharacterBase))
	{
		return;
	}
}



