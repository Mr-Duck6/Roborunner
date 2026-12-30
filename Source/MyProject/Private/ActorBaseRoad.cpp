
#include "ActorBaseRoad.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

DEFINE_LOG_CATEGORY(BaseRoadLog);

AActorBaseRoad::AActorBaseRoad()
{

	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	BaseRoadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	BaseRoadMesh->SetupAttachment(RootComponent);

	RoadID = 0;
	StartSpawn = -1000;
	CellStep = 100;

	FirstEdgeQuantity = 5;
	EndEdgeQuantity = 15;

	RoadBaseSeed.Reserve(RoadLenght);
}

void AActorBaseRoad::BeginPlay()
{
	Super::BeginPlay();
	
	FillSeedArray();
	GeneratCells();

	UE_LOG(BaseRoadLog, Display, TEXT("BaseRoad was spawned"));
}

void AActorBaseRoad::GeneratCells()
{
	FVector SpawnLocation = GetActorLocation() + FVector(0, StartSpawn, 0);

	for (int i = 0; i < RoadLenght; i++)
	{
		FRotator SpawnRotation = FRotator::ZeroRotator;

		AActorCell* NewCell = GetWorld()->SpawnActor<AActorCell>(AllCellToSpawn[RoadBaseSeed[i]], SpawnLocation, SpawnRotation);

		if (NewCell)
		{
			SpawnedCell.Add(NewCell);
			//DrawDebugPoint(GetWorld(), SpawnLocation + FVector(0, 0, 15), 10.f, FColor::Red, true, -1);

			NewCell->CellID = i;

		}
		SpawnLocation += FVector(0, CellStep, 0);
	}
}

void AActorBaseRoad::FillSeedArray()
{
	//Declide edges cell
	// 0 - edge cell, 1 - base cell
	for (int32 i = 0; i >= RoadLenght - 1; i++)
	{
		if (i <= 5 || i >= 15)
		{
			RoadBaseSeed.Add(0);
		}
		else
		{
			RoadBaseSeed.Add(1);
		}
	}
}

void AActorBaseRoad::DeleteCells()
{
	for (AActorCell* Cell : SpawnedCell)
	{
		if (IsValid(Cell))
		{
			//UE_LOG(RoadLog, Display, TEXT("Cell: %s has been destroyed"), *Cell->GetName());

			Cell->Destroy();
		}
	}
	SpawnedCell.Empty();
}




void AActorBaseRoad::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	DeleteCells();
}