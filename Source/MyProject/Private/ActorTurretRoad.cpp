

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
	SpawnTurret();

	UE_LOG(TurretRoadLog, Log, TEXT("Turret road was spawned, road ID = %i"), RoadID);
}

void AActorTurretRoad::GeneratCells()
{
	FVector SpawnLocation = GetActorLocation() + FVector(0, StartSpawn, 0);

	for (int i = 0; i < RoadLenght; i++)
	{
		FRotator SpawnRotation = FRotator::ZeroRotator;

		AActorCell* NewCell = GetWorld()->SpawnActor<AActorCell>(CellBP, SpawnLocation, SpawnRotation);

		if (NewCell)
		{
			SpawnedCell.Add(NewCell);

			//DrawDebugPoint(GetWorld(), SpawnLocation + FVector(0, 0, 15), 10.f, FColor::Red, true, -1);

			NewCell->CellID = i;

			//Define edge cell
			int32 MinEdgeCell = 3;
			int32 MaxEdgeCell = 16;

			if (NewCell->CellID <= MinEdgeCell || NewCell->CellID >= MaxEdgeCell)
			{
				NewCell->bEdgeCell = true;
				NewCell->bOccupied = true;
			}

			UE_LOG(BaseRoadLog, Log, TEXT("Created cell in %s"), *SpawnLocation.ToString());
			UE_LOG(BaseRoadLog, Log, TEXT("Cell id = %i"), NewCell->CellID);
		}
		SpawnLocation += FVector(0, CellStep, 0);
	}
	SpawnEdgeObject();
}

void AActorTurretRoad::SpawnTurret()
{
	UE_LOG(TurretRoadLog, Display, TEXT("Function SpawnTurret called"));
	FVector SpawnLocation = GetActorLocation() - FVector(0, 600, 0);
	FRotator SpawnRotation = FRotator::ZeroRotator;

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