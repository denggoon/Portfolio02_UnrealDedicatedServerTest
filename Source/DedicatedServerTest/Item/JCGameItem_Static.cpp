// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/JCGameItem_Static.h"
#include "Item/FunctionComponent/JCItemComponent_PickUp.h"
#include "Components/SphereComponent.h"
#include "Components/MeshComponent.h"

AJCGameItem_Static::AJCGameItem_Static()
{
	ItemMesh_Static = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMesh_Static"));
	check(ItemMesh_Static);

	ItemMesh_Static->SetSimulatePhysics(false);
	ItemMesh_Static->SetCollisionProfileName(TEXT("IgnoreOnlyPawn"));
	ItemMesh_Static->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SetRootComponent(ItemMesh_Static);

	ItemComponent_PickUp = CreateDefaultSubobject<UJCItemComponent_PickUp>(TEXT("ItemComponent_PickUp"));
	check(ItemComponent_PickUp != nullptr);

	ItemComponent_PickUp->GetPickUpCollision()->SetupAttachment(ItemMesh_Static);
}

void AJCGameItem_Static::BeginPlay()
{
	Super::BeginPlay();
}

void AJCGameItem_Static::SetItemPhysics(bool _IsPhysicsOn)
{
	Super::SetItemPhysics(_IsPhysicsOn);

	if (_IsPhysicsOn)
	{
		ItemMesh_Static->SetSimulatePhysics(true);
	}
	else
	{
		ItemMesh_Static->SetSimulatePhysics(false);
		ItemMesh_Static->SetCollisionProfileName(TEXT("NoCollision"));
	}
}

void AJCGameItem_Static::SetTraceOverlayMaterial(bool _bFlag)
{
	Super::SetTraceOverlayMaterial(_bFlag);

		if (OverlayMaterial_TraceOff != nullptr && OverlayMaterial_TraceOn != nullptr)
	{
		//Trace On Off상태에 따라 overlayMaterialParameter세팅
		UMaterialInterface* meshInterface = _bFlag ? OverlayMaterial_TraceOn : OverlayMaterial_TraceOff;

		if (meshInterface)
		{
			UMaterialInstanceDynamic* matInstDynamic = UMaterialInstanceDynamic::Create(meshInterface, this);

			if (matInstDynamic)
			{
				ItemMesh_Static->SetOverlayMaterial(meshInterface);
			}
		}
	}
}