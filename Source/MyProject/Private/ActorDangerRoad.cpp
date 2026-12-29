
#include "ActorDangerRoad.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY(DangerRoadLog);

AActorDangerRoad::AActorDangerRoad()
{

	PrimaryActorTick.bCanEverTick = false;

    MinCarsOnRoad = 1;
    MaxCarsOnRoad = 3;

}

void AActorDangerRoad::BeginPlay()
{
    Super::BeginPlay();

    //Set parameters
    ChoiseRoadSpeed();
    RoadDirection = GetRandomDirection();
    CarsOnRoad = GetRandCarNums();
    GetCarsPosition();

    //Spawn car
    for (int32 i = 0;i<CarsOnRoad;i++)
    {
        SpawnCar(i);
    }

}

void AActorDangerRoad::GeneratCells()
{
    FVector SpawnCellLocation = GetActorLocation() + FVector(0, StartSpawn, 0);

    for (int i = 0; i < RoadLenght; i++)
    {
        FRotator SpawnRotation = FRotator::ZeroRotator;

        AActorCell* NewCell = GetWorld()->SpawnActor<AActorCell>(CellBP, SpawnCellLocation, SpawnRotation);

        if (NewCell)
        {
            SpawnedCell.Add(NewCell);

            //DrawDebugPoint(GetWorld(), SpawnCellLocation + FVector(0, 0, 15), 10.f, FColor::Red, true, -1);

            NewCell->CellID = i;

            //Define edge cell
            int32 MinEdgeCell = 2;
            int32 MaxEdgeCell = 18;

            if (NewCell->CellID <= MinEdgeCell || NewCell->CellID >= MaxEdgeCell)
            {
                NewCell->bOccupied = true;
            }

            UE_LOG(BaseRoadLog, Log, TEXT("Created cell in %s"), *SpawnCellLocation.ToString());
            UE_LOG(BaseRoadLog, Log, TEXT("Cell id = %i"), NewCell->CellID);
        }
        SpawnCellLocation += FVector(0, CellStep, 0);
    }
}

//Define road direction
FVector AActorDangerRoad::GetRandomDirection()
{
    UE_LOG(DangerRoadLog, Display, TEXT("Function GetRandomDirection called"));
    FVector Direction =  FMath::RandBool() ? FVector::LeftVector : FVector::RightVector;
    UE_LOG(DangerRoadLog, Display, TEXT("Road direction is: %s"), Direction == FVector::LeftVector ? TEXT("Left") : TEXT("Right"));

    return Direction;
}

//Define road speed
int32 AActorDangerRoad::ChoiseRoadSpeed()
{
    UE_LOG(DangerRoadLog, Log, TEXT("Function ChoiseRoadSpeed called"));
    ERoadSpeedType RandSpeed = static_cast<ERoadSpeedType>(FMath::RandRange(0, 2));

    switch (RandSpeed)
    {
    case ERoadSpeedType::Low:
        RoadSpeed = LowSpeed;
        break;

    case ERoadSpeedType::Medium:
        RoadSpeed = MediumSpeed;
        break;

    case ERoadSpeedType::High:
        RoadSpeed = HighSpeed;
        break;

    default:
        RoadSpeed = LowSpeed;
        break;
    }
    UE_LOG(DangerRoadLog, Log, TEXT("RoadSpeed: %i, Road ID: %i"), RoadSpeed, RoadID);
    return RoadSpeed;
}

//Define model to spawn
int32 AActorDangerRoad::ChoiseCarToSpawn()
{
    UE_LOG(DangerRoadLog, Log, TEXT("Function ChoiseCarToSpawn called"));
    int32 RandCar = FMath::RandRange(0, AllBPCar.Num() - 1);

    if (AllBPCar.IsValidIndex(RandCar))
    {
        auto CurrentCar = AllBPCar[RandCar];

        if (CurrentCar != nullptr)
        {
            return ChoisedCar = RandCar;
        }
    }
    return -1;
}

//Define number cars on road
int32 AActorDangerRoad::GetRandCarNums()
{
    UE_LOG(DangerRoadLog, Display, TEXT("Function GetRandCarNums called"));
    int32 CarNum = FMath::RandRange(MinCarsOnRoad, MaxCarsOnRoad);
    UE_LOG(DangerRoadLog, Log, TEXT("Cars on road: %i, Road ID: %i"), CarNum, RoadID);
    return CarNum;
}

//Define car spawn position on road
void AActorDangerRoad::GetCarsPosition()
{
    const TArray<int32> ReadyMadePositions = { -650, -750, -950, -1500 };

    CarPosition.Empty();

    TArray<int32> AvailablePositions = ReadyMadePositions;

    //Set random position
    for (int32 i = AvailablePositions.Num() - 1; i > 0; --i)
    {
        const int32 RandomIndex = FMath::RandRange(0, i);
        AvailablePositions.Swap(i, RandomIndex);
    }

        const int32 NumberOfCars = FMath::Min(CarsOnRoad, AvailablePositions.Num());

    for (int32 i = 0; i < NumberOfCars; ++i)
    {
        CarPosition.Add(AvailablePositions[i]);
    }
}

void AActorDangerRoad::SpawnCar(int32 IndexPosition)
{
    UE_LOG(DangerRoadLog, Log, TEXT("Function SpawnCar called"));

    FRotator SpawnRotator;

    //Define car direction
    if (RoadDirection == FVector::RightVector)
    {
        SpawnRotator = FRotator::ZeroRotator;
        SpawnLocation = GetActorLocation() + FVector(0,CarPosition[IndexPosition],50);
    }
    else
    {
        SpawnRotator = FRotator(0.f, 180.f, 0.f);
        SpawnLocation = GetActorLocation() + FVector(0, CarPosition[IndexPosition] * -1, 50);
    }

    int32 RandCarIndex = ChoiseCarToSpawn();

    if (RandCarIndex != -1 && AllBPCar.IsValidIndex(RandCarIndex))
    {
        AActorBaseCar* NewCar = GetWorld()->SpawnActor<AActorBaseCar>(AllBPCar[RandCarIndex], SpawnLocation, SpawnRotator);
            if (NewCar)
            {  
                NewCar->StartLocation = SpawnLocation;
                NewCar->CarSpeed = RoadSpeed;
                NewCar->CarMoveDirection = RoadDirection;
                NewCar->EndY = GetActorLocation().Y + (RoadDirection.Y * 1400.f);

                SpawnedCar.Add(NewCar);
                UE_LOG(DangerRoadLog, Log, TEXT("Spawn car on road: %i"), RoadID);
            }
    }
}

//Delete all cars on the road
void AActorDangerRoad::DeleteCar()
{
     UE_LOG(DangerRoadLog, Log, TEXT("Function DeleteCar called"));
     for (AActorBaseCar* Car : SpawnedCar)
     {
         if (IsValid(Car))
         {
             Car->Destroy();
         }
     }
     SpawnedCar.Empty();
     UE_LOG(DangerRoadLog, Log, TEXT("Deleted all cars on road: %i"), RoadID);
}

void AActorDangerRoad::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);

    DeleteCar();
}