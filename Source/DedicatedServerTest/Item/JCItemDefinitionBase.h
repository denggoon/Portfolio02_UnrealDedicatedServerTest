// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "JCItemDefinitionBase.generated.h"

class UJCItemFunctionComponentBase;
class UJCItemDataBase;

UCLASS(Editinlinenew, meta = (BlueprintSpawnableComponent))
class DEDICATEDSERVERTEST_API UJCItemDefinitionBase : public UObject
{
	GENERATED_BODY()

public:
	UJCItemDefinitionBase();

private:
	//아이템 기능 컴포넌트 클래스 배열
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "ItemFunctionComponent", meta = (AllowPrivateAccess = "true"))
	TArray<TSubclassOf<UJCItemFunctionComponentBase>> ItemFunctionComponentClassArr;

	//아이템 기능 컴포넌트 ObjectRef 배열
	UPROPERTY()
	TArray<TObjectPtr<UJCItemFunctionComponentBase>> ItemFunctionComponentArr;

	//아이템 데이터 오브젝트 배열
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "ItemData", meta = (AllowPrivateAccess = "true"))
	TArray<UJCItemDataBase*> ItemDataArr;

public:
	//아이템 기능 컴포넌트 ObjectReference 추가
	void AddItemFunctionComponentArr(TObjectPtr <UJCItemFunctionComponentBase> _ItemFunctionComponentBase);

	//아이템 기능 컴포넌트의 ClassReference를 토대로 현재 부착된 기능 Component 반환
	UFUNCTION(BlueprintCallable, meta = (DeterminesOutputType = _ItemFunctionComponent))
	UJCItemFunctionComponentBase* FindItemFunctionComponentByClass(TSubclassOf<UJCItemFunctionComponentBase> _ItemFunctionComponent)const;

	template <typename ResultClass>
	ResultClass* FindItemFunctionComponentByClass() const
	{
		return (ResultClass*)FindItemFunctionComponentByClass(ResultClass::StaticClass());
	}

	//아이템 데이터 오브젝트의 ClassReference를 토대로 Object 반환
	UFUNCTION(BlueprintCallable, meta = (DeterminesOutputType = _ItemDataClass))
	UJCItemDataBase* FindItemDataByClass(TSubclassOf<UJCItemDataBase> _ItemDataClass)const;

	template <typename ResultClass>
	ResultClass* FindItemDataByClass() const
	{
		return (ResultClass*)FindItemDataByClass(ResultClass::StaticClass());
	}

	FORCEINLINE TArray<TSubclassOf<UJCItemFunctionComponentBase>> GetItemFunctionComponentClassArr()const { return ItemFunctionComponentClassArr; }

	UFUNCTION()
	TArray<UJCItemDataBase*>& GetItemDataArr() { return ItemDataArr; }
};
