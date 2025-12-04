// Copyright Epic Games, Inc. All Rights Reserved.

#include "JCCharacter.h"
#include "Net/UnrealNetwork.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

#include "PlayerState/JCPlayerState.h"
#include "AbilitySystem/JCAbilitySystemComponent.h"

#include "Item/JCGameItemBase.h"
#include "Item/FunctionComponent/JCItemComponent_PickUp.h"
#include "Item/InventorySystem/JCInventoryComponent.h"
#include "Item/InventorySystem/JCInvenItemInstance.h"

#include "Camera/PlayerCameraManager.h"
#include "PlayerController/JCPlayerController.h"

#include "Input/JCInputConfig.h"
#include "Input/JCInputComponent.h"
#include "PlayerMappableInputConfig.h"

#include "HUD/JCHUD.h"

#include "JCLog.h"



//////////////////////////////////////////////////////////////////////////
// AJCCharacter

AJCCharacter::AJCCharacter()
{
	//PrimaryActorTick.bCanEverTick = true;
	SetReplicates(true);
	SetReplicateMovement(true);

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AJCCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

void AJCCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	//Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AJCCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

//////////////////////////////////////////////////////////////////////////
// Input

void AJCCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	// Set up action bindings

	if (IsValid(EnhancedInputComponent)) 
	{
		//Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		//Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AJCCharacter::Move);

		//Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AJCCharacter::Look);

		if (OnSetupPlayerInputComponent.IsBound())
		{
			OnSetupPlayerInputComponent.Broadcast();
		}
	}
}

void AJCCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AJCCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AJCCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (GetNetMode() == NM_Standalone)
	{
		if (IsValid(Controller->PlayerState))
		{
			OnRep_PlayerState();
		}
	}

	if (OnPossessedByDel.IsBound())
	{
		OnPossessedByDel.Broadcast();
	}

	InitAbilitySystem();

	Client_NotifyPawnPossesion();
}

void AJCCharacter::Client_NotifyPawnPossesion_Implementation()
{
	InitDefaultAttributes();
	
	/*APlayerController* PlayerController = Cast<APlayerController>(GetController());

	if (IsValid(PlayerController))
	{
		if (PlayerController->IsLocalPlayerController())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
			{
				if (!Subsystem->HasMappingContext(DefaultMappingContext))
				{
					Subsystem->AddMappingContext(DefaultMappingContext, 0);
				}
			}
		}
	}*/
}


void AJCCharacter::InitAbilitySystem()
{
	AJCPlayerState* playerState = GetPlayerState<AJCPlayerState>();
	if (playerState == nullptr)
	{
		return;
	}

	AbilitySystemComponent = Cast<UJCAbilitySystemComponent>(playerState->GetAbilitySystemComponent());
	if (AbilitySystemComponent == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("AbilitySystemComponent를 찾을 수 없습니다."))
			return;
	}

	AbilitySystemComponent->InitAbilityActorInfo(playerState, this);

	AttributeSet = playerState->GetAttributeSet();
	if (AttributeSet == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("AttributeSet을 찾을 수 없습니다."));
		return;
	}

	InitDefaultAttributes();
}


void AJCCharacter::InitDefaultAttributes()
{
	if (AbilitySystemComponent == nullptr || DefaultAttributes == nullptr)
	{
		return;
	}

	FGameplayEffectContextHandle effectContext = AbilitySystemComponent->MakeEffectContext();
	effectContext.AddSourceObject(this);

	FGameplayEffectSpecHandle specHandle = AbilitySystemComponent->MakeOutgoingSpec(DefaultAttributes, 1.f, effectContext);
	if (specHandle.IsValid())
	{
		AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*specHandle.Data);
	}

	if (!DefaultPassiveEffects.IsEmpty())
	{
		//플레이어가 가진 기본 패시브 적용
		for (TSubclassOf<UGameplayEffect>& passiveEffects : DefaultPassiveEffects)
		{
			if (!IsValid(passiveEffects))
			{
				continue;
			}

			FGameplayEffectSpecHandle passiveSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(passiveEffects, 1.f, effectContext);
			if (specHandle.IsValid())
			{
				AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*passiveSpecHandle.Data);
			}
		}
	}
}

void AJCCharacter::OnRep_PlayerState()
{
	if (GetNetMode() == NM_Client)
	{
		InitAbilitySystem();
	}

	AJCPlayerController* playerControllerPtr = Cast<AJCPlayerController>(GetController());

	if (IsValid(playerControllerPtr))
	{
		AJCHUD* ingameHUD = Cast<AJCHUD>(playerControllerPtr->GetHUD());

		if (IsValid(ingameHUD))
		{
			AJCPlayerState* ingamePlayerState = GetPlayerState<AJCPlayerState>();

			if(IsValid(ingamePlayerState))
			{
				ingameHUD->SetupAttributeChanged(ingamePlayerState);
			}
		}
	}
}
