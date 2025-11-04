#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "PongGameInstance.generated.h"

UCLASS()
class JRBPONG_API UPongGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite)
	int32 PlayerWins = 0;

	UFUNCTION()
	void AddWin() { PlayerWins++; }

	UFUNCTION()
	void ResetWins() { PlayerWins = 0; }
};
