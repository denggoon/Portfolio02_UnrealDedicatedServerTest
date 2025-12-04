#include "HUD/JCHUD.h"

#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/NamedSlot.h"

#include "UserWidget/JCUserWidget.h"

#include "LevelSequencePlayer.h"
#include "UserWidget/HUD/JCInGameHUDWidget.h"

#include "PlayerController/JCPlayerController.h"
#include "PlayerState/JCPlayerState.h"
#include "Character/JCCharacter.h"
#include "JCLog.h"
//#include "Library/JCGASLibrary.h"

#include "Framework/Application/SlateApplication.h"
#include "Framework/Application/SlateUser.h"

#include "Item/InventorySystem/JCInventoryComponent.h"

#include "AbilitySystem/JCAttributeSetChangedEventHelper.h"
#include "AbilitySystem/AttributeSet/JCAttributeSetBase.h"

AJCHUD::AJCHUD()
{
}

void AJCHUD::BeginPlay()
{
	Super::BeginPlay();
}

void AJCHUD::ToggleUIMode(ESlateVisibility _flag)
{
	bool isVisible = _flag != ESlateVisibility::Collapsed && _flag != ESlateVisibility::Hidden;
	
	if(CurrentVisibleWidgetArr.Num() == 0)
	{
		GetOwningPlayerController()->SetShowMouseCursor(isVisible);
		SetPlayerInputMode(isVisible);

		if (!isVisible)
		{
			if (IsValid(CurrentLevelSequencePlayer))
			{
				if (!CurrentLevelSequencePlayer->OnFinished.IsBound())
				{
					CurrentLevelSequencePlayer->OnFinished.AddDynamic(this, &AJCHUD::OnCurrentWidgetClosed);
				}

				if (CurrentLevelSequencePlayer->IsPaused())
				{
					CurrentLevelSequencePlayer->Play();
				}
				else {
					CurrentLevelSequencePlayer->Stop();
				}
			}
		}
	}
	else
	{
		GetOwningPlayerController()->SetShowMouseCursor(true);
		SetPlayerInputMode(true);
	}	
}

