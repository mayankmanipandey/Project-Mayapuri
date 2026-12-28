#include "Vehicles/MayapuriMotorcyclePawn.h"
#include "ChaosWheeledVehicleMovementComponent.h"

AMayapuriMotorcyclePawn::AMayapuriMotorcyclePawn()
{
	DefaultHornType = EMayapuriHornType::StandardHonk;
	BikeClass = EMotorcycleClassType::Cruiser350cc;
}

void AMayapuriMotorcyclePawn::BeginPlay()
{
	Super::BeginPlay();
}

void AMayapuriMotorcyclePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	ComputeBespokeLeanPhysics(DeltaTime);
}

void AMayapuriMotorcyclePawn::ComputeBespokeLeanPhysics(float DeltaTime)
{
	if (UChaosWheeledVehicleMovementComponent* MoveComp = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent()))
	{
		const float ForwardSpeedKmh = MoveComp->GetForwardSpeedMPH() * 1.60934f;
		const float SteeringInput = MoveComp->GetSteeringInput();

		// Calculate realistic centripetal lean angle: theta = arctan(v^2 / (r * g))
		if (ForwardSpeedKmh > 5.0f)
		{
			// Lean into turns proportional to speed and steering lock
			const float NormalizedSpeed = FMath::Clamp(ForwardSpeedKmh / 80.0f, 0.1f, 1.2f);
			TargetLeanAngleDegrees = SteeringInput * MaxLeanAngle * NormalizedSpeed;
		}
		else
		{
			// At standstill or ultra-low speed, rider maintains upright balance
			TargetLeanAngleDegrees = 0.0f;
		}

		// Interpolate lean angle for smooth physical transition
		const float InterpSpeed = (BikeClass == EMotorcycleClassType::Cruiser350cc) ? 6.0f : 10.0f;
		CurrentLeanAngleDegrees = FMath::FInterpTo(CurrentLeanAngleDegrees, TargetLeanAngleDegrees, DeltaTime, InterpSpeed);
	}
}

bool AMayapuriMotorcyclePawn::AttemptKickstart()
{
	// 350cc classic engines have high compression; chance of kickback or multiple kicks needed
	if (BikeClass == EMotorcycleClassType::Cruiser350cc)
	{
		const float Roll = FMath::FRand();
		if (Roll > 0.35f)
		{
			bEngineRunning = true;
			return true;
		}
		return false; // Engine choked or kickback
	}

	bEngineRunning = true;
	return true;
}
