#include "AI/MayapuriTrafficController.h"
#include "Vehicles/MayapuriVehiclePawn.h"

AMayapuriTrafficController::AMayapuriTrafficController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AMayapuriTrafficController::BeginPlay()
{
	Super::BeginPlay();
	TimeSinceLastHonk = FMath::RandRange(1.0f, 5.0f);
}

void AMayapuriTrafficController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	EvaluateAcousticHonkTrigger(DeltaTime);
}

float AMayapuriTrafficController::CalculateSubLaneOffset()
{
	// High aggression drivers and narrow vehicles (bikes, autos) constantly seek gaps between vehicles
	// Return a lateral offset in centimeters from the lane centerline (-180cm to +180cm)
	const float DesiredOffset = FMath::Sin(GetWorld()->GetTimeSeconds() * 0.5f) * (AggressionIndex * 150.0f);
	return DesiredOffset;
}

void AMayapuriTrafficController::EvaluateAcousticHonkTrigger(float DeltaTime)
{
	TimeSinceLastHonk += DeltaTime;

	// In Indian traffic, high aggression drivers honk every 3-6 seconds when speed drops below cruising speed
	if (TimeSinceLastHonk > (8.0f - (AggressionIndex * 5.0f)))
	{
		if (AMayapuriVehiclePawn* ControlledVehicle = Cast<AMayapuriVehiclePawn>(GetPawn()))
		{
			ControlledVehicle->StartHonking(EMayapuriHornType::ShortChirp);
			TimeSinceLastHonk = 0.0f;
		}
	}
}
