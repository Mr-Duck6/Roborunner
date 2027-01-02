
#include "ActorBaseRoad.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

DEFINE_LOG_CATEGORY(BaseRoadLog);

AActorBaseRoad::AActorBaseRoad()
{

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	BaseRoadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	BaseRoadMesh->SetupAttachment(RootComponent);

	RoadID = 0;
	YStartSpawnLocation = -1000;
	CellStep = 100;

	FirstEdgeQuantity = 5;
	EndEdgeQuantity = 15;

	CellSeed.Reserve(RoadLenght);
}

void AActorBaseRoad::BeginPlay()
{
	Super::BeginPlay();
	
	UE_LOG(BaseRoadLog, Display, TEXT("BaseRoad was spawned"));
	FillSeedArray();
}

void AActorBaseRoad::GeneratCells()
{
	FVector SpawnRoadLocation = GetActorLocation() + FVector(0, YStartSpawnLocation, 0);

	for (int32 i = 0; i < RoadLenght; i++)
	{
		FRotator SpawnRoadRotation = FRotator::ZeroRotator;

		int32 CellType = CellSeed[i];

		if (!AllCellToSpawn.IsValidIndex(CellType))
		{
			UE_LOG(BaseRoadLog,Error,TEXT("Invalid CellType: %d"), CellType);
			continue;
		}

		AActorCell* NewCell = GetWorld()->SpawnActor<AActorCell>(AllCellToSpawn[CellType],
			SpawnRoadLocation, SpawnRoadRotation);

		if (NewCell)
		{
			SpawnedCell.Add(NewCell);

			NewCell->CellID = i;

		}
		SpawnRoadLocation += FVector(0, CellStep, 0);
	}
}

void AActorBaseRoad::FillSeedArray()
{
	//Decide edge cells
	for (int32 i = 0; i < RoadLenght; i++)
	{
		if (i <= 5 || i >= 15)//Spawn edge cell
		{
			CellSeed.Add(0);
		}
		else//Spawn base cell
		{
			CellSeed.Add(1);
		}
	}

	GeneratCells();
}

void AActorBaseRoad::DeleteCellsInRoad()
{
	for (AActorCell* Cell : SpawnedCell)
	{
		if (IsValid(Cell))
		{
			Cell->Destroy();
		}
	}
	SpawnedCell.Empty();
}




void AActorBaseRoad::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	DeleteCellsInRoad();
}