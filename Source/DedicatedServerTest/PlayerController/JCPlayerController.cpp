// Fill out your copyright notice in the Description page of Project Settings.


#include "JCPlayerController.h"
#include "Character/JCCharacter.h"

#include "Item/InventorySystem/JCInventoryComponent.h"

AJCPlayerController::AJCPlayerController()
{
}

void AJCPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(AJCPlayerController, TargetInventoryComponent, COND_OwnerOnly);
	DOREPLIFETIME(AJCPlayerController, IsTargetInvenUIDraw);
}

void AJCPlayerController::OnPossess(APawn* NewPawn)
{
	Super::OnPossess(NewPawn);

	PossessedCharacter = Cast<AJCCharacter>(NewPawn);

	if (OnPossessDel.IsBound())
	{
		OnPossessDel.Broadcast();
	}
}

void AJCPlayerController::OnRep_Pawn()
{
	Super::OnRep_Pawn();

	PossessedCharacter = Cast<AJCCharacter>(GetPawn());

	if (OnPossessDel.IsBound())
	{
		OnPossessDel.Broadcast();
	}
}

void AJCPlayerController::SetTargetInventoryComponent(UJCInventoryComponent* _targetInventoryComponent)
{
	TargetInventoryComponent = _targetInventoryComponent;
}

void AJCPlayerController::Server_SetIsTargetInvenUIDraw_Implementation(bool _isTargetInvenUIDraw)
{
	IsTargetInvenUIDraw = _isTargetInvenUIDraw;
}