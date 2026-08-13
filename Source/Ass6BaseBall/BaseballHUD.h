// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "BaseballHUD.generated.h"

class UUserWidget;

UCLASS()
class ASS6BASEBALL_API ABaseballHUD : public AHUD
{
	GENERATED_BODY()

public:

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintPure, Category = "UI")
	UUserWidget* GetChatWidget() const
	{
		return ChatWidget;
	}
	
	UFUNCTION(BlueprintImplementableEvent)
	void ReceiveChatMessage(const FString& Message);
	
	UFUNCTION(BlueprintImplementableEvent)
	void AddBaseballResult(const FString& Result);
	
protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UUserWidget> ChatWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> ChatWidget;
	
};