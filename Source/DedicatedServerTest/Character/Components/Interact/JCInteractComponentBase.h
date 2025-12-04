// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Library/JCEnumLibrary.h"
#include "JCInteractComponentBase.generated.h"

class AJCCharacterBase;
class AJCGameItemBase;
class UJCInventoryComponent;
class IJCCanInteractActor;
class AJCCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DEDICATEDSERVERTEST_API UJCInteractComponentBase : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UJCInteractComponentBase();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	UPROPERTY(Replicated)
	EInteractAnimationType InteractAnimationType;

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void ExecuteInteractFunction(TScriptInterface<IJCCanInteractActor> _canInteractActor, AJCCharacter* _playerCharacterBase, UJCInventoryComponent* _inventoryComponent);
};
