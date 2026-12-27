

#include "ActorTurretRoad.h"
#include "ActorTurret.h"

DEFINE_LOG_CATEGORY(TurretRoadLog);

AActorTurretRoad::AActorTurretRoad()
{
	PrimaryActorTick.bCanEverTick = false;

}

void AActorTurretRoad::BeginPlay()
{
	Super::BeginPlay();
	SpawnTurret();

	UE_LOG(TurretRoadLog, Log, TEXT("Turret road was spawned, road ID = %i"), RoadID);
}

void AActorTurretRoad::SpawnTurret()
{
	UE_LOG(TurretRoadLog, Display, TEXT("Function SpawnTurret called"));
	FVector SpawnLocation = GetActorLocation() - FVector(0, 600, 0);
	FRotator SpawnRotation = FRotator::ZeroRotator;

	Turret = GetWorld()->SpawnActor<AActorTurret>(TurretBP,SpawnLocation,SpawnRotation);
}

void AActorTurretRoad::DeleteTurret()
{
	UE_LOG(TurretRoadLog, Display, TEXT("Function DeleteTurret called"));
	if (IsValid(Turret))
	{
		Turret->Destroy();
		Turret = nullptr;
	}
}

void AActorTurretRoad::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	DeleteTurret();
}