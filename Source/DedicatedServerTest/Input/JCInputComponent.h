#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "JCInputConfig.h"
#include "JCInputComponent.generated.h"

class UEnhancedInputLocalPlayerSubsystem;
class UInputAction;
class UObject;


UCLASS()
class DEDICATEDSERVERTEST_API UJCInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
	
private:
	TArray<UJCInputConfig*> BindedInputConfigs; //AddInputMappings으로 추가 될 떄 중복체크해서 InputConfig 추가한다

public:
	UJCInputComponent(const FObjectInitializer& ObjectInitializer);

	void AddInputMappings(UJCInputConfig* _inputConfig, UEnhancedInputLocalPlayerSubsystem* _inputSubsystem);
	void RemoveInputMappings(UJCInputConfig* _inputConfig, UEnhancedInputLocalPlayerSubsystem* _inputSubsystem);

	template<class UserClass, typename FuncType>
	void BindNativeAction(const UJCInputConfig* _inputConfig, const FGameplayTag& _inputTag, ETriggerEvent _triggerEvent, UserClass* _object, FuncType _func, bool _isLogIfNotFound);

	template<class UserClass, typename PressedFuncType, typename ReleasedFuncType>
	void BindAbilityActions(const UJCInputConfig* _inputConfig, UserClass* _object, PressedFuncType _pressedFunc, ReleasedFuncType _releasedFunc, TArray<uint32>& _bindHandles);

	void RemoveBinds(TArray<uint32>& _bindHandles);

public:
	const UInputAction* GetInputActionFromInputTag(const FGameplayTag& _inputTag); // InputTag 값으로 현재 등록되어 있는 Config에서 태그 일치하는 IA_Action 얻어온다

};

template<class UserClass, typename FuncType>
void UJCInputComponent::BindNativeAction(const UJCInputConfig* _inputConfig, const FGameplayTag& _inputTag, ETriggerEvent _triggerEvent, UserClass* _object, FuncType _func, bool _isLogIfNotFound)
{
	if (_inputConfig == nullptr)
	{
		return;
	}

	if (const UInputAction* iA = _inputConfig->FindNativeInputActionForTag(_inputTag, _isLogIfNotFound))
	{
		BindAction(iA, _triggerEvent, _object, _func);
	}
}

template<class UserClass, typename PressedFuncType, typename ReleasedFuncType>
void UJCInputComponent::BindAbilityActions(const UJCInputConfig* _inputConfig, UserClass* _object, PressedFuncType _pressedFunc, ReleasedFuncType _releasedFunc, TArray<uint32>& _bindHandles)
{
	if (_inputConfig == nullptr)
	{
		return;
	}

	for (const FJCInputAction& action : _inputConfig->AbilityInputActions)
	{
		if (action.InputAction && action.InputTag.IsValid())
		{
			if (_pressedFunc)
			{
				_bindHandles.Add(BindAction(action.InputAction, ETriggerEvent::Triggered, _object, _pressedFunc, action.InputTag).GetHandle());
			}

			if (_releasedFunc)
			{
				_bindHandles.Add(BindAction(action.InputAction, ETriggerEvent::Completed, _object, _releasedFunc, action.InputTag).GetHandle());
			}
		}
	}
}
