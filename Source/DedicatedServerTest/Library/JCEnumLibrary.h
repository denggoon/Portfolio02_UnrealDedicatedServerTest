#pragma once

#include "CoreMinimal.h"

#include "JCEnumLibrary.generated.h"

// 무기의 타입
UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	None,
	Melee,
	Ranged,
	Throwable
};

// 무기의 종류
UENUM(BlueprintType)
enum class EWeaponOverlayType : uint8
{
	None,
	
	// 원거리 무기
	Revolver,
	Rifle,
	Shotgun,
	WinchesterM1887,
	KargJorgensen1889,

	// 근거리 무기
	Tomahawk,
	Machete,
	Knife,

	// 투척 무기
	Dynamite,
	Molotov,
	Caltrop,
	PoisonGas
};

// 캐릭터의 이동 상태
UENUM(BlueprintType)
enum class EGait : uint8
{
	None,
	Walking,
	Running,
	Sprinting
};

// 회전할때 사용할 타입
UENUM(BlueprintType)
enum class ERotationMode : uint8
{
	VelocityDirection,
	LookingDirection,	// 일반 상태
	Aiming,				// 조준 상태(마우스 우클릭)
	HipAiming,			// 지향사격 조준 상태
	ScopeAiming,		// 스코프(1인칭) 조준 상태
	AutoMoving			// 자동 이동 상태
};

// 캐릭터의 자세
UENUM(BlueprintType)
enum class EStance : uint8
{
	Standing,	// 서 있는 상태
	Crouching,	// 앉아 있는 상태
	KnockDown	// HP가 0이 되어 다운된 상태
};

// 캐릭터의 하체가 향하는 방향
UENUM(BlueprintType)
enum class EHipsDirection : uint8
{
	F,	// 전방
	B,	// 후방
	RF,	// 우측 전방
	RB,	// 우측 후방
	LF,	// 좌측 전방
	LB	// 좌측 후방
};

// 캐릭터의 이동 방향
UENUM(BlueprintType)
enum class EMovementDirection : uint8
{
	Forward,
	Right,
	Left,
	Backward
};

// Standing 상태로 넘어갈때 캐릭터가 어떤 상태인지를 체크
UENUM(BlueprintType)
enum class EGroundedEntryState : uint8
{
	None,
	Evade,
	Vaulting,

	// ALS
	Roll
};

// 캐릭터의 이동 상태를 체크
UENUM(BlueprintType)
enum class EMovementState : uint8
{
	None,
	Grounded,
	InAir,
	Mantling,
	Ragdoll,
	Ladder
};

// 직접 키 입력을 통해 실행하고 있는 캐릭터의 액션
UENUM(BlueprintType)
enum class EMovementAction : uint8
{
	None,
	MantleLow,
	MantleHigh,
	Vaulting,
	Hop,
	Evade,
	GettingUp,

	// ALS NPC 추가
	LowMantle,
	HighMantle,
	Rolling,
};

UENUM(BlueprintType)
enum class EMantleType : uint8
{
	Mantle,		// 올라가기
	Vaulting,	// 넘어가기
	Hop			// 훌쩍넘기
};

UENUM(BlueprintType)
enum class EEvadeDirection : uint8
{
	Front,
	Back,
	Left,
	Right
};

UENUM(BlueprintType)
enum class ENonPlayerKind : uint8
{
	Normal,		// 일반 몬스터
	Elite,		// 엘리트 몬스터
	Boss,		// 보스 몬스터
	Neutral,	// 중립 NPC
};

UENUM(BlueprintType)
enum class ENonPlayerPersonalityType : uint8
{
	Defensive  UMETA(DisplayName = "Defensive (방어적인)"),
	Normally  UMETA(DisplayName = "Normally (일반적인)"),
	Aggressive  UMETA(DisplayName = "Aggressive (공격적인)"),
};

UENUM(BlueprintType)
enum class EEscapeMeasureStatus : uint8
{
	None,			//아무것도 아닌 상태
	Standby,		//호출 대기 상태
	BeingCalled,	//소환 되는중
	Arrived,		//도착
	Left,			//떠남
};

