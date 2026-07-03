#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyGoal.generated.h"

class UBoxComponent;

UCLASS()
class MY3RDHW_API AMyGoal : public AActor
{
	GENERATED_BODY()

public:
	AMyGoal();

protected:
	virtual void BeginPlay() override;
	
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* BoxComp;
	
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
};
