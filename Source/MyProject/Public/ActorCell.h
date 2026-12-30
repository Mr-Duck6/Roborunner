
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActorBaseRoad.h"
#include "ActorCell.generated.h"

UCLASS()
class MYPROJECT_API AActorCell : public AActor
{
	GENERATED_BODY()
	
public:	
	AActorCell();

	bool bOccupied;

	FVector CellCenterLocation;
	int32 CellID;

	UPROPERTY()
	TObjectPtr<const AActorBaseRoad> RoadPtr;

protected:

	virtual void BeginPlay() override;

};