UENUM(BlueprintType)
enum class EMessageCode : uint8
{
	Success,					//성공
	Fail,						//실패
	RogueDeclare,				//로그 선언
	RogueYield,					//로그 철회
	EscapeMeasureNoItem,		//탈출 수단 호출 아이템없음
	EscapeRequestNoItem,		//탈출 요청 아이템 없음
	EscapeMeasureCalled,		//탈출 수단 호출함
	EscapeMeasureArrived,		//탈출 수단 도착함
	EscapeRequestAccepted,		//탈출 받아들여짐
	WinnerNotify,				//승리자 안내
	Defeat,						//패배
	Wait,						//기다려주세요
	MatchStateNotify,			//현재 매치스테이트 안내
	RemainTime,					//남은시간
	BossKill,					//보스 킬
	EscapeItemAcquired,			//탈출 아이템 획득
	EscapeItemTransferred,		//탈출 아이템 탈취
	RespawnPlayer,				//플레이어 리스폰 관련
	EscapeMeasureRemainTime,	//탈출 수단 스폰 남은시간
	VanishNotify,				//배니싱 관련 안내
	VanishRemainTime,			//배니싱 남은시간 표시
	RewardItemAcquired,			//전리품 아이템 획득
	RewardItemDropped,			//전리품 아이템 떨어뜨림
	NotEscapePhase,				//탈출페이즈가 아님
	CannotDamageMode,			//모드를 시작하지 않아 데미지 입힐 수 없음
	CannotDamageTeam,			//같은 팀이라 데미지 입힐 수 없음
	NoticeMessage,					// 메세지 출력
	PlayerKillMessage				// 플레이어 Kill
};

// NPC AI에 적용하는 NPC상태 체크용
UENUM(BlueprintType)
enum class ENPCState : uint8
{
	None,
	MoveToCover,
	AIming,
	UnAiming,
	Returning,
	Stun,
	Down,
	Revive,
	Execution,

	TestMove
};

UENUM(BlueprintType)
enum class ESelectedCharPresetType : uint8
{
	NONE		UMETA(DisplayName = "NONE"),
	PRESETA		UMETA(DisplayName = "PRESETA"),
	PRESETB		UMETA(DisplayName = "PRESETB"),
	MAX

};

UENUM(BlueprintType)
enum class EMapIndicatorType: uint8
{
	TEAMMEMBER		UMETA(DisplayName = "TEAMMEMBER"),
	ENEMY			UMETA(DisplayName = "ENEMY"),
	START			UMETA(DisplayName = "START"),
	BOSS			UMETA(DisplayName = "BOSS"),
	EXIT			UMETA(DisplayName = "EXIT"),
	REWARD			UMETA(DisplayName = "REWARD"),
	DEATH			UMETA(DisplayName = "DEATH"),
	KNOCKDOWN		UMETA(DisplayName = "KNOCKDOWN"),

};

UENUM(BlueprintType)
enum class EHUDPingType: uint8
{
	NONE			UMETA(DisplayName = "NONE"),
	KNOCKDOWN		UMETA(DisplayName = "KNOCK DOWN"),
	REWARD			UMETA(DisplayName = "REWARD"),
	ENEMY			UMETA(DisplayName = "ENEMY"),
};


// ALS 기능
UENUM(BlueprintType)
enum class EOverlayState : uint8 // ALS OverlayState 관리
{
	Default,
	Masculine,
	Feminine,
	Injured,
	HandsTied,
	Rifle,
	PistolOneHanded,
	PistolTwoHanded,
	Bow,
	Torch,
	Binoculars,
	Box,
	Barrel
};

// 아이템 드랍 컨디션
UENUM(BlueprintType)
enum class EItemDropCondition: uint8 
{
	NONE				UMETA(ToolTip="아이템을 드랍하지 않음"),
	DROPONDEATH			UMETA(ToolTip = "사망시 아이템 드랍"),
	DROPONINTERACT		UMETA(ToolTip = "인터렉션시 레벨상에 드랍"),
	ACQUIREONDEATH		UMETA(ToolTip = "사망시 인벤에 바로 획득"),
	ACQUIREONINTERACT	UMETA(ToolTip = "인터렉션시 인벤에 바로 획득"),
	SPECIALCONDITION	UMETA(ToolTip = "특수조건: 배니싱이 된 이후 라든지"),
};

UENUM(BlueprintType)
enum class EJCFieldActivationType: uint8
{
	DELAY				UMETA(ToolTip = "딜레이 이후 한번 발생"),
	ONTICK				UMETA(ToolTip = "매 틱 마다 발생"),
	ONTICKWITHDELAY		UMETA(ToolTip = "딜레이 이후 매 틱 마다 발생"),
	TRIGGER				UMETA(ToolTip = "특정 조건 이후 발생 (권장 옵션)"),
};

UENUM(BlueprintType)
enum class EPickupMotionType: uint8
{
	NONE				UMETA(ToolTip = "별도 모션없음. 시스템에 위임"),
	GROUND				UMETA(ToolTip = "바닥에 있는 아이템 집는 모선"),
	TABLE				UMETA(ToolTip = "테이블 위에 있는 아이템 집는 모션"),
	STANDSEARCH			UMETA(ToolTip = "서서 뒤지는 모션"),
};

UENUM(BlueprintType)
enum class EWeaponSlotType : uint8
{
	PRIMARY				UMETA(ToolTip = "주 무기. 1번슬롯 (인덱스 0에 배정)"),
	SECONDARY			UMETA(ToolTip = "보조 무기. 2번슬롯 (인덱스 1에 배정)"),
	MELEE				UMETA(ToolTip = "근접 무기. 3번슬롯 (인덱스 2에 배정)"),
	THROWABLE			UMETA(ToolTip = "투척 무기. 4번슬롯 (인덱스 3에 배정)"),

