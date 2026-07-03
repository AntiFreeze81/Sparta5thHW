#include "MyGameState.h"
#include "MyPlayerController.h"
#include "MyCharacter.h"
#include "MyGameInstance.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "MyGameInstance.h"

AMyGameState::AMyGameState()
{
	CurrentLevelIndex = 0;
	MaxLevels = 3;
}

void AMyGameState::BeginPlay()
{
	Super::BeginPlay();
	StartLevel();
}

void AMyGameState::UpdateHUD()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AMyPlayerController* MyPlayerController = Cast<AMyPlayerController>(PlayerController))
		{
			UUserWidget* HUDWidget = MyPlayerController->GetHUDWidget();
			
			if (UTextBlock* HPText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("HP"))))
			{
				AMyCharacter* MyCharacter = Cast<AMyCharacter>(MyPlayerController->GetCharacter());
				HPText->SetText(FText::FromString(FString::Printf(TEXT("HP : %.f"), MyCharacter->CurrentHealth)));
			}
			if (UTextBlock* TimeText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("TimeText"))))
			{
				UMyGameInstance* MyGameInstance = Cast<UMyGameInstance>(GetGameInstance());
				TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time : %.1f"), MyGameInstance->TotalTime)));
			}
		}
	}
}

void AMyGameState::OnGameOver()
{
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (AMyPlayerController* MyPlayerController = Cast<AMyPlayerController>(PlayerController))
	{
		MyPlayerController->ShowMainMenu(true);
	}
}

void AMyGameState::StartLevel()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AMyPlayerController* MyPlayerController = Cast<AMyPlayerController>(PlayerController))
		{
			MyPlayerController->ShowGamePlayHUD();
		}
	}
	
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UMyGameInstance* MyGameInstance = Cast<UMyGameInstance>(GameInstance);
		if (MyGameInstance)
		{
			CurrentLevelIndex = MyGameInstance->CurrentLevelIndex;
		}
	}
	GetWorldTimerManager().SetTimer(IncreasePlayTimerHandle, this, &AMyGameState::IncreasePlay, 0.1f, true);
	//GetWorldTimerManager().SetTimer(HUDUpdateTimerHandle, this, &AMyGameState::UpdateHUD, 0.1f, true);
}

void AMyGameState::EndLevel()
{
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UMyGameInstance* MyGameInstance = Cast<UMyGameInstance>(GameInstance))
		{
			CurrentLevelIndex++;
			MyGameInstance->CurrentLevelIndex = CurrentLevelIndex;
			GetWorldTimerManager().ClearTimer(IncreasePlayTimerHandle);
			GetWorldTimerManager().ClearTimer(HUDUpdateTimerHandle);
		}
		if (CurrentLevelIndex >= MaxLevels)
		{
			OnGameOver();
		}
		if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
		{
			UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]);
		}
		else
		{
			OnGameOver();
		}
	}
}

void AMyGameState::IncreasePlay()
{
	if (UMyGameInstance* MyGameInstance = Cast<UMyGameInstance>(GetGameInstance()))
	{
		MyGameInstance->TotalTime+=0.1f;
	}
}