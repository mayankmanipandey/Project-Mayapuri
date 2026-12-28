#include "Vehicles/MayapuriVehiclePawn.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Kismet/GameplayStatics.h"

AMayapuriVehiclePawn::AMayapuriVehiclePawn()
{
	PrimaryActorTick.bCanEverTick = true;
	DefaultHornType = EMayapuriHornType::StandardHonk;
}

void AMayapuriVehiclePawn::BeginPlay()
{
	Super::BeginPlay();
}

void AMayapuriVehiclePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Calculate chassis rattle based on speed and road irregularity
	if (UChaosWheeledVehicleMovementComponent* VehicleMove = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent()))
	{
		const float ForwardSpeedKmh = FMath::Abs(VehicleMove->GetForwardSpeedMPH() * 1.60934f);
		CurrentChassisRattle = FMath::Clamp((ForwardSpeedKmh / 120.0f) * (1.0f + SuspensionWear * 0.5f), 0.0f, 1.0f);
	}
}

void AMayapuriVehiclePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AMayapuriVehiclePawn::StartHonking(EMayapuriHornType InHornType)
{
	bIsHonking = true;
	// Broadcast sound event to AI perception system so nearby AI drivers become aware
	MakeNoise(1.0f, this, GetActorLocation(), 2500.0f, FName("VehicleHorn"));
}

void AMayapuriVehiclePawn::StopHonking()
{
	bIsHonking = false;
}

void AMayapuriVehiclePawn::HandlePotholeImpact(float ImpactDepthCm, const FVector& ImpactLocation)
{
	// Accumulate wear and apply lateral steering kickback
	SuspensionWear = FMath::Clamp(SuspensionWear + (ImpactDepthCm * 0.02f), 0.0f, 1.0f);

	if (UChaosWheeledVehicleMovementComponent* VehicleMove = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent()))
	{
		const FVector Impulse = FVector(0.0f, 0.0f, -ImpactDepthCm * 150.0f);
		GetMesh()->AddImpulseAtLocation(Impulse, ImpactLocation);
	}
}
