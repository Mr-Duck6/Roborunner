
#include "OccupiedCell.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY(OccupiedCellLog);

AOccupiedCell::AOccupiedCell()
{

	bOccupied = true;
}

void AOccupiedCell::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(OccupiedCellLog, Display, TEXT("OccupiedCell was spawned"));

	DrawDebugPoint(GetWorld(), CellCenterLocation + FVector(0, 0, 15), 10.f, FColor::Red, true, -1);
	CreateObject();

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
	UE_LOG(OccupiedCellLog, Display, TEXT("OccupiedCell spawning object..."));

	FVector SpawnLocation = CellCenterLocation;
	FRotator SpawnRotation = FRotator::ZeroRotator;

	//Spawn
	AActorBaseObject* Object = GetWorld()->SpawnActor<AActorBaseObject>(AllObjectToSpawn_BP[ChoiceObjectToSpawn()], SpawnLocation, SpawnRotation);

	if (Object)
	{
		SpawnedObject.Add(Object);
	}
}

void AOccupiedCell::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	DeleteCellObjects();
}

void AOccupiedCell::DeleteCellObjects()
{
	for (AActorBaseObject* Object : SpawnedObject)
	{
		if (IsValid(Object))
		{
			Object->Destroy();
		}
	}
	SpawnedObject.Empty();
}