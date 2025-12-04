// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item/FunctionComponent/JCItemFunctionComponentBase.h"
#include "JCItemComponent_PickUp.generated.h"

class USphereComponent;
class UJCInvenItemInstance;
class AJCCharacter;
class AJCGameItemBase;

UCLASS()
class DEDICATEDSERVERTEST_API UJCItemComponent_PickUp : public UJCItemFunctionComponentBase
{
	GENERATED_BODY()

public:
	UJCItemComponent_PickUp();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual bool ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USphereComponent* PickUpCollision;

	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Pickup")
	UJCInvenItemInstance* InvenItemInstance;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	int32 Quantity;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Meta = (AllowPrivateAccess = true), Category = "Pickup")
	UStaticMeshComponent* PickupMesh;

public:
	//플레이어쪽 픽업관련 코드 추가 필요
	UFUNCTION()
	virtual void PickUpCollisionOnOverlapBegin(
							UPrimitiveComponent* _OverlappedComponent,
							AActor* _OtherActor, UPrimitiveComponent* _OtherComp, int32 _OtherBodyIndex,
							bool _bFromSweep, const FHitResult& _SweepResult);

	UFUNCTION()
	virtual void PickUpCollisionOnOverlapEnd(UPrimitiveComponent* _OverlappedComponent,
						AActor* _OtherActor, UPrimitiveComponent* _OtherComp, int32 _OtherBodyIndex);

	FORCEINLINE USphereComponent* GetPickUpCollision()const { return PickUpCollision; }

	void SetPickUpCollision(bool _bCollisionOn);

	void OnPickupDataReceived() const;

	UFUNCTION(BlueprintCallable, Category = "Pickup")
	void SetPickupData(UJCInvenItemInstance* _invenItemInstance, int32 _quantity);

	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "OnPickupDataReceived"), Category = "Pickup")
	void K2_OnPickupDataReceived();

};
