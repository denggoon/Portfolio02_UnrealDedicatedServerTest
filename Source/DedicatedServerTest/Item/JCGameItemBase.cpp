// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/JCGameItemBase.h"
#include "Item/JCItemDefinitionBase.h"
//#include "Character/JCCharacterBase.h"
#include "Character/Components/Interact/JCInteractComponent_Item.h"

// Sets default values
AJCGameItemBase::AJCGameItemBase():IsItemSpawnFromSpawner(false), DropItemForce(3000.0f)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	bReplicates = true;
	bNetLoadOnClient = false;
	SetReplicatingMovement(true);

	CanInteractActorSetting.InteractComponent = CreateDefaultSubobject<UJCInteractComponent_Item>(TEXT("InteractComponent_Item"));
	check(CanInteractActorSetting.InteractComponent != nullptr);
	CanInteractActorSetting.InteractComponent->InteractAnimationType = EInteractAnimationType::PickUp;
}

// Called when the game starts or when spawned
void AJCGameItemBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AJCGameItemBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AJCGameItemBase::InitItemMesh()
{
}

void AJCGameItemBase::SetItemSpawnFromSpawner()
{
	IsItemSpawnFromSpawner=true;
}

void AJCGameItemBase::ItemDropForce()
{
	SetItemPhysics(true);
	CheckPhysicsEnd();
}

