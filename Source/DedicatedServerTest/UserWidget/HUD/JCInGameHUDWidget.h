#pragma once

#include "CoreMinimal.h"
#include "../JCUserWidget.h"
#include "JCInGameHUDWidget.generated.h"

class UJCNoticeWidget;
class AJCCharacter;
class UJCItemData_Inventory;

class UTextBlock;

enum class EHUDPingType : uint8;

UCLASS()
class DEDICATEDSERVERTEST_API UJCInGameHUDWidget : public UJCUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

private:
	UPROPERTY(meta = (BindWidget))
	UJCNoticeWidget* NoticeWidget;

public:
	//HP, Stamina 관련

	UFUNCTION(BlueprintImplementableEvent)
	void SetHealth(float _health);

	UFUNCTION(BlueprintImplementableEvent)
	void SetMaxHealth(float _maxHealth);

	void SetKnockDownHealth(float _knockDownHealth);

	void SetKnockDownMaxHealth(float _knockDownMaxHealth);

	void SetStamina(float _stamina);

	void SetMaxStamina(float _maxStamina);

	void SetStaminaEnough(bool _isEnough);

public:
	//메시지 관련
	void SetCustomMessageDelayTime(float _multiDelayTime /*= -1.0f*/, float _singleDelayTime /*= -1.0f*/);

	void ShowNotiMessage(const FString& _text);
	void ShowActionText(const FString& _text);

public:
	UFUNCTION(BlueprintCallable)
	void StartTimer(float _time, const FString& _timerMsg);

public:
	void BindCharacter(AJCCharacter* _bindCharacter);
};