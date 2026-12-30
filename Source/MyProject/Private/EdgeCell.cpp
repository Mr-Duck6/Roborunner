

#include "EdgeCell.h"
#include "ActorBaseObject.h"
#include "Kismet/GameplayStatics.h"
#include "ActorSafeRoad.h"

AEdgeCell::AEdgeCell()
{
	bOccupied = true;

	ObjectPtr = nullptr;
}

void AEdgeCell::BeginPlay()
{
	Super::BeginPlay();

	SpawnObject();
}

void AEdgeCell::SpawnObject()
{
	FVector SpawnLocation = CellCenterLocation;
	FRotator SpawnRotator = FRotator::ZeroRotator;

	int32 ObjectToSpawn = FMath::RandRange(0, BP_AllObjects.Num() - 1);

	AActorBaseObject* Object = GetWorld()->SpawnActor<AActorBaseObject>(BP_AllObjects[ObjectToSpawn], SpawnLocation, SpawnRotator);

	if (Object)
	{
		SpawnedObjects.Add(Object);
	}
}

void AEdgeCell::DeleteObject()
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

void AEdgeCell::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	DeleteObject();

}