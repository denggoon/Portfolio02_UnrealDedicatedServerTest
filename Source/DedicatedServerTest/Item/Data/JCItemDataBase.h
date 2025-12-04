// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Engine/DataAsset.h"

#include "JCItemDataBase.generated.h"

class UWorld;
/**
 * 
 */
UCLASS(Editinlinenew, BlueprintType, Blueprintable)
class DEDICATEDSERVERTEST_API UJCItemDataBase : public UPrimaryDataAsset
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, Category = "DataTable")
	int TableID;

public:
	//virtual void LoadDataTable(UWorld* World) {}
};
