
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActorBaseRoad.h"
#include "PawnPlayer.h"
#include "ActorBaseObject.h"
#include "RoadChanceDataAsset.h"
#include "ActorGeneratorMap.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(GeneratorMapLog, Log, All);

UCLASS()
class MYPROJECT_API AActorGeneratorMap : public AActor
{
	GENERATED_BODY()
	
public:	

	AActorGeneratorMap();

protected:

	virtual void BeginPlay() override;

public:	

	virtual void Tick(float DeltaTime) override;
	void PlayerProgression();

	FName ChoicedRoadName;

	void SpawnRoad();
	void DeleteRoad();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
		TMap<FName,TSubclassOf<AActorBaseRoad>> AllBPRoads;

	TSoftClassPtr<AActorBaseRoad> BaseRoad;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawning")
		TArray<AActorBaseRoad*> SpawnedRoad;

	UPROPERTY(EditAnywhere, Category = "Map Generation")
		int32 StartSpawnThreshold = 15;

	AActorBaseRoad* GetRoadByID(int32 TargetID);
	int32 NextRoadID;
	int32 NextTriggerLocation = 15;
	int32 CurrentPlayerLocation;
	
	//First road
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
		TSubclassOf<AActorBaseRoad> FirstRoadBP;

	//Pointer for Road chance DA
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
		TObjectPtr<URoadChanceDataAsset> RoadChanceDAPtr;

private:
	FName ChoiceRoadToSpawn();
	FName ChoicedRoad;
	const int32 InitialQuantityRoad = 30;
	FVector SpawnRoadLocation;

	//Current chance
	TMap<FName, int32> CurrentRoadChance;

	//Limits
	int32 SafeRoadLimit;
	int32 DangerRoadLimit;
	int32 TurretRoadLimit;

	//Counters
	int32 SafeRoadCounter;
	int32 DangerRoadCounter;
	int32 TurretRoadCounter;


	//First road
	int32 FirstRoadsCounter;
	const int32 FirstRoads = 5;
	void SpawnFirstRoad();

	const FVector StepToSpawn = { 100, 0, 0 };


};