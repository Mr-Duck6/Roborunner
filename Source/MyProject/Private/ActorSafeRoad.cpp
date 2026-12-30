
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
    GeneratCells();
}

void AActorSafeRoad::FillSeedArray()
{
    //Declide edges cell
    // 0 - edge cell, 1 - base cell, 2 - occupied
    for (int32 i = 0; i >= RoadLenght - 1; i++)
    {
        int32 Num;

        //First cell
        if (i <= 5 || i >= 15)
        {
            RoadBaseSeed.Add(0);
        }
        else
        {
            //Limit
            if (SpawnedObjectsCounter >= MaxObjectsInRow)
            {
                Num = 1;
                RoadBaseSeed.Add(1);
            }

            Num = FMath::RandRange(1, 2);

            //Spawn occupied cell = increase counter
            if (Num == 1)
            {
                RoadBaseSeed.Add(1);
            }

            if (Num == 2)
            {
                SpawnedObjectsCounter++;
                RoadBaseSeed.Add(2);
            }
        }
    }
}

