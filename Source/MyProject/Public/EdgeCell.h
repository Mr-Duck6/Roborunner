
#pragma once

#include "CoreMinimal.h"
#include "ActorCell.h"
#include "ActorBaseObject.h"
#include "EdgeCell.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(EdgeCellLog, Log, All);

UCLASS()
class MYPROJECT_API AEdgeCell : public AActorCell
{
	GENERATED_BODY()

public:
	AEdgeCell();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Objects to spawn")
	TArray<TSubclassOf<AActorBaseObject>> BP_AllObjects;


protected:

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);


private:

	TArray<AActorBaseObject*> SpawnedObjects;
	void SpawnObject();
	void DeleteObject();
	
};
