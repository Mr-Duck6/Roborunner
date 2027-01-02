

#include "ActorCell.h"
#include "DrawDebugHelpers.h"
#include "ActorBaseRoad.h"

DEFINE_LOG_CATEGORY(BaseCellLog);

AActorCell::AActorCell()
{
	bOccupied = false;
	CellID = 0;

}


void AActorCell::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(BaseCellLog, Display, TEXT("BaseCell was spawned"));
	CellCenterLocation = GetActorLocation();
	DrawDebugPoint(GetWorld(), CellCenterLocation + FVector(0, 0, 15), 10.f, FColor::Blue, true, -1);

}

