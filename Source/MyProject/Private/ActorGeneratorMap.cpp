
#include "ActorGeneratorMap.h"
#include "ActorSafeRoad.h"
#include "RoadChanceDataAsset.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY(GeneratorMapLog);

AActorGeneratorMap::AActorGeneratorMap()
{
	PrimaryActorTick.bCanEverTick = true;

	SpawnRoadLocation = GetActorLocation();

	NextRoadID = 0;

	ChoicedRoadName = "SafeRoad";

	StartSpawnThreshold = 2;
	NextTriggerLocation = StartSpawnThreshold;

	//Limits
	SafeRoadLimit = 3;
	DangerRoadLimit = 4;
	TurretRoadLimit = 1;

	//Counters
	SafeRoadCounter =0;
	DangerRoadCounter =0;
	TurretRoadCounter =0;
}

void AActorGeneratorMap::BeginPlay()
{
	Super::BeginPlay();

	//Start chance
	if (!RoadChanceDAPtr)
	{
		UE_LOG(GeneratorMapLog, Display, TEXT("Road chance Data Asset not found or empty"));
		return;
	}

	CurrentRoadChance.Empty();
	for (const TPair<FName, FRoadSpawnChance> Pair: RoadChanceDAPtr->AllRoadChanceStruct)
	{
		CurrentRoadChance.Add(Pair.Key,Pair.Value.BasicSpawnChance);
	}
	
	//Spawn first 30 roads

	for (int32 i = 0; i < InitialQuantityRoad; i++)
	{
		SpawnRoad();
	}

}

void AActorGeneratorMap::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	PlayerProgression();
}


void AActorGeneratorMap::SpawnRoad()
{
	UE_LOG(GeneratorMapLog, Display, TEXT("Function SpawnRoad called"));

	//Check firsts road
	if (FirstRoadsCounter < FirstRoads)
	{
		FirstRoadsCounter++;
		SpawnFirstRoad();
		return;
	}

	FRotator SpawnRotation = FRotator::ZeroRotator;

	ChoiceRoadToSpawn();

	//Check limits
	if (SafeRoadCounter >= SafeRoadLimit)
	{
		UE_LOG(GeneratorMapLog, Log, TEXT("Safe road limit was reached"));
		ChoicedRoadName = "DangerRoad";
	}
	else if(DangerRoadCounter >= DangerRoadLimit)
	{
		UE_LOG(GeneratorMapLog, Log, TEXT("Danger road limit was reached"));
		ChoicedRoadName = "SafeRoad";
	}
	else if (TurretRoadCounter >= TurretRoadLimit)
	{
		UE_LOG(GeneratorMapLog, Log, TEXT("Turret road limit was reached"));
		ChoicedRoadName = "DangerRoad";
	}
	else
	{


		TSubclassOf<AActorBaseRoad> SelectedClass;
		if (TSubclassOf<AActorBaseRoad>* FoundKey = AllBPRoads.Find(ChoicedRoadName))
		{
			SelectedClass = AllBPRoads[ChoicedRoadName];

			if (SelectedClass != nullptr)
			{
				AActorBaseRoad* NewRoad = GetWorld()->SpawnActor<AActorBaseRoad>(SelectedClass, SpawnRoadLocation, SpawnRotation);
				if (NewRoad)
				{
					NewRoad->RoadID = NextRoadID;
					NextRoadID++;

					UE_LOG(GeneratorMapLog, Display, TEXT("New road %i has been spawned in %s, Road %s"),
						NewRoad->RoadID,
						*SpawnRoadLocation.ToString(),
						*UEnum::GetValueAsString(NewRoad->RoadType));

					SpawnedRoad.Add(NewRoad);
					SpawnRoadLocation += StepToSpawn;
					NewRoad->RoadID++;
				}
			}
		}
	}
}

void AActorGeneratorMap::DeleteRoad()
{
	UE_LOG(GeneratorMapLog,Display,TEXT("Function DeleteRoad called"));

	if (SpawnedRoad.IsValidIndex(0))
	{
		auto CurrentRoad = SpawnedRoad[0];

		if (CurrentRoad != nullptr)
		{
			UE_LOG(GeneratorMapLog, Display, TEXT("Road %s has been deleted"), *SpawnedRoad[0]->GetName());
			SpawnedRoad[0]->Destroy();
		}
		SpawnedRoad.RemoveAt(0);
	}
}


