

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActorBaseObject.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(BaseObjectLog, Log, All);

class UStaticMeshComponent;
class USceneComponent;

UCLASS()
class MYPROJECT_API AActorBaseObject : public AActor
{
	GENERATED_BODY()
	
public:	
	AActorBaseObject();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	UStaticMeshComponent *ObjectMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	USceneComponent* Root;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drawed box sizes")
	float XLocation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drawed box sizes")
	float YLocation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drawed box sizes")
	float ZLocation;

protected:

	virtual void BeginPlay() override;

	FVector DrawBoxSize;

};
