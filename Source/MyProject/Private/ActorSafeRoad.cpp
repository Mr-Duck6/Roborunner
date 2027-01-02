
#include "ActorSafeRoad.h"
#include "Kismet/GameplayStatics.h"
#include "ActorGeneratorMap.h"

DEFINE_LOG_CATEGORY(SafeRoadLog);

AActorSafeRoad::AActorSafeRoad()
{
	PrimaryActorTick.bCanEverTick = false;

    MaxObjectsInRow = 3;

    SpawnedObjectsCounter = 0;
}

void AActorSafeRoad::BeginPlay()
{
	Super::BeginPlay();

    UE_LOG(SafeRoadLog, Log, TEXT("Safe road was spawned, road ID = %i"), RoadID);

    
    FillSeedArray();
}

void AActorSafeRoad::FillSeedArray()
{
    CellSeed.Empty();
    SpawnedObjectsCounter = 0;

    for (int32 i = 0; i < RoadLenght; i++)
    {
        // Edge cells
        if (i <= FirstEdgeQuantity || i >= EndEdgeQuantity)
        {
            CellSeed.Add(0);
            continue;
        }

        int32 Num = 1;

        if (SpawnedObjectsCounter < MaxObjectsInRow)
        {
            Num = FMath::RandRange(1, 2);
        }

        if (Num == 2)
        {
            SpawnedObjectsCounter++;
        }

        CellSeed.Add(Num);
    }

    GeneratCells();
}

