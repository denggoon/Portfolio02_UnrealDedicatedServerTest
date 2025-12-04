// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributeSet/JCAttributeSetBase.h"

#include "Net/UnrealNetwork.h"

#include "PlayerController/JCPlayerController.h"
#include "Character/JCCharacter.h"
#include "PlayerState/JCPlayerState.h"

void UJCAttributeSetBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	DOREPLIFETIME_CONDITION_NOTIFY(UJCAttributeSetBase, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UJCAttributeSetBase, MaxHealth, COND_None, REPNOTIFY_Always);
}

void UJCAttributeSetBase::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
}

void UJCAttributeSetBase::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);

	bool isHealthAttribute = Attribute == GetHealthAttribute();
	bool isMaxHealthAttribute = Attribute == GetMaxHealthAttribute();

	// Health값 변경이 되면 변경내용에 따른 로직 처리
	if (Attribute == GetHealthAttribute() || Attribute == GetMaxHealthAttribute())
	{
		ChangedHealth(Attribute, OldValue, NewValue);
	}
}

void UJCAttributeSetBase::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
}


void UJCAttributeSetBase::OnRep_Health(const FGameplayAttributeData& _OldHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UJCAttributeSetBase, Health, _OldHealth);
}

void UJCAttributeSetBase::OnRep_MaxHealth(const FGameplayAttributeData& _OldMaxHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UJCAttributeSetBase, MaxHealth, _OldMaxHealth);
}


void UJCAttributeSetBase::ChangedHealth(const FGameplayAttribute& _attribute, float _oldValue, float _newValue)
{
	bool isChangedHealth = _attribute == GetHealthAttribute();
	bool isChangedMaxHealth = _attribute == GetMaxHealthAttribute();
	if (isChangedHealth == false && isChangedMaxHealth == false)
	{
		return;
	}

	AJCPlayerController* ingamePC = Cast<AJCPlayerController>(GetActorInfo()->PlayerController);
	if (!IsValid(ingamePC))
	{
		return;
	}

	AJCCharacter* player = Cast<AJCCharacter>(ingamePC->GetPawn());
	if (!IsValid(player))
	{
		return;
	}

	AJCPlayerState* ingamePS = ingamePC->GetPlayerState<AJCPlayerState>();
	if (!IsValid(ingamePS))
	{
		return;
	}
	
	FGameplayTag maxHealthTag = FGameplayTag::RequestGameplayTag(FName("Character.State.Health.MaxHealth"));

	if (GetHealth() >= GetMaxHealth()) //체력이 최대치를 넘어서면
	{
		if (!ingamePS->HasGamePlayTag(maxHealthTag))
		{
			UGameplayEffect* appliedGameEffect = nullptr;
			FGameplayTagContainer appliedTagResults;
			FActiveGameplayEffectHandle appliedGameplayEffectHandle;

			ingamePS->ApplyGameEffect(player->GetTagMaxHealthEffectSubclass(), appliedGameEffect, appliedTagResults, appliedGameplayEffectHandle); //MaxHealth 태그 부여
		}
	}
	else {

		if (ingamePS->HasGamePlayTag(maxHealthTag))
		{
			ingamePS->RemoveGameEffect(player->GetTagMaxHealthEffectSubclass()); //MaxHealth 태그 제거
		}
	}
}