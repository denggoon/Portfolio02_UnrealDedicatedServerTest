// Fill out your copyright notice in the Description page of Project Settings.


#include "UserWidget/HUD/JCInGameHUDWidget.h"
#include "UserWidget/HUD/JCNoticeWidget.h"

void UJCInGameHUDWidget::NativeConstruct()
{
}

void UJCInGameHUDWidget::SetKnockDownHealth(float _knockDownHealth)
{
}

void UJCInGameHUDWidget::SetKnockDownMaxHealth(float _knockDownMaxHealth)
{
}

void UJCInGameHUDWidget::SetStamina(float _stamina)
{
}

void UJCInGameHUDWidget::SetMaxStamina(float _maxStamina)
{
}

void UJCInGameHUDWidget::SetStaminaEnough(bool _isEnough)
{
}

void UJCInGameHUDWidget::SetCustomMessageDelayTime(float _multiDelayTime, float _singleDelayTime)
{
}

void UJCInGameHUDWidget::ShowNotiMessage(const FString& _text)
{
}

void UJCInGameHUDWidget::ShowActionText(const FString& _text)
{
	if (IsValid(NoticeWidget))
	{
		NoticeWidget->ShowActionText_Client(_text);
	}
}

void UJCInGameHUDWidget::StartTimer(float _time, const FString& _timerMsg)
{
}

void UJCInGameHUDWidget::BindCharacter(AJCCharacter* _bindCharacter)
{
}
