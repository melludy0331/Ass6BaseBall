// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseballHUD.h"
#include "Blueprint/UserWidget.h"

void ABaseballHUD::BeginPlay()
{
	Super::BeginPlay();

	if (ChatWidgetClass)
	{
		ChatWidget = CreateWidget<UUserWidget>(
			GetWorld(),
			ChatWidgetClass
		);

		if (ChatWidget)
		{
			ChatWidget->AddToViewport();
		}
	}
}