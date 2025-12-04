// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"

#include "GameplayTagContainer.h"
#include "ActiveGameplayEffectHandle.h"

#include "JCPlayerState.generated.h"

/**
 * 
 */
class UJCAbilitySystemComponent;
class UJCAttributeSetBase;

UCLASS()
class DEDICATEDSERVERTEST_API AJCPlayerState : public APlayerState
{
	GENERATED_BODY()

public:

	AJCPlayerState();
	
public:
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:
	UJCAbilitySystemComponent* AbilitySystemComponent;

	UFUNCTION()
	UJCAbilitySystemComponent* GetAbilitySystemComponent() { return AbilitySystemComponent;  }

	UPROPERTY()
	UJCAttributeSetBase* AttributeSet;

	FORCEINLINE UJCAttributeSetBase* GetAttributeSet() const { return AttributeSet; }

public:

	UPROPERTY(Replicated)
	int SpawnPointIndex;

	FName MySpawnPointName; //내가 스폰될 위치의 이름.

public:

	FName& GetSpawnPointName();

public:
	//AbilitySystem 관련
	bool ApplyGameEffect(TSubclassOf<UGameplayEffect> _gameplayEffectClass, UGameplayEffect*& _appledGameplayEffect, FGameplayTagContainer& _appliedTagResults, FActiveGameplayEffectHandle& _effectHandle, float _level = 1.0f);
	bool RemoveGameEffect(TSubclassOf<UGameplayEffect> _gameplayEffectClass);
	bool HasGamePlayTag(FGameplayTag _tag);
};
