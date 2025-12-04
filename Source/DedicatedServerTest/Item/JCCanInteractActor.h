// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Library/JCEnumLibrary.h"
#include "JCCanInteractActor.generated.h"

class UJCGameplayAbilityBase;
class UJCInteractComponentBase;

USTRUCT(BlueprintType)
struct FCanInteractActorSetting
{
	GENERATED_BODY()

public:
	FCanInteractActorSetting()
	{}


public:
	UJCInteractComponentBase* InteractComponent;
};

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UJCCanInteractActor : public UInterface
{
	GENERATED_BODY()
};


class DEDICATEDSERVERTEST_API IJCCanInteractActor
{
	GENERATED_BODY()

public:
	virtual	FORCEINLINE FCanInteractActorSetting GetCanInteractActorSetting() const { return FCanInteractActorSetting(); }

	virtual void SetTraceOverlayMaterial(bool _bFlag){}
};

