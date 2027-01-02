

#pragma once

#include "CoreMinimal.h"
#include "ActorBaseRoad.h"
#include "ActorTurretRoad.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(TurretRoadLog, Log, All);

class AActorTurret;

UCLASS()
class MYPROJECT_API AActorTurretRoad : public AActorBaseRoad
{
	GENERATED_BODY()

public:

	AActorTurretRoad();

protected:
	
	virtual void BeginPlay() override;

	virtual void GeneratCells() override;

	virtual void FillSeedArray() override;

public:

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);
	
	AActorTurret* Turret;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Turret BP")
	TSubclassOf <AActorTurret> TurretBP;

	void SpawnTurret();
	void DeleteTurretInRoad();

};
