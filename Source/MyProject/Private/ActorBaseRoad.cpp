
#include "ActorBaseRoad.h"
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
}


void AActorBaseRoad::BeginPlay()
{
	Super::BeginPlay();

	GeneratCells();
	SpawnEdgeObject();

	UE_LOG(BaseRoadLog, Display, TEXT("BaseRoad was spawned"));
}

void AActorBaseRoad::GeneratCells()
{
	FVector SpawnLocation = GetActorLocation() + FVector(0, StartSpawn, 0);

	for (int i = 0; i < RoadLenght; i++)
	{
		FRotator SpawnRotation = FRotator::ZeroRotator;

		AActorCell* NewCell = GetWorld()->SpawnActor<AActorCell>(CellBP, SpawnLocation, SpawnRotation);

		if (NewCell)
		{
			UE_LOG(BaseRoadLog, Log, TEXT("Created cell in %s"), *SpawnLocation.ToString());
			SpawnedCell.Add(NewCell);
			//DrawDebugPoint(GetWorld(), SpawnLocation + FVector(0, 0, 15), 10.f, FColor::Red, true, -1);
			NewCell->CellID = i;

			//Spawn edge object
			AActorCell* CurretCell = NewCell;
		}
		SpawnLocation += FVector(0, CellStep, 0);
	}
}

void AActorBaseRoad::SpawnEdgeObject()
{
	UE_LOG(BaseRoadLog, Display, TEXT("Function SpawnEdgeObject called"));
	for (AActorCell* Cell : SpawnedCell)
	{
		if (IsValid(Cell))
		{
			if (Cell->bEdgeCell)
			{
				FVector SpawnLocation = Cell->CellCenterLocation;
				FRotator SpawnRotator = FRotator::ZeroRotator;

				int32 SelectObject = FMath::RandRange(0, EdgeObjects.Num() - 1);

				AActorBaseObject* EdgeObject = GetWorld()->SpawnActor<AActorBaseObject>(EdgeObjects[SelectObject], SpawnLocation, SpawnRotator);
				if (EdgeObject)
				{
					UE_LOG(BaseRoadLog, Display, TEXT("Edge object spawn"));
					Cell->bOccupied = true;
					SpawnedEdgeObjects.Add(EdgeObject);
				}
			}
		}
	}
}

void AActorBaseRoad::DeleteEdgeObjects()
{
	UE_LOG(BaseRoadLog, Display, TEXT("Function DeleteEdgeObjects called"));
	for (AActorBaseObject* Object : SpawnedEdgeObjects)
	{
		if (IsValid(Object))
		{
			Object->Destroy();
		}
	}
	SpawnedCell.Empty();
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

	DeleteEdgeObjects();
	DeleteCells();
}
