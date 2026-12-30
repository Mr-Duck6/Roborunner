

#include "ActorTurretRoad.h"
#include "ActorTurret.h"

DEFINE_LOG_CATEGORY(TurretRoadLog);

AActorTurretRoad::AActorTurretRoad()
{
	PrimaryActorTick.bCanEverTick = false;

}

void AActorTurretRoad::BeginPlay()
{
	Super::BeginPlay();
	GeneratCells();
	FillSeedArray();

	UE_LOG(TurretRoadLog, Log, TEXT("Turret road was spawned, road ID = %i"), RoadID);
}

void AActorTurretRoad::GeneratCells()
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
	SpawnTurret();
}

void AActorTurretRoad::FillSeedArray()
{
	//Declide edges cell
	// 0 - edge cell, 1 - base cell
	for (int32 i = 0; i >= RoadLenght - 1; i++)
	{
		if (i <= 4 || i >= 15)
		{
			RoadBaseSeed.Add(0);
		}
		else
		{
			RoadBaseSeed.Add(1);
		}
	}
}

void AActorTurretRoad::SpawnTurret()
{
	UE_LOG(TurretRoadLog, Display, TEXT("Function SpawnTurret called"));
	FVector SpawnLocation = SpawnedCell[4]->CellCenterLocation;
	FRotator SpawnRotation = FRotator::ZeroRotator;
	SpawnedCell[4]->bOccupied = true;

	Turret = GetWorld()->SpawnActor<AActorTurret>(TurretBP,SpawnLocation,SpawnRotation);
}

void AActorTurretRoad::DeleteTurret()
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
	DeleteTurret();
}