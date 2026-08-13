// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseballPlayerState.h"
#include "Net/UnrealNetwork.h"

ABaseballPlayerState::ABaseballPlayerState()
{
	CurrentAttempt = 0;
	MaxAttempt = 3;
}

void ABaseballPlayerState::AddAttempt()
{
	if (CurrentAttempt < MaxAttempt)
	{
		CurrentAttempt++;
	}
}

void ABaseballPlayerState::GetLifetimeReplicatedProps(
	TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(
		ABaseballPlayerState,
		CurrentAttempt
	);
}