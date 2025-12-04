// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/FunctionComponent/JCItemComponent_PickUp.h"
#include "Item/JCGameItemBase.h"
#include "Item/Data/JCItemData_Inventory.h"
#include "Item/JCItemDefinitionBase.h"
#include "Item/InventorySystem/JCInvenItemInstance.h"
#include "Item/InventorySystem/JCInventoryComponent.h"

//#include "Character/Player/JCPlayerCharacterBase.h"
#include "Character/JCCharacter.h"
#include "Components/SphereComponent.h"
//#include "../../PlayerControllers/JCInGamePlayerController.h"
#include "Net/UnrealNetwork.h"

#include "Engine/ActorChannel.h"

#include "JCLog.h"


UJCItemComponent_PickUp::UJCItemComponent_PickUp()
{
	SetIsReplicatedByDefault(true);

	PickUpCollision = CreateDefaultSubobject<USphereComponent>(TEXT("PickUpCollision"));
	PickUpCollision->SetCollisionProfileName(TEXT("PickUp"));
	PickUpCollision->SetGenerateOverlapEvents(false);
	Quantity = 1;
}

void UJCItemComponent_PickUp::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UJCItemComponent_PickUp, InvenItemInstance);
	DOREPLIFETIME(UJCItemComponent_PickUp, Quantity);

}

bool UJCItemComponent_PickUp::ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags)
{
	bool isSomethingReplicated = Super::ReplicateSubobjects(Channel, Bunch, RepFlags);

	isSomethingReplicated |= Channel->ReplicateSubobject(InvenItemInstance, *Bunch, *RepFlags);

	return isSomethingReplicated;
}

void UJCItemComponent_PickUp::BeginPlay()
{
	Super::BeginPlay();

	if (GetNetMode() == NM_Client)
	{
		return;
	}

	PickUpCollision->OnComponentBeginOverlap.AddDynamic(this, &UJCItemComponent_PickUp::PickUpCollisionOnOverlapBegin);
	PickUpCollision->OnComponentEndOverlap.AddDynamic(this, &UJCItemComponent_PickUp::PickUpCollisionOnOverlapEnd);
}

void UJCItemComponent_PickUp::PickUpCollisionOnOverlapBegin(UPrimitiveComponent* _OverlappedComponent, AActor* _OtherActor, UPrimitiveComponent* _OtherComp, int32 _OtherBodyIndex, bool _bFromSweep, const FHitResult& _SweepResult)
{
	PRINT_WARNING("###UJCItemComponent_PickUp::PickUpCollisionOnOverlapBegin");

	//AJCCharacter* playerCharBase = Cast<AJCCharacter>(_OtherActor);
	AJCCharacter* playerCharBase = Cast<AJCCharacter>(_OtherActor);

	if (!IsValid(playerCharBase))
	{
		return;
	}

	AJCGameItemBase* itemBase = Cast<AJCGameItemBase>(GetOwner());

	if (!IsValid(itemBase))
	{
		return;
	}

	AController* pc = playerCharBase->GetController();

	if (IsValid(pc))
	{
		UJCInventoryComponent* invenComp = Cast<UJCInventoryComponent>(pc->GetComponentByClass(UJCInventoryComponent::StaticClass()));

		if (IsValid(invenComp))
		{
			//아직 픽업 컴포넌트에 인벤 아이템 인스턴스가 존재하지 않는경우, 1회에 한해 플레이어의 인벤컴포넌트의 힘을 빌려 인스턴스 생성
			//본래는 BeginPlay()에서 NewObject로 자체 생성했으나, Owner가 달라지는 문제가 있어 ItemInstance 생성주체를 일원화 함.
			if (!IsValid(InvenItemInstance))
			{
				SetPickupData(invenComp->CreateItemInstance(itemBase->GetItemDefinition()->GetItemDataArr()), Quantity);
			}

			invenComp->SetOverlappedCanInteractActor(itemBase, true);
		}
		else
		{
			PRINT_ERROR("###UJCItemComponent_PickUp::PickUpCollisionOnOverlapBegin - 플레이어 컨트롤러에 인벤토리 컴포넌트가 없음");
		}
	}
}

void UJCItemComponent_PickUp::PickUpCollisionOnOverlapEnd(UPrimitiveComponent* _OverlappedComponent, AActor* _OtherActor, UPrimitiveComponent* _OtherComp, int32 _OtherBodyIndex)
{
	PRINT_WARNING("###UJCItemComponent_PickUp::PickUpCollisionOnOverlapEnd");

	AJCCharacter* playerCharBase = Cast<AJCCharacter>(_OtherActor);

	if (!IsValid(playerCharBase))
	{
		return;
	}

	AJCGameItemBase* itemBase = Cast<AJCGameItemBase>(GetOwner());

	if (!IsValid(itemBase))
	{
		return;
	}

	AController* pc = playerCharBase->GetController();

	if (IsValid(pc))
	{
		UJCInventoryComponent* invenComp = Cast<UJCInventoryComponent>(pc->GetComponentByClass(UJCInventoryComponent::StaticClass()));

		if (IsValid(invenComp))
		{
			invenComp->SetOverlappedCanInteractActor(itemBase, false);
		}
	}
	else
	{
		PRINT_ERROR("###UJCItemComponent_PickUp::PickUpCollisionOnOverlapBegin - 플레이어 컨트롤러에 인벤토리 컴포넌트가 없음");
	}
}


void UJCItemComponent_PickUp::SetPickUpCollision(bool _bCollisionOn)
{
	if (_bCollisionOn)
	{
		PickUpCollision->SetCollisionProfileName(TEXT("PickUp"));
	}
	else
	{
		PickUpCollision->SetCollisionProfileName(TEXT("NoCollision"));
	}
}

void UJCItemComponent_PickUp::OnPickupDataReceived() const
{
	/*if (ItemInstance->InvenItemData->PickupStaticMesh) //ItemData에 저장한 메시값으로 바꿀지는 고민좀.
	{
		PickupMesh->SetStaticMesh(ItemInstance->InvenItemData->PickupStaticMesh);
	}*/
}

void UJCItemComponent_PickUp::SetPickupData(UJCInvenItemInstance* _invenItemInstance, const int32 _quantity)
{
	InvenItemInstance = _invenItemInstance;
	InvenItemInstance->Rename(nullptr, GetOwner()); //UJCInvenItemInstance의 Ownership을 필드상의 ItemComponentPickup으로 이관.
	InvenItemInstance->OwnerInventory = nullptr;

	Quantity = _quantity;

	OnPickupDataReceived();
	K2_OnPickupDataReceived();
}