#include "JCAttributeSetChangedEventHelper.h"

#include "AbilitySystemComponent.h"

UJCAttributeSetChangedEventHelper* UJCAttributeSetChangedEventHelper::Register(UAbilitySystemComponent* _AbilitySystemComponent, TArray<FGameplayAttribute> _Attributes)
{
	UJCAttributeSetChangedEventHelper* obj = NewObject<UJCAttributeSetChangedEventHelper>();
	obj->AbilitySystemComponent = _AbilitySystemComponent;

	if (_AbilitySystemComponent == nullptr || _Attributes.Num() < 1)
	{
		obj->RemoveFromRoot();
		return nullptr;
	}

	for (FGameplayAttribute& Attribute : _Attributes)
	{
		obj->AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(obj, &UJCAttributeSetChangedEventHelper::AttributeChanged);
	}

	return obj;
}

void UJCAttributeSetChangedEventHelper::BeginDestroy()
{
	Super::BeginDestroy();
}

void UJCAttributeSetChangedEventHelper::AttributeChanged(const FOnAttributeChangeData& _Data)
{
	OnAttributeChanged.Broadcast(_Data.Attribute, _Data.NewValue, _Data.OldValue);
}