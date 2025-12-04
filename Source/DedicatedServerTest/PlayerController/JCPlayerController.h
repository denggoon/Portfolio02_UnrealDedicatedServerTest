// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"
#include "JCPlayerController.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPossess);

class AJCCharacter;

UCLASS()
class DEDICATEDSERVERTEST_API AJCPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AJCPlayerController();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UPROPERTY(BlueprintAssignable)
	FOnPossess OnPossessDel;
	
	virtual void OnPossess(APawn* NewPawn) override;

	virtual void OnRep_Pawn() override;

	UPROPERTY()
	AJCCharacter* PossessedCharacter;
public:

	UFUNCTION()
	AJCCharacter* GetPossessedCharacter() { return PossessedCharacter;  }

	FOnPossess& GetOnPossessDel() { return OnPossessDel; }

public:

	UPROPERTY(Replicated)
	UJCInventoryComponent* TargetInventoryComponent;

	UFUNCTION(BlueprintCallable)
	void SetTargetInventoryComponent(UJCInventoryComponent* _targetInventoryComponent);

	UFUNCTION(BlueprintCallable)
	FORCEINLINE UJCInventoryComponent* GetTargetInventoryComponent() const { return TargetInventoryComponent; }

	UPROPERTY(Replicated)
	UJCInventoryComponent* ShopInventoryComponent;

	UFUNCTION(BlueprintCallable)
	void SetShopInventoryComponent(UJCInventoryComponent* _shopInventoryComponent) { ShopInventoryComponent = _shopInventoryComponent; }

	UFUNCTION(BlueprintCallable)
	UJCInventoryComponent* GetShopInventoryComponent() { return ShopInventoryComponent; }

	UPROPERTY(Replicated)
	bool IsTargetInvenUIDraw;

	UFUNCTION(Reliable, Server)
	void Server_SetIsTargetInvenUIDraw(bool _isTargetInvenUIDraw);
	
};
