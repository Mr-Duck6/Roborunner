
#pragma once

#include "CoreMinimal.h"
#include "ActorCell.h"
#include "ActorBaseObject.h"
#include "OccupiedCell.generated.h"

UCLASS()
class MYPROJECT_API AOccupiedCell : public AActorCell
{
	GENERATED_BODY()

public:
	AOccupiedCell();

	TObjectPtr<const AActorBaseObject> ObjectPtr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Objet to sapwn")
	TArray<TSubclassOf<AActorBaseObject>> AllObjectToSpawn_BP;

protected:

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:

	int32 ChoiceObjectToSpawn();
	void CreateObject();
	void DeleteAllObjects();
	TArray<AActorBaseObject*> SpawnedObjects;
	
};
