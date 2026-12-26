

#include "ActorBrokenPlatform.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"

AActorBrokenPlatform::AActorBrokenPlatform()
{
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));

	SetRootComponent(Root);
	Mesh->SetupAttachment(Root);
	

	LifeTime = 5.f;
}

void AActorBrokenPlatform::BeginPlay()
{
	Super::BeginPlay();

	CurrentState = EPlatformState::Safe;

}

void AActorBrokenPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


}

void AActorBrokenPlatform::SetPlatformState(EPlatformState NewState)
{
	CurrentState = NewState;
	switch (CurrentState)
	{
	case EPlatformState::Safe:
		
		break;

	case EPlatformState::Breaks:

		break;

	case EPlatformState::Destroyed:

		break;
	}
}



//Сделать отслеживание на платформе относительно позиции
//игрока (дорога, клетка) а не через триггер.
