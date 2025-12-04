// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item/JCCanInteractActor.h"
#include "JCGameItemBase.generated.h"

class UJCItemComponent_PickUp;
class UJCItemDefinitionBase;
class AJCCharacterBase;
class UMaterialInterface;

UCLASS()
class DEDICATEDSERVERTEST_API AJCGameItemBase : public AActor, public IJCCanInteractActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AJCGameItemBase();

protected:
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	//임시적인 PickUp컴포넌트 이후 기능 수정의 여지 있음
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ItemComponent_PickUp", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UJCItemComponent_PickUp> ItemComponent_PickUp;

	//아이템이 스포터에서 스폰 되지 않고 에디터 상에 바로 스폰될 경우 True
	UPROPERTY()
	bool IsItemSpawnFromSpawner;

	UPROPERTY(EditAnywhere, Category = "JC|CanInteractActorSetting")
	FCanInteractActorSetting CanInteractActorSetting;

private:
	//아이템 데이터 및 기능 컴포넌트가 포함된 아이템 정의
	UPROPERTY(EditDefaultsOnly, Category = "StartSetting", instanced, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UJCItemDefinitionBase> ItemDefinition;

	//추후 데이터로 이동
	UPROPERTY(EditDefaultsOnly, Category = "StartSetting", meta = (AllowPrivateAccess = "true"))
	float DropItemForce;
public:
	FORCEINLINE TObjectPtr<UJCItemDefinitionBase> GetItemDefinition()const { return ItemDefinition; }

	FORCEINLINE TObjectPtr<UJCItemComponent_PickUp> GetPickupComponent()const { return ItemComponent_PickUp; }

	virtual	FORCEINLINE FCanInteractActorSetting GetCanInteractActorSetting() const override { return CanInteractActorSetting; }

	UFUNCTION(BlueprintCallable)
	void InitItemMesh();

	UFUNCTION(BlueprintCallable)
	virtual void SetItemPhysics(bool _IsPhysicsOn){}

	virtual FORCEINLINE TObjectPtr<USkeletalMeshComponent> GetSkelMesh() const { return nullptr; }
	virtual FORCEINLINE TObjectPtr<UStaticMeshComponent> GetStaticMesh() const { return nullptr; }

	void SetItemSpawnFromSpawner();

	void ItemDropForce();

	//아이템 스폰 시 피직스를 언제 끌지 체크하는 기능
	//BP에서 구현
	UFUNCTION(BlueprintImplementableEvent)
	void CheckPhysicsEnd();

	//외곽선 관련 코드 (이후 외각선 표시하는 오브젝트들이 명확히 정해지면 묶어서 따로 빼는걸 권장)
protected:
	//Trace On시 변경될 OverlayMaterial
	UPROPERTY(EditAnywhere, Category = "JC|OverlayMaterial", meta = (AllowPrivateAccess = true))
	TObjectPtr<UMaterialInterface> OverlayMaterial_TraceOn;

	//OverlayMaterial 디폴트형(기본값)
	UPROPERTY(EditAnywhere, Category = "JC|OverlayMaterial", meta = (AllowPrivateAccess = true))
	TObjectPtr<UMaterialInterface> OverlayMaterial_TraceOff;

};


