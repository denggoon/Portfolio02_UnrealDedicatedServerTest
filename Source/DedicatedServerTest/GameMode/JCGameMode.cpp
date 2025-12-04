// Fill out your copyright notice in the Description page of Project Settings.


#include "JCGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"
#include "PlayerController/JCPlayerController.h"
#include "PlayerState/JCPlayerState.h"
#include "EngineUtils.h"

namespace MatchState
{
	const FName Phase1 = FName("Phase1");//페이즈 1
	const FName Result = FName("Result"); //결과 표시용
}

AJCGameMode::AJCGameMode()
{
}

void AJCGameMode::K2_SetMatchState(FName NewState)
{
	SetMatchState(NewState);
}

void AJCGameMode::SetMatchState(FName NewState)
{
	if (MatchState != NewState)
	{
		OnMatchStateLeave(MatchState); //스테이트의 변화가 있으면, 스테이트 변경전에 해야할 함수를 호출
	}

	Super::SetMatchState(NewState);
}

void AJCGameMode::OnMatchStateLeave(FName _matchState)
{
	GetWorld()->GetTimerManager().ClearTimer(MatchStateTickTimerHandle); //MatchStateTickTimerHandle에 등록되어 가동중인 틱함수를 해제한다.

	FOnMatchStateDelegate* matchStateLeaveDel = MatchStateLeaveMap.Find(_matchState);

	if (matchStateLeaveDel != nullptr) //MatchStateLeaveMap에 등록된 매치스테이트 종료시 호출될 함수가 있으면, 해당 함수를 실행.
	{
		matchStateLeaveDel->ExecuteIfBound();
	}
	else {
		UE_LOG(LogTemp, Warning, TEXT("###JCGameMode::OnMatchStateLeave - No OnLeaveDelegate Assigned for match state %s"), *_matchState.ToString());
	}
}

void AJCGameMode::OnMatchStateSet()
{
	Super::OnMatchStateSet();

	FTimerDelegate* matchStateTickDel = MatchStateTickMap.Find(MatchState);

	if (matchStateTickDel != nullptr) //MatchState 별 틱함수 맵에 등록된 델리게이트가 있으면 타이머 핸들에 등록하여 틱함수 가동.
	{
		GetWorldTimerManager().SetTimer(MatchStateTickTimerHandle, *matchStateTickDel, MatchStateTickRate, true);
	}
	else {
		UE_LOG(LogTemp, Warning, TEXT("###AJCGameMode::OnMatchStateSet - No FTimerDelegate Assigned for match state %s"), *MatchState.ToString());
	}
}

void AJCGameMode::RegisterMatchStateTickFunc(FName _matchState, FTimerDelegate _onMatchStateTickTimerDel)
{
	if (!MatchStateTickMap.Contains(_matchState)) //MatchState 별 함수맵에 틱함수 등록.
	{
		MatchStateTickMap.Emplace(_matchState, _onMatchStateTickTimerDel);
	}
	else {
		UE_LOG(LogTemp, Warning, TEXT("###JCGameMode::RegisterMatchStateTickFunc - tick function for match state %s is already assigned in MatchStateTickMap"), *_matchState.ToString());
	}
}

void AJCGameMode::RegisterMatchStateLeaveFunc(FName _matchState, FOnMatchStateDelegate _onMatchStateLeaveDel)
{
	if (!MatchStateLeaveMap.Contains(_matchState)) //MatchState 별 함수맵에 틱함수 등록.
	{
		MatchStateLeaveMap.Emplace(_matchState, _onMatchStateLeaveDel);
	}
	else {
		UE_LOG(LogTemp, Warning, TEXT("###JCGameMode::RegisterMatchStateLeaveFunc - tick function for match state %s is already assigned in MatchStateLeaveMap"), *_matchState.ToString());
	}
}

void AJCGameMode::OnPhase1Leave()
{
	//페이즈 1을 빠져나갈때 호출되는 함수
}

void AJCGameMode::OnPhase1Tick()
{
	//페이즈 1이 시작되었을때 매 틱마다 호출되는 함수
}

void AJCGameMode::OnResultTick()
{
	//Result State 가 시작되었을때 매 틱마다 호출되는 함수
}

void AJCGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	//스테이트별 Tick 함수 및 Leave 함수 등록 구간
	FTimerDelegate matchStatePreResultTickDel = FTimerDelegate::CreateUObject(this, &AJCGameMode::OnPhase1Tick);
	RegisterMatchStateTickFunc(MatchState::Phase1, matchStatePreResultTickDel);

	FTimerDelegate matchStateResultTickDel = FTimerDelegate::CreateUObject(this, &AJCGameMode::OnResultTick);
	RegisterMatchStateTickFunc(MatchState::Result, matchStateResultTickDel);

	FOnMatchStateDelegate onStartMatchStateLeaveDel;
	onStartMatchStateLeaveDel.BindUObject(this, &AJCGameMode::OnPhase1Leave);

	RegisterMatchStateLeaveFunc(MatchState::Phase1, onStartMatchStateLeaveDel);

	UE_LOG(LogTemp, Warning, TEXT("###AJCGameMode - InitGame"));
}


namespace SpawnPointName
{
	const FName A;
	const FName B;
	const FName C;
}

FString AJCGameMode::InitNewPlayer(APlayerController* NewPlayerController, const FUniqueNetIdRepl& UniqueId, const FString& Options, const FString& Portal /* = TEXT("") */)
{
	FString strOption = UGameplayStatics::ParseOption(Options, TEXT("NickName"));
	int intOption = UGameplayStatics::GetIntOption(Options, TEXT("UserID"), -1);

	int spawnPointIndex = UGameplayStatics::GetIntOption(Options, TEXT("SpawnPointIndex"), -1);
	//전달받은 플레이어의 스폰위치 인덱스를 파싱

	AJCPlayerState* playerState = NewPlayerController->GetPlayerState<AJCPlayerState>();
	
	if (IsValid(playerState))
	{
		playerState->SpawnPointIndex = spawnPointIndex;
	}
	//게임 진행에 필요한 플레이어별 개인 정보는 PlayerState에 보관했다가 차후에 사용
	
	return Super::InitNewPlayer(NewPlayerController, UniqueId, Options, Portal);
}

AActor* AJCGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	// Choose a player start
	APlayerStart* FoundPlayerStart = nullptr;
	UWorld* World = GetWorld();

	AJCPlayerController* pc = Cast<AJCPlayerController>(Player);

	if (!IsValid(pc))
	{
		UE_LOG(LogTemp, Error, TEXT("###AJCGameMode ChoosePlayerStart_Implementation - pc 로 캐스팅 할수 없었습니다."));
		return nullptr;
	}

	//플레이어 스테이트에 저장된 스폰위치를 기반으로 PlayerStart 위치 검색
	const FName& spawnPointNameForPC = pc->GetPlayerState<AJCPlayerState>()->GetSpawnPointName();

	for (TActorIterator<APlayerStart> It(World); It; ++It)
	{
		FoundPlayerStart = *It;

		if (FoundPlayerStart->PlayerStartTag.IsEqual(spawnPointNameForPC))
		{
			UE_LOG(LogTemp, Warning, TEXT("###AJCGameMode ChoosePlayerStart_Implementation - 맵 상에 StartTag: %s 로 설정된 PlayerStart를 찾았습니다."), *spawnPointNameForPC.ToString());
			break;
		}
		else
		{
			FoundPlayerStart = nullptr;
		}
	}

	if (FoundPlayerStart == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("###AJCGameMode ChoosePlayerStart_Implementation - 맵 상에 StartTag: %s 로 설정된 PlayerStart가 없습니다."), *spawnPointNameForPC.ToString());
		FoundPlayerStart = Cast<APlayerStart>(Super::ChoosePlayerStart_Implementation(Player));
	}

	return FoundPlayerStart;
}

void AJCGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (MatchState == MatchState::Phase1)
	{
		if (MatchTimeLeft > 0.f)
		{
			MatchTimeLeft -= GetWorld()->GetDeltaSeconds();
			if (MatchTimeLeft <= 0.f)
			{
				SetMatchState(MatchState::Result); //시간이 다되면 강제로 Result행.
			}
		}
	}
	else if (MatchState == MatchState::Result)
	{
		if (ResultTimeLeft >= 0.f)
		{
			ResultTimeLeft -= GetWorld()->GetDeltaSeconds();
			if (ResultTimeLeft <= 0.f) //결과 표시 시간이 지나면 게임 재시작.
			{
				RestartGame();
			}
		}
	}
}