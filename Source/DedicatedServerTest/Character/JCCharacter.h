// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "JCCharacter.generated.h"

class UJCAbilitySystemComponent;
class UJCInventoryComponent;
class UEnhancedInputComponent;
class UJCAttributeSetBase;
class UGameplayEffect;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPossessedBy);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSetupPlayerInputComponent);

UCLASS(config = Game)
class AJCCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FollowCamera;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UPlayerMappableInputConfig* MappableInputConfig;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* LookAction;

public:
	AJCCharacter();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;


protected:

	/** Called for movement input */
	UFUNCTION(BlueprintCallable)
	void Move(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable)
	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	void Loot();


protected:
	// APawn interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// To add mapping context
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

public:

	virtual void PossessedBy(AController* NewController) override;

	UPROPERTY(BlueprintAssignable)
	FOnPossessedBy OnPossessedByDel;

	UFUNCTION()
	FOnPossessedBy& GetOnPossessedByDel() { return OnPossessedByDel; }

	UFUNCTION(Reliable, Client)
	void Client_NotifyPawnPossesion();

public:
	UPROPERTY()
	UEnhancedInputComponent* EnhancedInputComponent;

	UFUNCTION()
	UEnhancedInputComponent* GetEnhancedInputComponent() { return EnhancedInputComponent; }

	UPROPERTY(BlueprintAssignable)
	FOnSetupPlayerInputComponent OnSetupPlayerInputComponent;

	UFUNCTION()
	FOnSetupPlayerInputComponent& GetOnSetupPlayerInputComponent() { return OnSetupPlayerInputComponent; }

public:
	UPROPERTY()
	UJCAbilitySystemComponent* AbilitySystemComponent;

	UFUNCTION()
	UJCAbilitySystemComponent* GetAbilitySystemComponent() { return AbilitySystemComponent; }
	
	void InitAbilitySystem();

public:
	UPROPERTY()
	UJCAttributeSetBase* AttributeSet;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UGameplayEffect> DefaultAttributes;

	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<UGameplayEffect>> DefaultPassiveEffects; //플레이어가 기본적으로 가지고 있는 패시브 이펙트 목록

	UPROPERTY(EditAnywhere)
	TSubclassOf<UGameplayEffect> TagMaxHealthEffectSubclass;

	TSubclassOf<UGameplayEffect> GetTagMaxHealthEffectSubclass() const { return TagMaxHealthEffectSubclass; };

	void InitDefaultAttributes();

public:

	virtual void OnRep_PlayerState() override;
};

