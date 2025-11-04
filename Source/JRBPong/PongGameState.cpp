// Fill out your copyright notice in the Description page of Project Settings.


#include "PongGameState.h"

void APongGameState::AddScore(bool bPlayerScored)
{
	if (bPlayerScored)
	{
		PlayerScore++;
	}
}
