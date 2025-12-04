#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "Item/InventorySystem/JCInventoryStructLibrary.h"
#include "JCGameMode.generated.h"

/**
 * [정지완]
 * 인게임 게임모드 제작에 사용되는 게임모드 클래스입니다.
 */

namespace SpawnPointName
{
	extern DEDICATEDSERVERTEST_API const FName A;
	extern DEDICATEDSERVERTEST_API const FName B;
	extern DEDICATEDSERVERTEST_API const FName C;
}

namespace MatchState
{
	extern DEDICATEDSERVERTEST_API const FName Phase1; //페이즈1
	extern DEDICATEDSERVERTEST_API const FName Result; //결과 표시용
}

DECLARE_DELEGATE(FOnMatchStateDelegate);

UCLASS()
class DEDICATEDSERVERTEST_API AJCGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	AJCGameMode();

protected:

	TMap<FName, FTimerDelegate> MatchStateTickMap;

	FTimerHandle MatchStateTickTimerHandle;

	const float MatchStateTickRate = 1.0f;

	TMap<FName, FOnMatchStateDelegate> MatchStateLeaveMap;

public:

	UFUNCTION(BlueprintCallable)
	void K2_SetMatchState(FName NewState);

	virtual void SetMatchState(FName NewState) override;

	virtual void OnMatchStateSet() override;

#pragma region FSM-Like
	//언리얼에는 MatchState가 바뀔때 호출되는 함수는 있으나, FSM에서 처럼 State를 빠져나갈때 (Leave), State가 진행중일때의 상태를 별도로 제공하지 않으므로, 
	//아래와 같은 함수들을 추가로 만들어서 FSM과 같은 구조를 가지도록 함.

	//Match State별 수행할 틱을 등록하는 함수
	virtual void RegisterMatchStateTickFunc(FName _matchState, FTimerDelegate _onMatchStateTickTimerDel);

	//Match State별 종료시 수행할 행동을 등록하는 함수
	virtual void RegisterMatchStateLeaveFunc(FName _matchState, FOnMatchStateDelegate _onMatchStateLeaveDel);

	//특정 매치스테이트가 끝날때 맵에서 등록된 함수를 호출하여 실행하는 함수
	virtual void OnMatchStateLeave(FName _matchState);

	void OnPhase1Leave();

	//페이즈 1이 시작되었을때 매 틱마다 호출되는 함수
	virtual void OnPhase1Tick();

	void OnResultTick();

#pragma endregion FSM-Like

public:

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

	FString InitNewPlayer(APlayerController* NewPlayerController, const FUniqueNetIdRepl& UniqueId, const FString& Options, const FString& Portal);
	
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
	void Tick(float DeltaTime);

public:

	float MatchTimeLeft;

	float ResultTimeLeft;

public:

	/*UPROPERTY(EditDefaultsOnly)
	FInventoryRulesForMode InventoryRulesForMode;*/
};