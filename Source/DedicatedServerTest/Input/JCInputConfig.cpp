
#include "Input/JCInputConfig.h"

#include "JCLog.h"

//새로운 매크로 UE_INLINE_GENERATED_CPP_BY_NAME을 사용하여 생성된 cpp 파일을 모듈 cpp 파일에 인라인하기 위한 지원이 추가되었습니다. 이렇게 하면 헤더 구문 분석이 덜 필요하므로 컴파일 시간이 단축됩니다.
#include UE_INLINE_GENERATED_CPP_BY_NAME(JCInputConfig)

UJCInputConfig::UJCInputConfig(const FObjectInitializer& ObjectInitializer)
{
}

const UInputAction* UJCInputConfig::FindNativeInputActionForTag(const FGameplayTag& _inputTag, bool _isLogNotFound) const
{
	for (const FJCInputAction& action : NativeInputActions)
	{
		if (action.InputAction && (action.InputTag == _inputTag))
		{
			return action.InputAction;
		}
	}

	if (_isLogNotFound)
	{
		PRINT_ERROR("Can't find NativeInputAction for InputTag [%s] on InputConfig [%s].", * _inputTag.ToString(), * GetNameSafe(this));
	}

	return nullptr;
}

const UInputAction* UJCInputConfig::FindAbilityInputActionForTag(const FGameplayTag& _inputTag, bool _isLogNotFound) const
{
	for (const FJCInputAction& action : AbilityInputActions)
	{
		if (action.InputAction && (action.InputTag == _inputTag))
		{
			return action.InputAction;
		}
	}

	if (_isLogNotFound)
	{
		PRINT_ERROR("Can't find AbilityInputAction for InputTag [%s] on InputConfig [%s].", * _inputTag.ToString(), * GetNameSafe(this));
	}

	return nullptr;
}
