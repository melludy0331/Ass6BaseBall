// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"

#include "Ass6BaseBallGameMode.generated.h"

UCLASS()
class ASS6BASEBALL_API AAss6BaseBallGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AAss6BaseBallGameMode();
	
	bool ValidateInput(const FString& Input) const;
	
	FString JudgeGuess(const FString& Input) const;
	
	FString GetAnswerNumber() const
	{
		return AnswerNumber;
	}
	
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY()
	FString AnswerNumber;
	
	void GenerateAnswerNumber();
	
private:
	
};



