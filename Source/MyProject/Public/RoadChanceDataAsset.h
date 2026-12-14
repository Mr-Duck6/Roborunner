
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RoadChanceDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FRoadSpawnChance
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 BasicSpawnChance = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 MaxSpawnChance = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 IncreaceValue = 0;
};

UCLASS()
class MYPROJECT_API URoadChanceDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TMap<FName,FRoadSpawnChance> AllRoadChanceStruct;

};