

#pragma once

#include "CoreMinimal.h"
#include "ActorBaseRoad.h"
#include "ActorBrokenPlatform.h"
#include "ActorBrokenRoad.generated.h"


UCLASS()
class MYPROJECT_API AActorBrokenRoad : public AActorBaseRoad
{
	GENERATED_BODY()

public:
	AActorBrokenRoad();

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite)
	TSubclassOf<AActorBrokenPlatform> BrokenPlatformBP;


private:
	TArray<AActorBrokenPlatform> Platforms;
	void ChoisePlatformNums(int32 Max, int32 Min);

	int32 PlatformNums;

	void CreatePlatforms(int32 Num);

	int32 MinPlatform = 6;
	int32 MaxPlatform = 8;


	
};
