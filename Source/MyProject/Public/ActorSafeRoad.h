
#pragma once

#include "CoreMinimal.h"
#include "ActorBaseRoad.h"
#include "ActorBaseObject.h"

#include "ActorSafeRoad.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(SafeRoadLog, Log, All);

class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class MYPROJECT_API AActorSafeRoad : public AActorBaseRoad
{
	GENERATED_BODY()

public:

	AActorSafeRoad();

protected:

	virtual void BeginPlay() override;

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object to spawn")
	TArray<TSubclassOf<AActorBaseObject>> AllObject_BP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	int32 MaxObjectsInRow;

	virtual void FillSeedArray() override;


private:

	int32 SpawnedObjectsCounter;

};