// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item/JCGameItemBase.h"
#include "JCGameItem_Skeletal.generated.h"

class USkeletalMeshComponent;

UCLASS()
class DEDICATEDSERVERTEST_API AJCGameItem_Skeletal : public AJCGameItemBase
{
	GENERATED_BODY()
	
public:
	// Sets default values for this actor's properties
	AJCGameItem_Skeletal();

protected:
	virtual void BeginPlay() override;


private:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ItemMesh", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USkeletalMeshComponent> ItemMesh_Skeletal;

public:
	virtual void SetItemPhysics(bool _IsPhysicsOn)override;

	virtual FORCEINLINE TObjectPtr<USkeletalMeshComponent> GetSkelMesh() const override { return ItemMesh_Skeletal; }

	//외곽선 관련 코드 (이후 외각선 표시하는 오브젝트들이 명확히 정해지면 묶어서 따로 빼는걸 권장)
	virtual void SetTraceOverlayMaterial(bool _bFlag)override;
};
