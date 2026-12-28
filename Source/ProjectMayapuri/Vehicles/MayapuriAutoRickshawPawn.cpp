#include "Vehicles/MayapuriAutoRickshawPawn.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"

AMayapuriAutoRickshawPawn::AMayapuriAutoRickshawPawn()
{
	DefaultHornType = EMayapuriHornType::ShortChirp;
}

void AMayapuriAutoRickshawPawn::BeginPlay()
{
	Super::BeginPlay();

	// Adjust physics body Center of Mass to replicate true 3-wheeler geometry
	if (UPrimitiveComponent* RootPrimitive = Cast<UPrimitiveComponent>(GetRootComponent()))
	{
		RootPrimitive->SetCenterOfMassRange(BaseCenterOfMassOffset);
	}
}

void AMayapuriAutoRickshawPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bMeterActive)
	{
		// Accumulate fare based on distance traversed
		if (UChaosWheeledVehicleMovementComponent* MoveComp = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent()))
		{
			const float SpeedKmh = FMath::Abs(MoveComp->GetForwardSpeedMPH() * 1.60934f);
			if (SpeedKmh > 1.0f)
			{
				CurrentFareRupees += (SpeedKmh * DeltaTime * 0.005f); // ~15-20 Rs per km rate
			}
		}
	}

	UpdateStuntStability(DeltaTime);
}

void AMayapuriAutoRickshawPawn::ToggleFareMeter(bool bActive)
{
	bMeterActive = bActive;
}

void AMayapuriAutoRickshawPawn::InitiateTwoWheelStunt(float SideDirection)
{
	if (SideDirection == 0.0f)
	{
		bIsTwoWheeling = false;
		return;
	}

	if (UChaosWheeledVehicleMovementComponent* MoveComp = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent()))
	{
		const float ForwardSpeedKmh = FMath::Abs(MoveComp->GetForwardSpeedMPH() * 1.60934f);
		if (ForwardSpeedKmh > 25.0f) // Must have minimum speed to initiate roll stunt
		{
			bIsTwoWheeling = true;
			const FVector TorqueImpulse = GetActorForwardVector() * (SideDirection * 450000.0f);
			GetMesh()->AddTorqueInRadians(TorqueImpulse, NAME_None, true);
		}
	}
}

void AMayapuriAutoRickshawPawn::UpdateStuntStability(float DeltaTime)
{
	const FRotator CurrentRot = GetActorRotation();
	const float RollAngle = FMath::Abs(CurrentRot.Roll);

	// If roll is between 25 and 45 degrees, stabilize for two-wheel driving
	if (bIsTwoWheeling && RollAngle > 20.0f && RollAngle < RolloverAngleThresholdDegrees)
	{
		// Apply counter-stabilizing spring force to sustain two-wheel stunt
		const float TargetRoll = 32.0f * FMath::Sign(CurrentRot.Roll);
		const float RollCorrection = (TargetRoll - CurrentRot.Roll) * 8000.0f;
		GetMesh()->AddTorqueInRadians(GetActorForwardVector() * RollCorrection * DeltaTime, NAME_None, true);
	}
	else if (RollAngle >= RolloverAngleThresholdDegrees)
	{
		// Exceeded threshold: vehicle topples over
		bIsTwoWheeling = false;
	}
}
