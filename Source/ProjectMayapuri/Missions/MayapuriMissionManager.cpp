#include "Missions/MayapuriMissionManager.h"

void UMayapuriMissionManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	RegisterActOneMissions();
}

void UMayapuriMissionManager::RegisterActOneMissions()
{
	// Prologue: Raat Ka Khel
	FMissionData Prologue;
	Prologue.MissionID = FName("MISSION_PROLOGUE");
	Prologue.Title = FText::FromString(TEXT("Raat Ka Khel"));
	Prologue.BriefingText = FText::FromString(TEXT("Deliver the diamond consignment from Dharavi to the docks safehouse while escaping Gawli ambush hitmen."));
	Prologue.CashRewardRupees = 25000;
	Prologue.SyndicateRespectReward = 10;

	FMissionObjective Obj1;
	Obj1.Description = FText::FromString(TEXT("Start the Auto-Rickshaw and enter the Dharavi alley network"));
	Obj1.Type = EMissionObjectiveType::ReachLocation;
	Obj1.TargetWorldLocation = FVector(12000.0f, -4500.0f, 150.0f);
	Prologue.Objectives.Add(Obj1);

	FMissionObjective Obj2;
	Obj2.Description = FText::FromString(TEXT("Perform a two-wheel tip stunt to slip through the flooded water tanker bottleneck"));
	Obj2.Type = EMissionObjectiveType::ReachLocation;
	Obj2.TargetWorldLocation = FVector(18500.0f, -2200.0f, 120.0f);
	Prologue.Objectives.Add(Obj2);

	FMissionObjective Obj3;
	Obj3.Description = FText::FromString(TEXT("Evade 1-Star police pursuit and reach Godown #14 at Mazagon Docks"));
	Obj3.Type = EMissionObjectiveType::EvadePolicePursuit;
	Obj3.TargetWorldLocation = FVector(35000.0f, 8500.0f, 80.0f);
	Prologue.Objectives.Add(Obj3);

	RegisteredMissions.Add(Prologue.MissionID, Prologue);

	// Mission 2: Sea Link Bullet
	FMissionData Mission2;
	Mission2.MissionID = FName("MISSION_02_SEALINK");
	Mission2.Title = FText::FromString(TEXT("Sea Link Bullet"));
	Mission2.BriefingText = FText::FromString(TEXT("Pursue Singhania's luxury armored sedan across the 8-lane Bandra-Worli Sea Link before he reaches the airport."));
	Mission2.CashRewardRupees = 120000;
	Mission2.SyndicateRespectReward = 25;

	FMissionObjective M2Obj1;
	M2Obj1.Description = FText::FromString(TEXT("Intercept the target convoy at Worli Toll Plaza"));
	M2Obj1.Type = EMissionObjectiveType::InterceptVehicle;
	M2Obj1.TargetWorldLocation = FVector(45000.0f, 12000.0f, 500.0f);
	Mission2.Objectives.Add(M2Obj1);

	FMissionObjective M2Obj2;
	M2Obj2.Description = FText::FromString(TEXT("Ram the security escort SUVs and force Singhania's sedan into the median barrier"));
	M2Obj2.Type = EMissionObjectiveType::EliminateTarget;
	Mission2.Objectives.Add(M2Obj2);

	RegisteredMissions.Add(Mission2.MissionID, Mission2);
}

bool UMayapuriMissionManager::StartMission(FName MissionID)
{
	if (FMissionData* Found = RegisteredMissions.Find(MissionID))
	{
		ActiveMission = *Found;
		CurrentObjectiveIndex = 0;
		CurrentMissionState = EMissionState::InProgress;
		OnMissionStateChanged.Broadcast(MissionID, CurrentMissionState);
		return true;
	}
	return false;
}

void UMayapuriMissionManager::AdvanceObjective()
{
	if (CurrentMissionState != EMissionState::InProgress) return;

	if (ActiveMission.Objectives.IsValidIndex(CurrentObjectiveIndex))
	{
		ActiveMission.Objectives[CurrentObjectiveIndex].bIsCompleted = true;
	}

	CurrentObjectiveIndex++;

	if (CurrentObjectiveIndex >= ActiveMission.Objectives.Num())
	{
		// All objectives complete!
		CurrentMissionState = EMissionState::Completed;
		OnMissionStateChanged.Broadcast(ActiveMission.MissionID, CurrentMissionState);
	}
	else
	{
		CurrentMissionState = EMissionState::CheckpointReached;
		OnMissionStateChanged.Broadcast(ActiveMission.MissionID, CurrentMissionState);
		CurrentMissionState = EMissionState::InProgress;
	}
}

void UMayapuriMissionManager::FailActiveMission(const FText& FailReason)
{
	CurrentMissionState = EMissionState::Failed;
	OnMissionStateChanged.Broadcast(ActiveMission.MissionID, CurrentMissionState);
}

const FMissionObjective& UMayapuriMissionManager::GetCurrentObjective() const
{
	static FMissionObjective EmptyObjective;
	if (ActiveMission.Objectives.IsValidIndex(CurrentObjectiveIndex))
	{
		return ActiveMission.Objectives[CurrentObjectiveIndex];
	}
	return EmptyObjective;
}