FName AActorGeneratorMap::ChoiceRoadToSpawn()
{
	UE_LOG(GeneratorMapLog, Display, TEXT("Function ChoiceRoadToSpawn called"));

		//Chance sum
		int32 ChanceSum = 0;
		for (const TPair<FName,int32>& Pair : CurrentRoadChance)
		{
			ChanceSum += Pair.Value;
		}

	int32 RandNum = FMath::RandRange(1, ChanceSum);
	UE_LOG(GeneratorMapLog, Log, TEXT("Random chance is: %i"), RandNum);

	//Temporary chance variables
	int32 SafeRoadChnace = *CurrentRoadChance.Find("SafeRoad");
	int32 DangerRoadChnace = *CurrentRoadChance.Find("DangerRoad");
	int32 TurretRoadChnace = *CurrentRoadChance.Find("TurretRoad");

	//Check chances
	if (RandNum <= SafeRoadChnace)//Safe Road
	{
		ChoicedRoadName = "SafeRoad";

		SafeRoadCounter++;
		DangerRoadCounter = 0;
		TurretRoadCounter = 0;

		return ChoicedRoadName;
	}
	else if (RandNum <= SafeRoadChnace + DangerRoadChnace)//Danger Road
	{
		ChoicedRoadName = "DangerRoad";

		SafeRoadCounter = 0;
		DangerRoadCounter++;
		TurretRoadCounter = 0;

		return ChoicedRoadName;
	}
	else if (RandNum <= SafeRoadChnace + DangerRoadChnace + TurretRoadChnace)//Turret Road
	{
		ChoicedRoadName = "TurretRoad";

		SafeRoadCounter = 0;
		DangerRoadCounter = 0;
		TurretRoadCounter++;

		return ChoicedRoadName;
	}
	else
	{
		UE_LOG(GeneratorMapLog,Warning,TEXT("No one of all chance not worked"));
		ChoicedRoadName = "SafeRoad";
	}
	return ChoicedRoadName;
}

void AActorGeneratorMap::SpawnFirstRoad()
{
	UE_LOG(GeneratorMapLog, Display, TEXT("Function SpawnFirstRoad called"));
	FRotator SpawnRotation = FRotator::ZeroRotator;
	if (IsValid(FirstRoadBP))
	{
		AActorBaseRoad* NewRoad = GetWorld()->SpawnActor<AActorBaseRoad>(FirstRoadBP, SpawnRoadLocation, SpawnRotation);
		if (NewRoad)
		{
			NewRoad->RoadID = NextRoadID;
			NextRoadID++;

				SpawnedRoad.Add(NewRoad);
				SpawnRoadLocation += StepToSpawn;
				NewRoad->RoadID++;
		}
	}
}

void AActorGeneratorMap::PlayerProgression()
{
	APawnPlayer* Player = Cast<APawnPlayer>(UGameplayStatics::GetActorOfClass(GetWorld(),APawnPlayer::StaticClass()));

	if (Player)
	{
		if (Player->PlayerRoadLocation >= NextTriggerLocation)
		{
			SpawnRoad();
			DeleteRoad();
			NextTriggerLocation++;
		}
		else
		{
			if (Player->PlayerRoadLocation >= NextTriggerLocation)
			{
				UE_LOG(GeneratorMapLog, Log, TEXT("FALSE"));
			}
			UE_LOG(GeneratorMapLog, Log, TEXT("PlayerLocation: %i, NextTriggerLocation: %i,"), Player->PlayerRoadLocation, NextTriggerLocation);
		}
	}
}

AActorBaseRoad* AActorGeneratorMap::GetRoadByID(int32 TargetID)
{
	for (AActorBaseRoad* Road : SpawnedRoad)
	{
		if (IsValid(Road) && Road->RoadID == TargetID)
		{
			return Road;
		}
	}
	return nullptr;
}