void AJCHUD::ToggleWidgetVisibility(bool _flag, UUserWidget* _targetWidget)
{
	_targetWidget->SetVisibility(_flag ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void AJCHUD::OnToggleInteractText(bool _flag)
{
	if (!IsValid(InGameHUDWidget))
	{
		return;
	}

	if (_flag)
	{
		FString actionText = FString::Printf(TEXT("Press E to Interact"));

		InGameHUDWidget->ShowActionText(actionText);
	}
	else {

		InGameHUDWidget->ShowActionText("");
	}
}

void AJCHUD::PostWidgetCreationProcess(UJCUserWidget* _widgetCreated, FKey _toggleKeyAssigned, int32 _zOrder)
{
	_widgetCreated->AddToViewport(_zOrder);

	ChangeKeyAssignmentForWidget(_widgetCreated, _toggleKeyAssigned);
}

void AJCHUD::ChangeKeyAssignmentForWidget(UJCUserWidget* _widgetCreated, FKey _toggleKeyAssigned)
{
	_widgetCreated->OnNativeVisibilityChanged.Clear();

	_widgetCreated->OnNativeVisibilityChanged.AddLambda([=](ESlateVisibility _flag)
			{
				if (_flag == ESlateVisibility::Collapsed || _flag == ESlateVisibility::Hidden)
				{
					CurrentVisibleWidgetArr.Remove(_widgetCreated);
				}
				else {
					CurrentVisibleWidgetArr.Add(_widgetCreated);
				}

				ToggleUIMode(_flag);

				if (_toggleKeyAssigned.GetFName() == NAME_None)
				{
					OnToggleInteractText(_flag == ESlateVisibility::Collapsed || _flag == ESlateVisibility::Hidden);
				}
				else {

					if (_flag != ESlateVisibility::Collapsed && _flag != ESlateVisibility::Hidden)
					{
						_widgetCreated->SetIsFocusable(true);
						_widgetCreated->SetKeyboardFocus();
					}
				}
			}
	);
}

void AJCHUD::SetPlayerInputMode(bool _flag)
{
	APlayerController* pc = GetOwningPlayerController();

	if (!IsValid(pc))
	{
		return;
	}

	pc->ResetIgnoreLookInput();
	pc->SetIgnoreLookInput(_flag);
	pc->ResetIgnoreMoveInput();
	pc->SetIgnoreMoveInput(_flag);

	if (_flag)
	{
		pc->SetInputMode(FInputModeGameAndUI());
	}
	else {
		pc->SetInputMode(FInputModeGameOnly());
	}

	AJCPlayerController* JCPC = Cast<AJCPlayerController>(GetOwningPlayerController());

	if (IsValid(JCPC))
	{
		AJCCharacter* playerCharBase = JCPC->GetPossessedCharacter();

		if (IsValid(playerCharBase))
		{
			/*if (_flag)
			{
				playerCharBase->ServerRequestApplyAllBlockTags();
			}
			else {
				playerCharBase->ServerRequestRemoveAllBlockTags();
			}*/
		}
	}
	
}

void AJCHUD::OnCurrentWidgetClosed()
{
	OnCurrentWidgetClosedDel.Broadcast();
}

UJCUserWidget* AJCHUD::OnFlipFlopInventoryWidget(bool _isCalledFromModeSelect)
{
	FKey noKeyAssigned = FKey("None");

	return OnFlipFlopInventoryWidgetWithKeyAssigned(noKeyAssigned, _isCalledFromModeSelect);
}

UJCUserWidget* AJCHUD::OnFlipFlopInventoryWidgetWithKeyAssigned(FKey _toggleKeyAssigned, bool _isCalledFromModeSelect)
{
	if (!IsValid(InventoryWidget) || !InventoryWidget->IsVisible())
	{
		return OnToggleInventoryWidgetWithKeyAssigned(true, _toggleKeyAssigned, _isCalledFromModeSelect);
	}
	else {
		return OnToggleInventoryWidgetWithKeyAssigned(false, _toggleKeyAssigned, _isCalledFromModeSelect);
	}
}

UJCUserWidget* AJCHUD::OnToggleInventoryWidget(bool _flag, bool _isCalledFromModeSelect /*= false*/)
{
	FKey noKeyAssigned;

	return OnToggleInventoryWidgetWithKeyAssigned(_flag, noKeyAssigned, _isCalledFromModeSelect);
}

UJCUserWidget* AJCHUD::OnToggleInventoryWidgetWithKeyAssigned(bool _flag, FKey _toggleKeyAssigned, bool _isCalledFromModeSelect)
{
	if (!IsValid(InventoryWidgetSubClass))
	{
		return nullptr;
	}

	ULocalPlayer* localPlayer = nullptr;
	APlayerController* pc = nullptr;
	if (UWorld* const world = GetWorld())
	{
		pc = world->GetFirstPlayerController();
		if (IsValid(pc))
		{
			localPlayer = pc->GetLocalPlayer();
		}
		else {
			return nullptr;
		}
	}
	// Valid check the local player pointer
	if (!IsValid(localPlayer))
	{
		// If its not valid then exit the function
		return nullptr;
	}

	if (_flag)
	{
		UJCInventoryComponent* playerInvenComp = Cast<UJCInventoryComponent>(pc->GetComponentByClass(UJCInventoryComponent::StaticClass()));

		if (IsValid(playerInvenComp))
		{
			if (playerInvenComp->IsLootingInProgress || playerInvenComp->DetectItemCancelTickTimerHandle.IsValid())
			{
				return nullptr;
			}
		}
	}
	else {

		// Make sure Slate is initialized and working properly 
		if (FSlateApplication::IsInitialized())
		{
			// This function will return the Slate User that this local player is tied to
			TSharedPtr<FSlateUser> slateUser = FSlateApplication::Get().GetUser(localPlayer->GetControllerId());

			if (slateUser)
			{
				slateUser->CancelDragDrop();
			}
		}

	}

	if (OnToggleInventoryWidgetDel.IsBound())
	{
		OnToggleInventoryWidgetDel.Broadcast(_flag);
	}

	if (!IsValid(InventoryWidget) && _flag)
	{
		InventoryWidget = CreateWidget<UJCUserWidget>(GetOwningPlayerController(), InventoryWidgetSubClass);

		KeyAssignedForInventory = _toggleKeyAssigned;

		PostWidgetCreationProcess(InventoryWidget, _toggleKeyAssigned, 1);
	}

	if(IsValid(InventoryWidget))
	{
		IsInvenCalledFromModeSelect = _isCalledFromModeSelect;

		AJCPlayerController* playerController = Cast<AJCPlayerController>(GetOwningPlayerController());

		if (IsInvenCalledFromModeSelect)
		{
			if (IsValid(playerController))
			{
				//playerController->LoadStashInventoryComponent();
			}
		}

		if (_toggleKeyAssigned.GetFName() != NAME_None && _toggleKeyAssigned.GetFName() != KeyAssignedForInventory.GetFName())
		{
			KeyAssignedForInventory = _toggleKeyAssigned;
			ChangeKeyAssignmentForWidget(InventoryWidget, _toggleKeyAssigned);
		}

		if (IsValid(playerController))
		{
			playerController->Server_SetIsTargetInvenUIDraw(_flag);
		}

		ToggleWidgetVisibility(_flag, InventoryWidget);

		//인벤 토글 종료 시 TargetInventoryComponent Set nullptr
		if (!_flag)
		{
			if (IsValid(playerController))
			{
				playerController->SetTargetInventoryComponent(nullptr);
			}
		}
	}

	return InventoryWidget;
}

void AJCHUD::NotifyOnItemAdded(UJCItemData_Inventory* _itemDataInven, int32 _quantity)
{
	if (OnItemAddedDel.IsBound())
	{
		OnItemAddedDel.Broadcast(_itemDataInven, _quantity);
	}
}

void AJCHUD::NotifyOnInventoryInsufficientSpace()
{
	if (OnInventoryInsufficientSpaceDel.IsBound())
	{
		OnInventoryInsufficientSpaceDel.Broadcast();
	}
}

void AJCHUD::ShowItemConsumeDelayUI(UJCItemData_Inventory* _itemDataInven, int32 _quantity)
{
	if (OnItemWaitingForDelayBeforeUseDel.IsBound())
	{
		OnItemWaitingForDelayBeforeUseDel.Broadcast(_itemDataInven, _quantity);
	}
}


void AJCHUD::SetupAttributeChanged(AJCPlayerState* _playerState)
{
	if (_playerState == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("###AJCInGameHUD::SetupAttributeChanged - playerState이 nullptr입니다."));
		return;
	}

	ReplicatedPlayerState = _playerState;

	if (IsValid(InGameHUDWidget))
	{
		OnHUDWidgetReady();
	}
	else {

		OnHUDWidgetReadyDel.AddUniqueDynamic(this, &AJCHUD::OnHUDWidgetReady);
	}
}

void AJCHUD::OnHUDWidgetReady()
{
	if (!IsValid(ReplicatedPlayerState))
	{
		return;
	}

	UJCAttributeSetBase* playerAttributeSet = ReplicatedPlayerState->GetAttributeSet();

	UAbilitySystemComponent* abilitySystemComponent = ReplicatedPlayerState->GetAbilitySystemComponent();
	if (playerAttributeSet == nullptr || abilitySystemComponent == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("###AJCInGameHUD::SetupAttributeChanged - playerAttributeSet 또는 abilitySystemComponent 이 nullptr입니다."));
		return;
	}

	TArray<FGameplayAttribute> attributes;

	FGameplayAttribute healthAttribute = playerAttributeSet->GetHealthAttribute();
	FGameplayAttribute maxHealthAttribute = playerAttributeSet->GetMaxHealthAttribute();

	attributes.Add(healthAttribute);
	attributes.Add(maxHealthAttribute);

	AttributeSetChangedEventHelper = UJCAttributeSetChangedEventHelper::Register(abilitySystemComponent, attributes);
	AttributeSetChangedEventHelper->OnAttributeChanged.AddDynamic(this, &AJCHUD::OnAttributeChanged);


	OnAttributeChanged(healthAttribute, healthAttribute.GetNumericValue(playerAttributeSet), 0.f);
	OnAttributeChanged(maxHealthAttribute, maxHealthAttribute.GetNumericValue(playerAttributeSet), 0.f);
}

