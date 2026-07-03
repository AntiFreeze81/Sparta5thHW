#include "DisappearingFloor.h"
#include "Components/BoxComponent.h"
#include "MyCharacter.h"

ADisappearingFloor::ADisappearingFloor()
{
	PrimaryActorTick.bCanEverTick = false;
	
	BoxComp = CreateDefaultSubobject<UBoxComponent>("BoxComp");
	SetRootComponent(BoxComp);
	
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>("StaticMeshComp");
	StaticMeshComp->SetupAttachment(BoxComp);
	
	const ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Resources/Shapes/Shape_Cube.Shape_Cube"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}
	
	const ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("/Game/Resources/Materials/M_Concrete_Tiles.M_Concrete_Tiles"));
	if (MaterialAsset.Succeeded())
	{
		StaticMeshComp->SetMaterial(0, MaterialAsset.Object);
	}
	
	DisappearingTime = 5.f;
	bIsTriggered = false;
}




void ADisappearingFloor::BeginPlay()
{
	Super::BeginPlay();
	
	if (BoxComp)
	{
		BoxComp->OnComponentBeginOverlap.AddDynamic(this, &ADisappearingFloor::OnOverlapBegin);
	}
}

void ADisappearingFloor::Disappearing()
{
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	
	GetWorldTimerManager().SetTimer(ActionTimer, this, &ADisappearingFloor::Appearing, 3.0f, false);
}

void ADisappearingFloor::Appearing()
{
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
	
	bIsTriggered = false;
}

void ADisappearingFloor::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp, 
	AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, 
	int32 OtherBodyIndex, 
	bool bFromSweep, 
	const FHitResult& SweepResult
	)
{
	if (OtherActor && (OtherActor != this))
	{
		if (!bIsTriggered)
		{
			if (Cast<AMyCharacter>(OtherActor))
			{
				bIsTriggered = true;
				
				GetWorldTimerManager().SetTimer(ActionTimer, this, &ADisappearingFloor::Disappearing, DisappearingTime, false);
			}
		}
	}
}