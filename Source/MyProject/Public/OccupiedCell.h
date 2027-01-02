
#pragma once

#include "CoreMinimal.h"
#include "ActorCell.h"
#include "ActorBaseObject.h"
#include "OccupiedCell.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(OccupiedCellLog, Log, All);

UCLASS()
class MYPROJECT_API AOccupiedCell : public AActorCell
{
	GENERATED_BODY()

public:
	AOccupiedCell();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Objets to sapwn")
	TArray<TSubclassOf<AActorBaseObject>> AllObjectToSpawn_BP;

protected:

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:

	int32 ChoiceObjectToSpawn();
	void CreateObject();
	void DeleteCellObjects();
	TArray<AActorBaseObject*> SpawnedObject;
	
};