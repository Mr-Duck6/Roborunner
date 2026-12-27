
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActorCell.generated.h"

UCLASS()
class MYPROJECT_API AActorCell : public AActor
{
	GENERATED_BODY()
	
public:	
	AActorCell();

protected:

	virtual void BeginPlay() override;

public:	

	bool bOccupied;
	bool bIsPlayerHere;
	bool bEdgeCell;
	FVector CellCenterLocation;

	int32 CellID;
	int32 CellRoadID;

};
