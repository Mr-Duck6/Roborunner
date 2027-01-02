

#include "MovmentManagerComponent.h"

UMovmentManagerComponent::UMovmentManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}


void UMovmentManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	
}


void UMovmentManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

