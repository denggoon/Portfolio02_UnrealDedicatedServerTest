// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerState/JCPlayerState.h"
#include "PlayerController/JCPlayerController.h"
#include "GameMode/JCGameMode.h"
#include "Net/UnrealNetwork.h"
#include "AbilitySystem/JCAbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/JCAttributeSetBase.h"
#include "JCLog.h"

AJCPlayerState::AJCPlayerState()
{
	// Create ability system component, and set it to be explicitly replicated
	AbilitySystemComponent = CreateDefaultSubobject<UJCAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	//...

	AttributeSet = CreateDefaultSubobject<UJCAttributeSetBase>(TEXT("AttributeSet"));
}

void AJCPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AJCPlayerState, SpawnPointIndex);
}

FName& AJCPlayerState::GetSpawnPointName()
{
	switch (SpawnPointIndex)
	{
	case 0:
		MySpawnPointName = SpawnPointName::A;
		break;

	case 1:
		MySpawnPointName = SpawnPointName::B;
		break;

	case 2:
		MySpawnPointName = SpawnPointName::C;
		break;

	default:
		UE_LOG(LogTemp, Warning, TEXT("###AJCTrophyPlayerState - invalid spawn index! %d"), SpawnPointIndex);
		break;
	}

	return MySpawnPointName;
}

bool AJCPlayerState::ApplyGameEffect(TSubclassOf<UGameplayEffect> _gameplayEffectClass, UGameplayEffect*& _appledGameplayEffect, FGameplayTagContainer& _appliedTagResults, FActiveGameplayEffectHandle& _effectHandle, float _level /*= 1.0f*/)
{
	if (!IsValid(_gameplayEffectClass))
	{
		return false;
	}

	if (IsValid(AbilitySystemComponent))
	{
		_appledGameplayEffect = _gameplayEffectClass->GetDefaultObject<UGameplayEffect>();

		if (IsValid(_appledGameplayEffect))
		{
			_appledGameplayEffect->GetOwnedGameplayTags(_appliedTagResults);

			_effectHandle = AbilitySystemComponent->ApplyGameplayEffectToSelf(_appledGameplayEffect, _level, AbilitySystemComponent->MakeEffectContext());

			return true;
			
		}
	}

	return false;
}

bool AJCPlayerState::RemoveGameEffect(TSubclassOf<UGameplayEffect> _gameplayEffectClass)
{
	if (!IsValid(_gameplayEffectClass))
	{
		return false;
	}

	FGameplayTagContainer tagContainer;

	Cast<UGameplayEffect>(_gameplayEffectClass->GetDefaultObject())->GetOwnedGameplayTags(tagContainer); //해당 게임플레이 이펙트가 어떤 태그를 가지고 있는지 tagContainer에 저장

	TArray<FGameplayTag> gameplayTagArr;

	if (tagContainer.IsValid())
	{
		tagContainer.GetGameplayTagArray(gameplayTagArr);
	}

	if (!tagContainer.IsValid() || gameplayTagArr.IsEmpty())
	{
		PRINT_WARNING("###AJCPlayerState::RemoveGameEffect - %s 이펙트에는 아무런 태그도 붙어져 있지 않습니다.", *(_gameplayEffectClass->GetName()));
	}

	FString effectClassName = _gameplayEffectClass->GetDefaultObjectName().ToString();
	
	FGameplayEffectQuery effectQuery;

	effectQuery.EffectDefinition = _gameplayEffectClass;

	if (AbilitySystemComponent->RemoveActiveEffects(effectQuery) != 0)
	{
		PRINT_WARNING("###AJCPlayerState::RemoveGameEffect - %s 이펙트를 제거하는데 성공.", *effectClassName);
		return true;
	}

	return false;
}

bool AJCPlayerState::HasGamePlayTag(FGameplayTag _tag)
{
	if (!IsValid(AbilitySystemComponent))
	{
		return false;
	}

	return AbilitySystemComponent->HasMatchingGameplayTag(_tag);
}