	MAX					UMETA(Hidden),
};

UENUM(BlueprintType)
enum class EMeleeWeaponSwingDirection: uint8
{
	TO_MIDDLE			UMETA(ToolTip = "중앙으로 휘두름"),
	TO_LEFT				UMETA(ToolTip = "왼쪽으로 휘두름"),
	TO_RIGHT			UMETA(ToolTip = "오른쪽으로 휘두름"),
};

UENUM(BlueprintType)
enum class EUIComponent : uint8
{
	NONE			UMETA(DisplayName = "NONE"),
	INPUT			UMETA(DisplayName = "INPUT"),
	CHEAT_COMMAND	UMETA(DisplayName = "CHEAT_COMMAND")
};

UENUM(BlueprintType)
enum class EUICommonWindow : uint8
{
	CHEAT_COMMAND	UMETA(DisplayName = "CHEAT_COMMAND")
};

// By YoungSun_2023_04_20 : (임시) 캠페인 모드 미션 정보.
UENUM(BlueprintType)
enum class EMissionGoalType : uint8				// 미션 목표 타입
{
	None,

	Kill,
	Move,
	Wait,
	KillGroup,
	PlaySequence,
	VisitNPC,
	ControlGadget
};

UENUM(BlueprintType)
enum class EMissionStateCheckType : uint8	// 미션 상태 체크 타입 : 미션 상태에따른 분기를 결정할때 사용
{
	None,

	Progress,
	Complete
};

UENUM(BlueprintType)
enum class EGateTriggerActionConditionCheckType : uint8		// GateTrigger에서 Action Condition 을 체크하는 타입
{
	Overlapped,		// TriggerBox에 Overlap 됐을때 체크..
	Observation		// 설정된 조건이 만족되면 Action 실행
};

UENUM(BlueprintType)
enum class EGateTriggerActionLimitsType : uint8		// GateTrigger 에서 Action(Open / Close) 발동 제한
{
	Once,				// 한번만 발동.
	Unlimit			// 제한 없음.
};

UENUM(BlueprintType)
enum class EGameDifficulty : uint8 // 게임모드 난이도
{
	Easy,
	Normal,
	Hard
};

UENUM(BlueprintType)
enum class EActorInteractionType : uint8	// Actor(NPC / 기타 GameObjectActor) 의 Interaction Type
{
	None,

	// Mission...
	MissionTalk,
	MissionControl,
	MissionRewardItem,

	// Encounter...
	EncounterTalk,
	EncounterControl,
	EncounterRewardItem
};

UENUM(BlueprintType)
enum class EActorInteractionLimitsType : uint8	// GameObjectActor 의 Interaction 제한
{
	None,

	Once,			// 한번만 
	Count,		// 설정 횟수 만큼만
	Unlimit		// 제한없음
};

UENUM(BlueprintType)
enum class EPlayerAutoMoveType : uint8	// Player 자동 이동 타입
{
	None,

	Walking,
	Teleport
};

UENUM(BlueprintType)
enum class ECompassIconType : uint8	// 나침반 아이콘(종류) 타입
{
	None,

	Mission,
	Encounter,
	LandMark,
	Rule_Hint,				// 현상금 사냥 모드 : 단서 위치(임시)
	Rule_Boss,			// 현상금 사냥 모드 : 보스 위치(임시)
	Rule_Escape,			// 현상금 사냥 모드 : 탈출구 위치(임시)
	Etc
};

UENUM(BlueprintType)
enum class ECompassIconImageType : uint8	// 나침반 아이콘(이미지) 타입
{
	None,

	Npc,
	Location,
	Wait,
	Hint,
	Boss,
	Exit
};

UENUM(BlueprintType)
enum class ECompassiconShowType : uint8 // 나침반 표시 조건
{
	None,

	Always,				// 항상 표시.
	Activate				// 별도 항목별 조건 체크후 표시(수동)
};

UENUM(BlueprintType)
enum class EReactionConditionType : uint8	 // 리액션 조건 타입
{
	None,

	General,
	Mission,
	EncounterEvent
};

UENUM(BlueprintType)
enum class EReactionType : uint8	// 리액션 타입
{
	None,

	Speech,								// 대사 출력.
	PlaySequence,						// LevelSequence 재생
	MissionUpdate,						// Mission 업데이트
	EncounterEventUpdate,			// Encounter Event 업데이트
};

UENUM(BlueprintType)
enum class EInteractAnimationType : uint8	// 리액션 타입
{
	Default,

	None,
	PickUp
};

UENUM(BlueprintType)
enum class EGameAlarmType : uint8 // 알림 타입
{
	None,

	GetHint,					// 힌트 획득
	StartBossBattle,			// 보스 전투 시작
	StartVanishing,			// 배니싱 시작
	GetSaddle				// 말 안장 획득
};