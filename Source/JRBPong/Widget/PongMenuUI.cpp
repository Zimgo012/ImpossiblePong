// Fill out your copyright notice in the Description page of Project Settings.


#include "PongMenuUI.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"


bool UPongMenuUI::Initialize()
{
	if (!Super::Initialize()) return false;

	if (PlayButton)
		PlayButton->OnClicked.AddDynamic(this, &UPongMenuUI::OnPlayButtonClicked);

	if (QuitButton)
		QuitButton->OnClicked.AddDynamic(this, &UPongMenuUI::OnQuitButtonClicked);

	if (CreditsButton)
		CreditsButton->OnClicked.AddDynamic(this, &UPongMenuUI::OnCreditsButtonClicked);

	return true;
}

void UPongMenuUI::OnPlayButtonClicked()
{
	RemoveFromParent();
	UGameplayStatics::OpenLevel(this,FName("PongLevel"));

	
}

void UPongMenuUI::OnQuitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, true);
}

void UPongMenuUI::OnCreditsButtonClicked()
{

	RemoveFromParent();
	UGameplayStatics::OpenLevel(this,FName("Credits"));
}
