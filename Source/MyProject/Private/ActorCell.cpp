

#include "ActorCell.h"

AActorCell::AActorCell()
{
 
	PrimaryActorTick.bCanEverTick = false;

	Occupied = false;

}


void AActorCell::BeginPlay()
{
	Super::BeginPlay();
	CellCenterLocation = GetActorLocation();
	
}

