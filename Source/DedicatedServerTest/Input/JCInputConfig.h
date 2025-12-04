#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"

#include "JCInputConfig.generated.h"

class UInputAction;
class UObject;
struct FFrame;

/**
 * FJCInputAction
 *
 *	Struct used to map a input action to a gameplay input tag.
 */
USTRUCT(BlueprintType)
struct FJCInputAction
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta = (Categories = "JC|Input"))
	TObjectPtr<const UInputAction> InputAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta = (Categories = "JC|Input"))
	FGameplayTag InputTag;
};

/**
 * UJCInputConfig
 *
 *	Non-mutable data asset that contains input configuration properties.
 */
UCLASS()
class DEDICATEDSERVERTEST_API UJCInputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	// List of input actions used by the owner.  These input actions are mapped to a gameplay tag and must be manually bound.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta = (TitleProperty = "JC|InputAction"))
	TArray<FJCInputAction> NativeInputActions;

	// List of input actions used by the owner.  These input actions are mapped to a gameplay tag and are automatically bound to abilities with matching input tags.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Meta = (TitleProperty = "JC|InputAction"))
	TArray<FJCInputAction> AbilityInputActions;
	
public:
	UJCInputConfig(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, Category = "JC|Pawn")
	const UInputAction* FindNativeInputActionForTag(const FGameplayTag& _inputTag, bool _isLogNotFound = true) const;

	UFUNCTION(BlueprintCallable, Category = "JC|Pawn")
	const UInputAction* FindAbilityInputActionForTag(const FGameplayTag& _inputTag, bool _isLogNotFound = true) const;
};
