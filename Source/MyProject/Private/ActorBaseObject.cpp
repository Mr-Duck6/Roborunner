


#include "ActorBaseObject.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Components/SceneComponent.h"

DEFINE_LOG_CATEGORY(BaseObjectLog);

AActorBaseObject::AActorBaseObject()
{
	PrimaryActorTick.bCanEverTick = false;

    Root = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
    SetRootComponent(Root);

    ObjectMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ObjectMesh"));
    ObjectMesh->SetupAttachment(Root);

    XLocation = 0.5f;
    YLocation = 0.5f;
    ZLocation =1.f;

    DrawBoxSize = FVector(XLocation, YLocation, ZLocation);

}

void AActorBaseObject::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(BaseObjectLog, Display, TEXT("Base object was spawned"));
    DrawDebugBox(GetWorld(), GetActorLocation() + FVector(0.f, 0.f, 15.f),
        DrawBoxSize, FQuat::Identity, FColor::Red, false, 5.f, 0, 1.f);

}

