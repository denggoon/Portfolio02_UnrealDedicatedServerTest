// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/FunctionComponent/JCItemFunctionComponentBase.h"
#include "Item/JCItemDefinitionBase.h"
#include "Item/JCLootItemBase.h"

// Sets default values for this component's properties
UJCItemFunctionComponentBase::UJCItemFunctionComponentBase()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UJCItemFunctionComponentBase::BeginPlay()
{
	Super::BeginPlay();

	//이현우)해당 방식은 FunctionComponent의 Attach방식이 변경됨에 따라 수정될 예정
	//

	//ItemDefinition = Cast<AJCLootItemBase>(GetOwner())->GetItemDefinition();
	//check(ItemDefinition != nullptr);
	
}


// Called every frame
void UJCItemFunctionComponentBase::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