void AJCHUD::GetPawnAndInitDefaultAttributes()
{
	AJCCharacter* character = nullptr;

	if (IsValid(ReplicatedPlayerState))
	{
		character = Cast<AJCCharacter>(ReplicatedPlayerState->GetPawn());
	}

	AJCPlayerController* playerController = Cast<AJCPlayerController>(GetOwningPlayerController());

	if (IsValid(playerController) && !IsValid(character))
	{
		character = Cast<AJCCharacter>(playerController->GetPawn());
	}

	if (IsValid(character))
	{
		character->InitDefaultAttributes();
	}

}

void AJCHUD::ReportHUDWidgetReady()
{
	if (OnHUDWidgetReadyDel.IsBound())
	{
		OnHUDWidgetReadyDel.Broadcast();
	}
}

void AJCHUD::OnAttributeChanged(FGameplayAttribute _Attribute, float _NewValue, float _OldValue)
{
	if (!IsValid(InGameHUDWidget))
	{
		return;
	}

	if (_Attribute.AttributeName == TEXT("MaxHealth"))
	{
		InGameHUDWidget->SetMaxHealth(_NewValue);
	}

	if (_Attribute.AttributeName == TEXT("Health"))
	{
		InGameHUDWidget->SetHealth(_NewValue);
	}
}
