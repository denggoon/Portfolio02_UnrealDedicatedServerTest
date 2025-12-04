#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Library/JCEnumLibrary.h"
#include "Item/InventorySystem/JCInventoryStructLibrary.h"

#include "JCHUD.generated.h"

class UJCUserWidget;
class UCanvasPanel;

class ULevelSequencePlayer;
class UJCInGameHUDWidget;

class UJCItemData_Inventory;

class UJCAttributeSetChangedEventHelper;

class AJCPlayerState;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCurrentWidgetClose);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnToggleInventoryWidget, bool, _flag);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHUDWidgetReady);

UCLASS()
class DEDICATEDSERVERTEST_API AJCHUD : public AHUD
{
	GENERATED_BODY()

public:
	AJCHUD();

protected:
	const int32 Z_ORDER_DEFAULT_WIDGET = 1;
	const int32 Z_ORDER_WIDGET = 2;
	const int32 Z_ORDER_WINDOW = 3;
	const int32 Z_ORDER_POPUP = 4;
	const int32 Z_ORDER_MESSAGE = 5;
	const int32 Z_ORDER_DIRECT_MESSAGE = 6;

protected:
	virtual void BeginPlay() override;

public:

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void CloseWidgetsAddedToViewport();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void CloseWindowsAddedToViewport();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void ClosePopupsAddedToViewport();

#pragma region M2

public:

	UPROPERTY(BlueprintReadWrite)
	ULevelSequencePlayer* CurrentLevelSequencePlayer;
		
	UPROPERTY(BlueprintReadWrite)
	UJCInGameHUDWidget* InGameHUDWidget;

	UPROPERTY(BlueprintAssignable)
	FOnHUDWidgetReady OnHUDWidgetReadyDel;

	UPROPERTY(BlueprintAssignable)
	FOnCurrentWidgetClose OnCurrentWidgetClosedDel;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UJCUserWidget> InventoryWidgetSubClass;
	
	UPROPERTY(BlueprintReadOnly)
	TArray<UUserWidget*> CurrentVisibleWidgetArr;

	UPROPERTY(BlueprintReadOnly)
	UJCUserWidget* InventoryWidget;

	UPROPERTY(BlueprintReadOnly)
	bool IsInvenCalledFromModeSelect =  false;

	UPROPERTY(BlueprintReadWrite)
	FKey KeyAssignedForInventory;

public:

	UFUNCTION(BlueprintCallable)
	void ToggleUIMode(ESlateVisibility _flag);

	UFUNCTION(BlueprintCallable)
	void ToggleWidgetVisibility(bool _flag, UUserWidget* _targetWidget);

	UFUNCTION(BlueprintCallable)
	void OnToggleInteractText(bool _flag);

	UFUNCTION(BlueprintCallable)
	void PostWidgetCreationProcess(UJCUserWidget* _widgetCreated, FKey _toggleKeyAssigned, int32 _zOrder = 0);

	void ChangeKeyAssignmentForWidget(UJCUserWidget* _widgetCreated, FKey _toggleKeyAssigned);

	UFUNCTION(BlueprintCallable)
	void SetPlayerInputMode(bool _flag);

	UFUNCTION(BlueprintCallable)
	void OnCurrentWidgetClosed();

	UFUNCTION(BlueprintCallable)
	UJCUserWidget* OnFlipFlopInventoryWidget(bool _isCalledFromModeSelect = false);

	UFUNCTION(BlueprintCallable)
	UJCUserWidget* OnFlipFlopInventoryWidgetWithKeyAssigned(FKey _toggleKeyAssigned, bool _isCalledFromModeSelect = false);

	UFUNCTION(BlueprintCallable)
	UJCUserWidget* OnToggleInventoryWidget(bool _flag, bool _isCalledFromModeSelect = false);

	UFUNCTION(BlueprintCallable)
	UJCUserWidget* OnToggleInventoryWidgetWithKeyAssigned(bool _flag, FKey _toggleKeyAssigned = FKey(), bool _isCalledFromModeSelect = false);

public:

	UPROPERTY(BlueprintAssignable)
	FOnToggleInventoryWidget OnToggleInventoryWidgetDel;

	UPROPERTY(BlueprintAssignable)
	FInventoryItemEvent OnItemAddedDel;
	
	UPROPERTY(BlueprintAssignable)
	FInventoryEvent OnInventoryInsufficientSpaceDel;

	UPROPERTY(BlueprintAssignable)
	FInventoryItemEvent OnItemWaitingForDelayBeforeUseDel;

public:

	FInventoryItemEvent& GetOnItemAddedDel() { return OnItemAddedDel; }

	FInventoryEvent& GetOnInventoryInsufficientSpaceDel() { return OnInventoryInsufficientSpaceDel; }

	UFUNCTION()
	void NotifyOnItemAdded(UJCItemData_Inventory* _itemDataInven, int32 _quantity);

	UFUNCTION()
	void NotifyOnInventoryInsufficientSpace();

	UFUNCTION()
	void ShowItemConsumeDelayUI(UJCItemData_Inventory* _itemDataInven, int32 _quantity);

public:

	UPROPERTY()
	UJCAttributeSetChangedEventHelper* AttributeSetChangedEventHelper;

	UPROPERTY()
	AJCPlayerState* ReplicatedPlayerState;

	void SetupAttributeChanged(AJCPlayerState* _playerState);

	UFUNCTION()
	void OnAttributeChanged(FGameplayAttribute _Attribute, float _NewValue, float _OldValue);

	UFUNCTION()
	void OnHUDWidgetReady();

	UFUNCTION()
	void GetPawnAndInitDefaultAttributes();

	UFUNCTION(BlueprintCallable)
	void ReportHUDWidgetReady();

#pragma endregion
};


