

#include "EdgeCell.h"
#include "ActorBaseObject.h"
#include "Kismet/GameplayStatics.h"
#include "ActorSafeRoad.h"

AEdgeCell::AEdgeCell()
{
	bOccupied = true;

}

void AEdgeCell::BeginPlay()
{
	Super::BeginPlay();

	SpawnObject();

	DrawDebugPoint(GetWorld(), CellCenterLocation + FVector(0, 0, 15), 10.f, FColor::Red, true, -1);

}

void AEdgeCell::SpawnObject()
{
	FVector SpawnLocation = CellCenterLocation;
	FRotator SpawnRotator = FRotator::ZeroRotator;

	int32 ObjectToSpawn = FMath::RandRange(0, BP_AllObjects.Num() - 1);

	if (!BP_AllObjects[ObjectToSpawn])
	{
		return;
	}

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