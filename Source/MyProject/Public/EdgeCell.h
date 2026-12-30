
#pragma once

#include "CoreMinimal.h"
#include "ActorCell.h"
#include "ActorBaseObject.h"
#include "EdgeCell.generated.h"


UCLASS()
class MYPROJECT_API AEdgeCell : public AActorCell
{
	GENERATED_BODY()

public:
	AEdgeCell();

	TObjectPtr<const AActorBaseObject> ObjectPtr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Object to spawn")
	TArray<TSubclassOf<AActorBaseObject>> BP_AllObjects;

protected:

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

private:

	void SpawnObject();
	void DeleteObject();

	TArray<AActorBaseObject*> SpawnedObjects;
	
};
