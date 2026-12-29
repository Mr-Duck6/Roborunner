
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActorCell.h"
#include "RoadTypes.h"
#include "ActorBaseObject.h"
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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
		TSubclassOf<AActorCell> CellBP;

	TArray<AActorCell*> SpawnedCell;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Road parametrs")
		int32 RoadID;


	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Edage objects")
	TArray<TSubclassOf<AActorBaseObject>> AllBPEdgeObjects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road parametrs")
	ERoadType RoadType = ERoadType::BaseRoad;

protected:

	int32 CellStep;
	int32 StartSpawn;

	const int32 RoadLenght = 20;

	virtual void GeneratCells();
	void DeleteCells();
	
	void SpawnEdgeObject();
	void DeleteEdgeObjects();

private:

	TArray<AActorBaseObject*> SpawnedEdgeObjects;
};