
#include "ActorSafeRoad.h"
#include "Kismet/GameplayStatics.h"
#include "ActorGeneratorMap.h"

DEFINE_LOG_CATEGORY(SafeRoadLog);

AActorSafeRoad::AActorSafeRoad()
{
	PrimaryActorTick.bCanEverTick = false;

	SpawnedObjectsCounter = 0;
}

void AActorSafeRoad::BeginPlay()
{
	Super::BeginPlay();

    UE_LOG(SafeRoadLog, Log, TEXT("Safe road was spawned, road ID = %i"), RoadID);
	SpawnObject();

}

//Spawn objects on road
void AActorSafeRoad::SpawnObject()
{
    int32 LocalSpawnedCounter = 0;

    for (int32 i = 0; i < SpawnedCell.Num(); i++)
    {
        //Edge cell
        if (SpawnedCell[i]->bEdgeCell)
        {
            return;
        }

        //Is Limit achieved?
        if (LocalSpawnedCounter >= MaxObjectsInRow)
        {
            return;
        }

        bool bCreateObject = FMath::RandBool();

        //Spawn object
        if (bCreateObject && IsValid(SpawnedCell[i]))
        {

            int32 SelectedIndex = ChoiceObjectToSpawn();

            if (AllBPObject.IsValidIndex(SelectedIndex) && AllBPObject[SelectedIndex])
            {
                FVector SpawnLocation = SpawnedCell[i]->CellCenterLocation;
                FRotator SpawnRotation = FRotator::ZeroRotator;

                AActorBaseObject* NewObject = GetWorld()->SpawnActor<AActorBaseObject>(
                    AllBPObject[SelectedIndex], SpawnLocation, SpawnRotation);

                if (NewObject)
                {
                    SpawnedObjects.Add(NewObject);
                    SpawnedCell[i]->bOccupied = true;
                    LocalSpawnedCounter++;
                }
            }
        }
    }
}

void AActorSafeRoad::DeleteObjects()
{
    for (AActorBaseObject* Obj : SpawnedObjects)
    {
        if (IsValid(Obj))
        {
            UE_LOG(SafeRoadLog, Log, TEXT("Delete object: %s,"), *Obj->GetName());
            Obj->Destroy();
        }
    }
    SpawnedObjects.Empty();
}

//Choise object to spawn
int32 AActorSafeRoad::ChoiceObjectToSpawn()
{
    if (AllBPObject.Num() == 0)
    {
        return INDEX_NONE;
    }

	ChoicedObject = FMath::RandRange(0, AllBPObject.Num() - 1);
	UE_LOG(SafeRoadLog, Log, TEXT("Choice object: %s"), *AllBPObject[ChoicedObject]->GetName());
	return ChoicedObject;
}

void AActorSafeRoad::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	DeleteObjects();

}