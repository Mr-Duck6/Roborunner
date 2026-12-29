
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
}

void AActorBaseRoad::BeginPlay()
{
	Super::BeginPlay();

	GeneratCells();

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
			SpawnedCell.Add(NewCell);

			//DrawDebugPoint(GetWorld(), SpawnLocation + FVector(0, 0, 15), 10.f, FColor::Red, true, -1);

			NewCell->CellID = i;

			//Define edge cell
			int32 MinEdgeCell = 4;
			int32 MaxEdgeCell = 15;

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

void AActorBaseRoad::SpawnEdgeObject()
{

	UE_LOG(BaseRoadLog, Display, TEXT("Function SpawnEdgeObject called"));
	for (AActorCell* Cell : SpawnedCell)
	{
		//Difine object
		int32 RandObject = FMath::RandRange(0, AllBPEdgeObjects.Num() - 1);

		if (Cell->bEdgeCell)
		{
			FVector SpawnLocation = Cell->CellCenterLocation;
			FRotator SpawnRotation = FRotator::ZeroRotator;

			AActorBaseObject* EdgeObject = GetWorld()->SpawnActor<AActorBaseObject>(AllBPEdgeObjects[RandObject],SpawnLocation,SpawnRotation);
			if (IsValid(EdgeObject))
			{
				SpawnedEdgeObjects.Add(EdgeObject);
			}
		}
	}
}

//Delete edge objects on road
void AActorBaseRoad::DeleteEdgeObjects()
{
	for (AActorBaseObject* Object : SpawnedEdgeObjects)
	{
		if (IsValid(Object))
		{
			Object->Destroy();
		}
	}
	SpawnedEdgeObjects.Empty();
}


void AActorBaseRoad::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	DeleteCells();
	DeleteEdgeObjects();
}