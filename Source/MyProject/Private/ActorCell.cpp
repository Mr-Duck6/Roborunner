

#include "ActorCell.h"
#include "ActorBaseRoad.h"

AActorCell::AActorCell()
{
	Occupied = false;
	CellID = 0;
	IsPlayerHere = false;

}


void AActorCell::BeginPlay()
{
	Super::BeginPlay();
	CellCenterLocation = GetActorLocation();

}

