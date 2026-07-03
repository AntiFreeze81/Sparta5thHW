#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "MyGameState.generated.h"

UCLASS()
class MY3RDHW_API AMyGameState : public AGameState
{
	GENERATED_BODY()
	
public:
	AMyGameState();
	
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	int32 CurrentLevelIndex;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	int32 MaxLevels;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	TArray<FName> LevelMapNames;
	
	FTimerHandle HUDUpdateTimerHandle;
	FTimerHandle IncreasePlayTimerHandle;
	
	UFUNCTION(BlueprintCallable, Category = "Level")
	void OnGameOver();
	
	void UpdateHUD();
	void StartLevel();
	void EndLevel();
	void IncreasePlay();
};
