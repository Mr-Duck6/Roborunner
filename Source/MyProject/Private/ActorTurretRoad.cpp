

#include "ActorTurretRoad.h"
#include "ActorTurret.h"

DEFINE_LOG_CATEGORY(TurretRoadLog);

AActorTurretRoad::AActorTurretRoad()
{

}

void AActorTurretRoad::BeginPlay()
{
	Super::BeginPlay();

	FillSeedArray();

	UE_LOG(TurretRoadLog, Log, TEXT("Turret road was spawned, road ID = %i"), RoadID);
}

void AActorTurretRoad::GeneratCells()
{
	FVector SpawnLocation = GetActorLocation() + FVector(0, YStartSpawnLocation, 0);

	for (int32 i = 0; i < RoadLenght; i++)
	{
		if (!CellSeed.IsValidIndex(i))
		{
			UE_LOG(TurretRoadLog, Error,TEXT("Invalid RoadBaseSeed index: %d"), i);
			continue;
		}

		int32 CellType = CellSeed[i];

		if (!AllCellToSpawn.IsValidIndex(CellType))
		{
			UE_LOG(TurretRoadLog, Error,TEXT("Invalid AllCellToSpawn index: %d"), CellType);
			continue;
		}

		AActorCell* NewCell = GetWorld()->SpawnActor<AActorCell>(AllCellToSpawn[CellType],
			SpawnLocation,FRotator::ZeroRotator);

		if (IsValid(NewCell))
		{
			SpawnedCell.Add(NewCell);
			NewCell->CellID = i;
		}

		SpawnLocation += FVector(0, CellStep, 0);
	}

	SpawnTurret();
}

void AActorTurretRoad::FillSeedArray()
{
	CellSeed.Empty();

	for (int32 i = 0; i < RoadLenght; i++)
	{
		if (i <= 3 || i >= 16)
		{
			CellSeed.Add(0);
		}
		else
		{
			CellSeed.Add(1);
		}
	}

	GeneratCells();
}

void AActorTurretRoad::SpawnTurret()
{
	UE_LOG(TurretRoadLog, Display,
		TEXT("Function SpawnTurret called"));

	if (!SpawnedCell.IsValidIndex(4))
	{
		UE_LOG(TurretRoadLog, Error,TEXT("Cannot spawn turret: cell index 4 is invalid"));
		return;
	}

	if (!IsValid(TurretBP))
	{
		UE_LOG(TurretRoadLog, Error,TEXT("TurretBP is not assigned"));
		return;
	}

	FVector SpawnLocation = SpawnedCell[4]->CellCenterLocation;

	SpawnedCell[4]->bOccupied = true;

	Turret = GetWorld()->SpawnActor<AActorTurret>(TurretBP,SpawnLocation,
		FRotator::ZeroRotator);
}

void AActorTurretRoad::DeleteTurretInRoad()
{
	UE_LOG(TurretRoadLog, Display, TEXT("Function DeleteTurret called"));
	if (IsValid(Turret))
	{
		Turret->Destroy();
		Turret = nullptr;
	}
}

void AActorTurretRoad::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	DeleteTurretInRoad();
}