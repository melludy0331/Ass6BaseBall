// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseballPlayerController.h"
#include "BaseballGameState.h"
#include "Ass6BaseBallGameMode.h"
#include "BaseballHUD.h"
#include "BaseballPlayerState.h"

void ABaseballPlayerController::ServerSendChat_Implementation(const FString& Message)
{
	MulticastReceiveChat(Message);
}

void ABaseballPlayerController::MulticastReceiveChat_Implementation(const FString& Message)
{
	UE_LOG(LogTemp, Log, TEXT("Chat : %s"), *Message);

	ABaseballHUD* BaseballHUD = Cast<ABaseballHUD>(GetHUD());

	if (BaseballHUD)
	{
		BaseballHUD->ReceiveChatMessage(Message);
	}
}


void ABaseballPlayerController::ClientReceiveChat_Implementation(const FString& Message)
{
	UE_LOG(LogTemp, Log, TEXT("Client Chat : %s"), *Message);
}

void ABaseballPlayerController::ServerSubmitNumber_Implementation(
	const FString& Number)
{
	UE_LOG(LogTemp, Warning,
		TEXT("=== ServerSubmitNumber START : %s ==="),
		*Number);

	// GameState 가져오기
	ABaseballGameState* GameState =
		GetWorld()->GetGameState<ABaseballGameState>();

	if (!GameState)
	{
		UE_LOG(LogTemp, Error, TEXT("GameState is NULL"));
		return;
	}

	if (GameState->IsGameFinished())
	{
		UE_LOG(LogTemp, Warning,
			TEXT("Game Already Finished"));

		return;
	}
	
	
	// 현재 턴인지 검사
	if (GameState->GetCurrentTurnPlayer() != this)
	{
		UE_LOG(LogTemp, Warning,
			TEXT("Not Your Turn : %s"),
			*GetName());

		return;
	}

	// GameMode 가져오기
	AAss6BaseBallGameMode* GameMode =
		GetWorld()->GetAuthGameMode<AAss6BaseBallGameMode>();

	if (!GameMode)
	{
		UE_LOG(LogTemp, Error, TEXT("GameMode is NULL"));
		return;
	}

	// 입력 검사
	if (!GameMode->ValidateInput(Number))
	{
		UE_LOG(LogTemp, Warning,
			TEXT("Invalid Number : %s"),
			*Number);

		return;
	}
	
	ABaseballPlayerState* BaseballPlayerState =
	GetPlayerState<ABaseballPlayerState>();

	if (!BaseballPlayerState)
	{
		UE_LOG(LogTemp, Error,
			TEXT("BaseballPlayerState is NULL!"));

		return;
	}

	if (BaseballPlayerState->GetCurrentAttempt() >=
		BaseballPlayerState->GetMaxAttempt())
	{
		UE_LOG(LogTemp, Warning,
			TEXT("No Attempts Left : %s"),
			*GetName());

		return;
	}

	BaseballPlayerState->AddAttempt();

	UE_LOG(LogTemp, Warning,
		TEXT("Attempt : %d / %d"),
		BaseballPlayerState->GetCurrentAttempt(),
		BaseballPlayerState->GetMaxAttempt());

	// 숫자야구 판정
	const FString Result = GameMode->JudgeGuess(Number);

	UE_LOG(LogTemp, Warning,
		TEXT("Guess : %s / Result : %s"),
		*Number,
		*Result);

	GameState->MulticastReceiveResult(Result);

	// 정답을 맞춘 경우
	if (Result == TEXT("3S0B"))
	{
		GameState->SetGameFinished(this);

		return;
	}

	APlayerController* NextPlayer =
		GameState->GetNextTurnPlayer();

	if (NextPlayer)
	{
		GameState->SetCurrentTurnPlayer(NextPlayer);

		UE_LOG(LogTemp, Warning,
			TEXT("Next Turn Player : %s"),
			*NextPlayer->GetName());
	}
	else
	{
		UE_LOG(LogTemp, Warning,
			TEXT("Baseball Game Draw!"));

		GameState->SetGameFinished(nullptr);
	}
	
}

