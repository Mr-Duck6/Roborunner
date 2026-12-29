

#include "ActorCell.h"
#include "ActorBaseRoad.h"

AActorCell::AActorCell()
{
	bOccupied = false;
	bEdgeCell = false;
	CellID = 0;
	bIsPlayerHere = false;
}


void AActorCell::BeginPlay()
{
	Super::BeginPlay();
	CellCenterLocation = GetActorLocation();

}

