
#include "Input/JCInputComponent.h"

#include "EnhancedInputSubsystems.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(JCInputComponent)

UJCInputComponent::UJCInputComponent(const FObjectInitializer& ObjectInitializer)
{
}

void UJCInputComponent::AddInputMappings(UJCInputConfig* _inputConfig, UEnhancedInputLocalPlayerSubsystem* _inputSubsystem)
{
	if (BindedInputConfigs.Contains(_inputConfig) == false)
	{
		BindedInputConfigs.Add(_inputConfig);
	}
}

void UJCInputComponent::RemoveInputMappings(UJCInputConfig* _inputConfig, UEnhancedInputLocalPlayerSubsystem* _inputSubsystem)
{
	if (BindedInputConfigs.Contains(_inputConfig) == true)
	{
		BindedInputConfigs.Remove(_inputConfig);
	}
}

void UJCInputComponent::RemoveBinds(TArray<uint32>& _bindHandles)
{
	for (uint32 handle : _bindHandles)
	{
		RemoveBindingByHandle(handle);
	}
	_bindHandles.Reset();
}

const UInputAction* UJCInputComponent::GetInputActionFromInputTag(const FGameplayTag& _inputTag)
{
	for (UJCInputConfig* config : BindedInputConfigs)
	{
		if(config !=nullptr)
		{
			 const UInputAction* inputAction = config->FindNativeInputActionForTag(_inputTag, false);
			 if (inputAction != nullptr)
			 {
				 return inputAction;
			 }
		}
	}

	return nullptr;
}
