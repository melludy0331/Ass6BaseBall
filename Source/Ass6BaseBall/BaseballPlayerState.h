// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "BaseballPlayerState.generated.h"

UCLASS()
class ASS6BASEBALL_API ABaseballPlayerState : public APlayerState
{
	GENERATED_BODY()

public:

	ABaseballPlayerState();

	UFUNCTION(BlueprintPure)
	int32 GetCurrentAttempt() const
	{
		return CurrentAttempt;
	}

	UFUNCTION(BlueprintPure)
	int32 GetMaxAttempt() const
	{
		return MaxAttempt;
	}

	void AddAttempt();

protected:

	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 CurrentAttempt;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 MaxAttempt;

	virtual void GetLifetimeReplicatedProps(
		TArray<FLifetimeProperty>& OutLifetimeProps
	) const override;
};