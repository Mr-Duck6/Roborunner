

#include "ActorCell.h"
#include "DrawDebugHelpers.h"
#include "ActorBaseRoad.h"

AActorCell::AActorCell()
{
	bOccupied = false;
	CellID = 0;

}


void AActorCell::BeginPlay()
{
	Super::BeginPlay();
	CellCenterLocation = GetActorLocation();
	DrawDebugPoint(GetWorld(), CellCenterLocation + FVector(0, 0, 15), 10.f, FColor::Blue, true, -1);

}

