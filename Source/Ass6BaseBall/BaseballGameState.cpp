#include "BaseballGameState.h"
#include "BaseballHUD.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"
#include "BaseballPlayerState.h"

void ABaseballGameState::MulticastReceiveResult_Implementation(
	const FString& Result)
{
	UE_LOG(LogTemp, Warning,
		TEXT("Baseball Result : %s"),
		*Result);

	APlayerController* PlayerController =
		GetWorld()->GetFirstPlayerController();

	if (!PlayerController)
	{
		return;
	}

	ABaseballHUD* HUD =
		Cast<ABaseballHUD>(PlayerController->GetHUD());

	if (HUD)
	{
		HUD->AddBaseballResult(Result);
	}
}

void ABaseballGameState::SetCurrentTurnPlayer(
	APlayerController* NewPlayer)
{
	CurrentTurnPlayer = NewPlayer;
}

void ABaseballGameState::GetLifetimeReplicatedProps(
	TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(
		ABaseballGameState,
		CurrentTurnPlayer
	);

	DOREPLIFETIME(
		ABaseballGameState,
		bGameFinished
	);

	DOREPLIFETIME(
		ABaseballGameState,
		WinnerPlayer
	);
}

APlayerController* ABaseballGameState::GetNextTurnPlayer() const
{
	TArray<APlayerController*> Players;

	for (FConstPlayerControllerIterator It =
		GetWorld()->GetPlayerControllerIterator();
		It;
		++It)
	{
		APlayerController* PlayerController = It->Get();

		if (PlayerController)
		{
			Players.Add(PlayerController);
		}
	}

	if (Players.Num() < 2)
	{
		return nullptr;
	}

	const int32 CurrentIndex =
		Players.IndexOfByKey(CurrentTurnPlayer);

	if (CurrentIndex == INDEX_NONE)
	{
		return Players[0];
	}

	// 현재 플레이어 다음부터 순서대로 확인
	for (int32 Offset = 1; Offset <= Players.Num(); ++Offset)
	{
		const int32 NextIndex =
			(CurrentIndex + Offset) % Players.Num();

		APlayerController* NextPlayer =
			Players[NextIndex];

		if (!NextPlayer)
		{
			continue;
		}

		ABaseballPlayerState* PlayerState =
			NextPlayer->GetPlayerState<ABaseballPlayerState>();

		if (!PlayerState)
		{
			continue;
		}

		// 아직 시도 횟수가 남은 플레이어만 선택
		if (PlayerState->GetCurrentAttempt() <
			PlayerState->GetMaxAttempt())
		{
			return NextPlayer;
		}
	}

	// 모든 플레이어가 시도를 모두 사용한 경우
	return nullptr;
}

void ABaseballGameState::SetGameFinished(
	APlayerController* Winner)
{
	bGameFinished = true;
	WinnerPlayer = Winner;

	UE_LOG(
		LogTemp,
		Warning,
		TEXT("Baseball Game Finished! Winner : %s"),
		Winner ? *Winner->GetName() : TEXT("None")
	);
}