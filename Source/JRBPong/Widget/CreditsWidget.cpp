// Fill out your copyright notice in the Description page of Project Settings.


#include "CreditsWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

bool UCreditsWidget::Initialize()
{
	if (!Super::Initialize()) return false;
	if (QuitButton)
		QuitButton->OnClicked.AddDynamic(this, &UCreditsWidget::OnQuitButtonClick);
	
	return true;
}

void UCreditsWidget::OnQuitButtonClick()
{
	RemoveFromParent();
	UGameplayStatics::OpenLevel(GetWorld(), FName("MainMenuLevel"));
}
