// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/JCGameItem_Skeletal.h"
#include "Item/FunctionComponent/JCItemComponent_PickUp.h"
#include "Components/SphereComponent.h"

AJCGameItem_Skeletal::AJCGameItem_Skeletal()
{
	ItemMesh_Skeletal = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("ItemMesh_Skeletal"));
	check(ItemMesh_Skeletal);

	ItemMesh_Skeletal->SetSimulatePhysics(false);
	ItemMesh_Skeletal->SetCollisionProfileName(TEXT("IgnoreOnlyPawn"));
	ItemMesh_Skeletal->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SetRootComponent(ItemMesh_Skeletal);

	ItemComponent_PickUp = CreateDefaultSubobject<UJCItemComponent_PickUp>(TEXT("ItemComponent_PickUp"));
	check(ItemComponent_PickUp != nullptr);

	ItemComponent_PickUp->GetPickUpCollision()->SetupAttachment(ItemMesh_Skeletal);
}

void AJCGameItem_Skeletal::BeginPlay()
{
	Super::BeginPlay();

	//if (!IsItemSpawnFromSpawner)
	//{
	//	if (GetNetMode() == NM_DedicatedServer || GetNetMode() == NM_Standalone)
	//	{
	//		ItemMesh_Skeletal->SetSimulatePhysics(true);
	//		CheckPhysicsEnd();
	//	}
	//}
}

void AJCGameItem_Skeletal::SetItemPhysics(bool _IsPhysicsOn)
{
	Super::SetItemPhysics(_IsPhysicsOn);

	if (_IsPhysicsOn)
	{
		//ItemComponent_PickUp->GetPickUpCollision()->SetGenerateOverlapEvents(false);
		//ItemMesh->SetCollisionProfileName(TEXT("IgnoreOnlyPawn"));
		////ItemMesh->SetCollisionProfileName(TEXT("BlockAll"));
		//ItemMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		//ItemMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);
		ItemMesh_Skeletal->SetSimulatePhysics(true);
	}
	else
	{
		//ItemComponent_PickUp->GetPickUpCollision()->SetGenerateOverlapEvents(true);
		//ItemComponent_PickUp->GetPickUpCollision()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);
		ItemMesh_Skeletal->SetSimulatePhysics(false);
		ItemMesh_Skeletal->SetCollisionProfileName(TEXT("NoCollision"));
		//ItemMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AJCGameItem_Skeletal::SetTraceOverlayMaterial(bool _bFlag)
{
	Super::SetTraceOverlayMaterial(_bFlag);
	
	if (OverlayMaterial_TraceOff != nullptr && OverlayMaterial_TraceOn != nullptr)
	{
		//ItemMesh_Skeletal->SetOverlayMaterialMaxDrawDistance(0.0f);
		//Trace On Off상태에 따라 overlayMaterialParameter세팅
		UMaterialInterface* meshInterface = _bFlag ? OverlayMaterial_TraceOn : OverlayMaterial_TraceOff;

		if (meshInterface)
		{
			UMaterialInstanceDynamic* matInstDynamic = UMaterialInstanceDynamic::Create(meshInterface, this);

			if (matInstDynamic)
			{
				ItemMesh_Skeletal->SetOverlayMaterial(meshInterface);
			}
		}
	}
}

//void AJCGameItem_Skeletal::Client_ChangeOverlayMaterialParameterValue1_Implementation(bool _bOn)
//{
//	Super::Client_ChangeOverlayMaterialParameterValue1(_bOn);
//
//	if (OverlayMaterial_TraceOff != nullptr && OverlayMaterial_TraceOn != nullptr)
//	{
//		//ItemMesh_Skeletal->SetOverlayMaterialMaxDrawDistance(0.0f);
//		//Trace On Off상태에 따라 overlayMaterialParameter세팅
//		UMaterialInterface* meshInterface = _bOn ? OverlayMaterial_TraceOn : OverlayMaterial_TraceOff;
//
//		if (meshInterface)
//		{
//			UMaterialInstanceDynamic* matInstDynamic = UMaterialInstanceDynamic::Create(meshInterface, this);
//
//			if (matInstDynamic)
//			{
//				ItemMesh_Skeletal->SetOverlayMaterial(meshInterface);
//			}
//		}
//	}
//}
