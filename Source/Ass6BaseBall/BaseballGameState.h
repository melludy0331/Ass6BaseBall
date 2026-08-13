#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "BaseballGameState.generated.h"

class APlayerController;

UCLASS()
class ASS6BASEBALL_API ABaseballGameState : public AGameStateBase
{
	GENERATED_BODY()

public:

	UFUNCTION(NetMulticast, Reliable)
	void MulticastReceiveResult(const FString& Result);

	// 현재 턴 플레이어
	UPROPERTY(Replicated, BlueprintReadOnly)
	TObjectPtr<APlayerController> CurrentTurnPlayer;

	void SetCurrentTurnPlayer(APlayerController* NewPlayer);

	APlayerController* GetCurrentTurnPlayer() const
	{
		return CurrentTurnPlayer;
	}

	APlayerController* GetNextTurnPlayer() const;
	
	// 게임 종료 여부
	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bGameFinished = false;

	// 승리한 플레이어
	UPROPERTY(Replicated, BlueprintReadOnly)
	TObjectPtr<APlayerController> WinnerPlayer;
	
	bool IsGameFinished() const
	{
		return bGameFinished;
	}

	APlayerController* GetWinnerPlayer() const
	{
		return WinnerPlayer;
	}
	
	void SetGameFinished(APlayerController* Winner);
	
protected:

	virtual void GetLifetimeReplicatedProps(
		TArray<FLifetimeProperty>& OutLifetimeProps
	) const override;
	
	
	
};

