#include "MyGoal.h"
#include "MyCharacter.h"
#include "MyGameState.h"
#include "Components/BoxComponent.h"
#include "GameFramework/GameState.h"

AMyGoal::AMyGoal()
{
	PrimaryActorTick.bCanEverTick = false;
	
	BoxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComp"));
	SetRootComponent(BoxComp);
}


void AMyGoal::BeginPlay()
{
	Super::BeginPlay();
}

void AMyGoal::NotifyActorBeginOverlap(AActor* OtherActor){
	Super::NotifyActorBeginOverlap(OtherActor);
	
	if (OtherActor && OtherActor != this)
	{
		if (AMyCharacter* MyCharacter = Cast<AMyCharacter>(OtherActor))
		{
			if (AMyGameState* MyGameState = Cast<AMyGameState>(GetWorld()->GetGameState()))
			{
				MyGameState->EndLevel();
			}
		}
	}
}
