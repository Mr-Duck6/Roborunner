
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActorBaseRoad.h"
#include "PawnPlayer.h"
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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "All BP road for spawn")
		TMap<FName,TSubclassOf<AActorBaseRoad>> AllBPRoads;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawned road")
		TArray<AActorBaseRoad*> SpawnedRoad;

	UPROPERTY(EditAnywhere, Category = "Start spawn threshold")
		int32 StartSpawnThreshold;

	AActorBaseRoad* GetRoadByID(int32 TargetID);

	int32 NextRoadID;
	int32 NextTriggerLocation;
	int32 CurrentPlayerLocation;

	//Pointer for Road chance DA
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Data base for road chance")
		TObjectPtr<URoadChanceDataAsset> RoadChanceDAPtr;

		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Start safe zone (num)")
		int32 StartSafeZone;

private:

	FName ChoiceRoadToSpawn();
	FName ChoicedRoad;

	const int32 InitialQuantityRoad = 50;
	FVector SpawnRoadLocation;

	//Current chance
	TMap<FName, int32> CurrentRoadChance;

	//Counters
	int32 SafeRoadCounter;
	int32 DangerRoadCounter;
	int32 TurretRoadCounter;

	const FVector StepToSpawn = { 100, 0, 0 };

	UPROPERTY()
	TObjectPtr<APawnPlayer> Player;

	int32 FirtsRoadCounter;

};