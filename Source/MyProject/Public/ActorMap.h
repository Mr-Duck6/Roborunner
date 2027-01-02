
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActorMap.generated.h"

UCLASS()
class MYPROJECT_API AActorMap : public AActor
{
	GENERATED_BODY()
	
public:	

	AActorMap();

protected:

	virtual void BeginPlay() override;

public:	

	virtual void Tick(float DeltaTime) override;

};
