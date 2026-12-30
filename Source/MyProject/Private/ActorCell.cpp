

#include "ActorCell.h"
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

}

