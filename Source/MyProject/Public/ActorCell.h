
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActorCell.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(BaseCellLog, Log, All);

class AAcotrBaseRoad;

UCLASS()
class MYPROJECT_API AActorCell : public AActor
{
	GENERATED_BODY()
	
public:	
	AActorCell();

	bool bOccupied;

	FVector CellCenterLocation;
	int32 CellID;


protected:

	virtual void BeginPlay() override;

};
