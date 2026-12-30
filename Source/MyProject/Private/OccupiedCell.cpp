
#include "OccupiedCell.h"
#include "Kismet/GameplayStatics.h"

AOccupiedCell::AOccupiedCell()
{

	bOccupied = true;

	ObjectPtr = nullptr;
}

void AOccupiedCell::BeginPlay()
{
	Super::BeginPlay();

	CreateObject();

}

void AOccupiedCell::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	DeleteAllObjects();
}

int32 AOccupiedCell::ChoiceObjectToSpawn()
{
	//Chances
	int32 FenceChance = 60;
	int32 Box1Chance =  25;
	int32 Box2Chance = 25;

	int32 ChanceSum = FenceChance + Box1Chance + Box2Chance;

	int32 Chance = FMath::RandRange(0, ChanceSum);

	//Define object to spawn
	if (Chance <= FenceChance)
	{
		return 0;
	}
	else if (Chance <= FenceChance + Box1Chance)
	{
		return 1;
	}
	else if (Chance <= FenceChance + Box1Chance + Box2Chance)
	{
		return 2;
	}

	return 0;
}

void AOccupiedCell::CreateObject()
{
	FVector SpawnLocation = CellCenterLocation;
	FRotator SpawnRotation = FRotator::ZeroRotator;

	//Spawn
	AActorBaseObject* Object = GetWorld()->SpawnActor<AActorBaseObject>(AllObjectToSpawn_BP[ChoiceObjectToSpawn()], SpawnLocation, SpawnRotation);

	if (Object)
	{
		SpawnedObjects.Add(Object);
	}
}

void  AOccupiedCell::DeleteAllObjects()
{
	for (AActorBaseObject* Object : SpawnedObjects)
	{
		if (IsValid(Object))
		{
			Object->Destroy();
		}
	}
	SpawnedObjects.Empty();
}

