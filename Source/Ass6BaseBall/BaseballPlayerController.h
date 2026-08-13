// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BaseballPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class ASS6BASEBALL_API ABaseballPlayerController : public APlayerController
{
	GENERATED_BODY()
	
	
public:
	// 클라이언트 → 서버
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void ServerSendChat(const FString& Message);

	// 서버 → 모든 클라이언트
	UFUNCTION(NetMulticast, Reliable, BlueprintCallable)
	void MulticastReceiveChat(const FString& Message);

	// 서버 → 해당 클라이언트
	UFUNCTION(Client, Reliable)
	void ClientReceiveChat(const FString& Message);
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void ServerSubmitNumber(const FString& Number);
	
	
	
};
