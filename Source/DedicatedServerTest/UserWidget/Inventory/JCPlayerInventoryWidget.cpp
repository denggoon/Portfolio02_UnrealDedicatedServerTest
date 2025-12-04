// Fill out your copyright notice in the Description page of Project Settings.


#include "UserWidget/Inventory/JCPlayerInventoryWidget.h"
#include "PlayerState/JCPlayerState.h"
//#include "PlayerController/JCCampPlayerController.h"

void UJCPlayerInventoryWidget::SetSelectedTeamIndex(uint8 _index)
{
	UWorld* uWorld = GetWorld();

	if (!IsValid(uWorld))
	{
		return;
	}

	/*AJCCampPlayerController* CampPlayerController = Cast<AJCCampPlayerController>(uWorld->GetFirstPlayerController());

	if (!IsValid(CampPlayerController))
	{
		return;
	}

	AJCPlayerState* PlayerState = Cast<AJCPlayerState>(CampPlayerController->GetMyPlayerState());

	if (!IsValid(PlayerState))
	{
		return;
	}

	PlayerState->SetSpawnPointIndex(_index);*/

	UE_LOG(LogTemp, Warning, TEXT("###UJCInventoryWidget::SetSelectedTeamIndex - index %d"), _index);
}

void UJCPlayerInventoryWidget::SetSelectedSkinIndex(int _index)
{
	UWorld* uWorld = GetWorld();

	if (!IsValid(uWorld))
	{
		return;
	}

	/*AJCCampPlayerController* CampPlayerController = Cast<AJCCampPlayerController>(uWorld->GetFirstPlayerController());

	if (!IsValid(CampPlayerController))
	{
		return;
	}

	AJCPlayerState* PlayerState = Cast<AJCPlayerState>(CampPlayerController->GetMyPlayerState());

	if (!IsValid(PlayerState))
	{
		return;
	}

	PlayerState->SetDefaultSkelMeshIndex(_index);*/

	UE_LOG(LogTemp, Warning, TEXT("###UJCInventoryWidget::SetSelectedSkinIndex - index %d"), _index);
}

void UJCPlayerInventoryWidget::SetPlayerNickName(FString NickName)
{
	UWorld* uWorld = GetWorld();

	if (!IsValid(uWorld))
	{
		return;
	}

	/*AJCCampPlayerController* CampPlayerController = Cast<AJCCampPlayerController>(uWorld->GetFirstPlayerController());

	if (!IsValid(CampPlayerController))
	{
		return;
	}

	AJCPlayerState* PlayerState = Cast<AJCPlayerState>(CampPlayerController->GetMyPlayerState());

	if (!IsValid(PlayerState))
	{
		return;
	}

	PlayerState->SetDisplayUserName(NickName);*/

	UE_LOG(LogTemp, Warning, TEXT("###UJCInventoryWidget::SetPlayerNickName - NickName [%s]"), *NickName);
}

//void UJCPlayerInventoryWidget::ShowItemInfo_Implementation(bool Visible, const FText& ItemName, const FText& ItemDescription, const FText& ItemType, UTexture2D* IconTexture, EItemGrade ItemGrade)
//{
//
//}