#include "AI/MayapuriPoliceAIController.h"
#include "Kismet/GameplayStatics.h"

AMayapuriPoliceAIController::AMayapuriPoliceAIController()
{
	PrimaryActorTick.bCanEverTick = true;
	CurrentState = EPoliceAIState::RoutinePatrol;
	UnitRank = EPoliceUnitRank::BeatConstable;
}

void AMayapuriPoliceAIController::BeginPlay()
{
	Super::BeginPlay();
}

void AMayapuriPoliceAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateTacticalDecisions(DeltaTime);
}

void AMayapuriPoliceAIController::ReceiveDispatchAlert(const FVector& SuspectLocation, const FVector& SuspectVelocity, int32 HeatLevel)
{
	LastKnownSuspectLocation = SuspectLocation;
	EstimatedSuspectVelocity = SuspectVelocity;
	ActiveHeatLevel = HeatLevel;
	PursuitTimer = 0.0f;

	if (HeatLevel >= 3)
	{
		// High heat triggers Nakabandi cordon-and-search
		FVector InterceptPos;
		if (CalculateNakabandiInterceptLocation(SuspectLocation, SuspectVelocity, InterceptPos))
		{
			CurrentState = EPoliceAIState::CoordinatingNakabandi;
			MoveToLocation(InterceptPos, 300.0f);
			return;
		}
	}

	CurrentState = EPoliceAIState::ActivePursuit;
	MoveToLocation(SuspectLocation, 250.0f);
}

bool AMayapuriPoliceAIController::CalculateNakabandiInterceptLocation(const FVector& SuspectPos, const FVector& SuspectVel, FVector& OutBarricadeLocation)
{
	const float SuspectSpeed = SuspectVel.Size();
	if (SuspectSpeed < 100.0f) // Suspect nearly stationary
	{
		OutBarricadeLocation = SuspectPos;
		return false;
	}

	// Project ahead 8 to 15 seconds along suspect forward movement vector
	const float LookaheadSeconds = FMath::Clamp(SuspectSpeed / 300.0f, 8.0f, 15.0f);
	OutBarricadeLocation = SuspectPos + (SuspectVel.GetSafeNormal() * (SuspectSpeed * LookaheadSeconds));
	return true;
}

void AMayapuriPoliceAIController::UpdateTacticalDecisions(float DeltaTime)
{
	if (CurrentState == EPoliceAIState::ActivePursuit)
	{
		PursuitTimer += DeltaTime;
		APawn* ControlledPawn = GetPawn();
		if (!ControlledPawn) return;

		const float DistToSuspect = FVector::Dist(ControlledPawn->GetActorLocation(), LastKnownSuspectLocation);

		if (DistToSuspect < 500.0f) // Close quarters
		{
			if (ActiveHeatLevel <= 2 && UnitRank == EPoliceUnitRank::BeatConstable)
			{
				CurrentState = EPoliceAIState::LathiChargeMelee;
			}
			else if (ActiveHeatLevel >= 3)
			{
				CurrentState = EPoliceAIState::LethalGunfight;
			}
		}
	}
}
