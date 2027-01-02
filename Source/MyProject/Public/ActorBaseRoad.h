
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActorCell.h"
#include "RoadTypes.h"
#include "ActorBaseRoad.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(BaseRoadLog, Log, All);

UCLASS()
class MYPROJECT_API AActorBaseRoad : public AActor
{
	GENERATED_BODY()
	
public:	

	AActorBaseRoad();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
		class USceneComponent* Root;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
		class UStaticMeshComponent* BaseRoadMesh;

protected:

	virtual void BeginPlay() override;

public:	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cell to spawn")
	TArray<TSubclassOf<AActorCell>> AllCellToSpawn;

	TArray<AActorCell*> SpawnedCell;
	
		int32 RoadID;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road parametrs")
	ERoadType RoadType = ERoadType::BaseRoad;

protected:

	int32 YStartSpawnLocation;
	int32 CellStep;

	int32 FirstEdgeQuantity;
	int32 EndEdgeQuantity;

	const int32 RoadLenght = 20;

	TArray<int32> CellSeed;

	virtual void FillSeedArray();
	virtual void GeneratCells();
	void DeleteCellsInRoad();
};