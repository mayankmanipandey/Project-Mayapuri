#pragma once

#include "CoreMinimal.h"
#include "Vehicles/MayapuriVehiclePawn.h"
#include "MayapuriMotorcyclePawn.generated.h"

UENUM(BlueprintType)
enum class EMotorcycleClassType : uint8
{
	Commuter100cc  UMETA(DisplayName = "100cc Desi Commuter (Splendor-class)"),
	Cruiser350cc   UMETA(DisplayName = "350cc Heavy Thumper (Bullet-class)"),
	StreetScooter  UMETA(DisplayName = "Automatic Scooter (Activa-class)")
};

UCLASS()
class PROJECTMAYAPURI_API AMayapuriMotorcyclePawn : public AMayapuriVehiclePawn
{
	GENERATED_BODY()

public:
	AMayapuriMotorcyclePawn();

	virtual void Tick(float DeltaTime) override;

	/** Dynamic Lean Angle (Roll) calculated based on speed & steering curvature */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|BikePhysics")
	float TargetLeanAngleDegrees = 0.0f;

	/** Current interpolated lean angle passed to Skeletal Mesh Animation Blueprint */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|BikePhysics")
	float CurrentLeanAngleDegrees = 0.0f;

	/** Kick-start manual ignition trigger */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|BikePhysics")
	bool AttemptKickstart();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mayapuri|BikePhysics")
	EMotorcycleClassType BikeClass = EMotorcycleClassType::Cruiser350cc;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Mayapuri|BikePhysics")
	float MaxLeanAngle = 48.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Mayapuri|BikePhysics")
	float GyroscopeStabilizationSpeedKmh = 18.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|BikePhysics")
	bool bEngineRunning = true;

private:
	void ComputeBespokeLeanPhysics(float DeltaTime);
};
