

#include "ActorCell.h"
#include "ActorBaseRoad.h"

AActorCell::AActorCell()
{
	bOccupied = false;
	CellID = 0;
	bIsPlayerHere = false;
	bEdgeCell = false;
}


void AActorCell::BeginPlay()
{
	Super::BeginPlay();
	CellCenterLocation = GetActorLocation();

}

