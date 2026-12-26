

#pragma once

#include "CoreMinimal.h"
#include "ActorBaseObject.h"
#include "ActorBrokenPlatform.generated.h"

class UStaticMeshComponent;
class USceneComponent;

UENUM(BlueprintType)
enum class EPlatformState :uint8
{
	Safe,
	Breaks,
	Destroyed
};

UCLASS()
class MYPROJECT_API AActorBrokenPlatform : public AActorBaseObject
{
	GENERATED_BODY()
	
public:
	AActorBrokenPlatform();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Model")
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scene")
	USceneComponent* Scene;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:

	void SetPlatformState(EPlatformState NewState);
	EPlatformState CurrentState;
	FTimerHandle PlatformHandle;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Life time")
	float LifeTime;
};
