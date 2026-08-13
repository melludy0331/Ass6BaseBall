// Copyright Epic Games, Inc. All Rights Reserved.

#include "Ass6BaseBallGameMode.h"
#include "UObject/ConstructorHelpers.h"
#include "BaseballGameState.h"
#include "GameFramework/PlayerController.h"

AAss6BaseBallGameMode::AAss6BaseBallGameMode()
{
	
}



void AAss6BaseBallGameMode::BeginPlay()
{
	Super::BeginPlay();

	GenerateAnswerNumber();

	APlayerController* FirstPlayer =
		GetWorld()->GetFirstPlayerController();

	ABaseballGameState* BaseballGameState =
		GetGameState<ABaseballGameState>();

	if (BaseballGameState && FirstPlayer)
	{
		BaseballGameState->SetCurrentTurnPlayer(FirstPlayer);

		UE_LOG(LogTemp, Warning,
			TEXT("First Turn Player : %s"),
			*FirstPlayer->GetName());
	}
}

void AAss6BaseBallGameMode::GenerateAnswerNumber()
{
	AnswerNumber.Empty();

	while (AnswerNumber.Len() < 3)
	{
		const int32 Number = FMath::RandRange(1, 9);
		const FString NumberString = FString::FromInt(Number);

		if (!AnswerNumber.Contains(NumberString))
		{
			AnswerNumber += NumberString;
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Baseball Answer : %s"), *AnswerNumber);
}

bool AAss6BaseBallGameMode::ValidateInput(const FString& Input) const
{
	// 3자리인지 검사
	if (Input.Len() != 3)
	{
		return false;
	}

	// 숫자만 들어왔는지 검사
	for (TCHAR Character : Input)
	{
		if (!FChar::IsDigit(Character))
		{
			return false;
		}

		// 0은 허용하지 않음
		if (Character == '0')
		{
			return false;
		}
	}

	// 중복 숫자 검사
	if (Input[0] == Input[1] ||
		Input[0] == Input[2] ||
		Input[1] == Input[2])
	{
		return false;
	}

	return true;
}

FString AAss6BaseBallGameMode::JudgeGuess(const FString& Input) const
{
	int32 Strike = 0;
	int32 Ball = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		// 숫자와 자리가 모두 같음
		if (Input[i] == AnswerNumber[i])
		{
			Strike++;
		}
		// 숫자는 존재하지만 자리가 다름
		else if (AnswerNumber.Contains(FString::Chr(Input[i])))
		{
			Ball++;
		}
	}

	if (Strike == 0 && Ball == 0)
	{
		return TEXT("OUT");
	}

	return FString::Printf(TEXT("%dS%dB"), Strike, Ball);
}