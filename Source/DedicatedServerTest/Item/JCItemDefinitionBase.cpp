// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/JCItemDefinitionBase.h"
#include "Item/FunctionComponent/JCItemFunctionComponentBase.h"
#include "Item/Data/JCItemDataBase.h"

UJCItemDefinitionBase::UJCItemDefinitionBase()
{
}

void UJCItemDefinitionBase::AddItemFunctionComponentArr(TObjectPtr<UJCItemFunctionComponentBase> _ItemFunctionComponentBase)
{
	ItemFunctionComponentArr.AddUnique(_ItemFunctionComponentBase);
}

UJCItemFunctionComponentBase* UJCItemDefinitionBase::FindItemFunctionComponentByClass(TSubclassOf<UJCItemFunctionComponentBase> _ItemFunctionComponent) const
{
	if (_ItemFunctionComponent)
	{
		for (TObjectPtr<UJCItemFunctionComponentBase> ItemFunctionComponent : ItemFunctionComponentArr)
		{
			if (ItemFunctionComponent && ItemFunctionComponent->IsA(_ItemFunctionComponent))
			{
				return ItemFunctionComponent;
			}
		}
	}

	return nullptr;
}

UJCItemDataBase* UJCItemDefinitionBase::FindItemDataByClass(TSubclassOf<UJCItemDataBase> _ItemDataClass)const
{
	if (_ItemDataClass != nullptr)
	{
		for (TObjectPtr<UJCItemDataBase> ItemData : ItemDataArr)
		{
			if (ItemData && ItemData->IsA(_ItemDataClass))
			{
				return ItemData;
			}
		}
	}

	return nullptr;
}
