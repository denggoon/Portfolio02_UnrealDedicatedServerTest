// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UserWidget/JCUserWidget.h"
#include "JCNoticeWidget.generated.h"

/**
 * 
 */

 class URichTextBlock;
 class UTextBlock;
 class UVerticalBox;

UCLASS()
class DEDICATEDSERVERTEST_API UJCNoticeWidget : public UJCUserWidget
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> SystemMessageTextBlock;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<URichTextBlock> ActionRichTextBlock;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UVerticalBox> TestVerticalBox;

public:
	
	UFUNCTION(BlueprintNativeEvent)
	void SetMessageDelayTime_Client(float _multiDelayTime /*= -1.0f*/, float _singleDelayTime /*= -1.0f*/);

	UFUNCTION(BlueprintNativeEvent)
	void ShowNotiMessage_Client(const FString& _text);

	UFUNCTION(BlueprintNativeEvent)
	void HideSystemMessage_Client();

	UFUNCTION(BlueprintNativeEvent)
	void ShowActionText_Client(const FString& _text);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ShowEscapeRemainTimeText_Client(bool Visible, const FString& _text);

	UFUNCTION(BlueprintNativeEvent)
	void ShowAlarm_Client(EGameAlarmType AlarmType, float DurationTime);

	UFUNCTION(BlueprintNativeEvent)
	void ShowEscapeOutUI_Client();
};
