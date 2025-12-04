#pragma once

#include "AttributeSet.h"
#include "GameplayEffectTypes.h"

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "JCAttributeSetChangedEventHelper.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChanged, FGameplayAttribute, Attribute, float, NewValue, float, OldValue);

class UAbilitySystemComponent;

UCLASS()
class DEDICATEDSERVERTEST_API UJCAttributeSetChangedEventHelper : public UObject
{
	GENERATED_BODY()
	
public:
	FOnAttributeChanged OnAttributeChanged;

	static UJCAttributeSetChangedEventHelper* Register(UAbilitySystemComponent* _AbilitySystemComponent, TArray<FGameplayAttribute> _Attributes);

	virtual void BeginDestroy();

private:
	UPROPERTY()
	UAbilitySystemComponent* AbilitySystemComponent;

private:
	void AttributeChanged(const FOnAttributeChangeData& _Data);
};
