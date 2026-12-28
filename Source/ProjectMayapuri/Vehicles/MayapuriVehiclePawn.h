#pragma once

#include "CoreMinimal.h"
#include "WheeledVehiclePawn.h"
#include "MayapuriVehiclePawn.generated.h"

UENUM(BlueprintType)
enum class EMayapuriHornType : uint8
{
	ShortChirp        UMETA(DisplayName = "Short Tap (Blind Spot Warning)"),
	StandardHonk      UMETA(DisplayName = "Standard Traffic Horn"),
	DualToneElectric  UMETA(DisplayName = "Dual-Tone European Electric"),
	AirPressureMelody UMETA(DisplayName = "Multi-Tone Air Pressure Horn (Truck / Scorpio)"),
	RickshawBulbHorn  UMETA(DisplayName = "Squeeze Bulb Rubber Horn")
};

UCLASS(Abstract)
class PROJECTMAYAPURI_API AMayapuriVehiclePawn : public AWheeledVehiclePawn
{
	GENERATED_BODY()

public:
	AMayapuriVehiclePawn();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Trigger the custom Indian horn logic */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Audio")
	virtual void StartHonking(EMayapuriHornType InHornType);

	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Audio")
	virtual void StopHonking();

	/** Pothole impact reaction for suspension wear and steering kickback */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Physics")
	virtual void HandlePotholeImpact(float ImpactDepthCm, const FVector& ImpactLocation);

protected:
	virtual void BeginPlay() override;

	/** Current horn state */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Audio")
	bool bIsHonking = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mayapuri|Audio")
	EMayapuriHornType DefaultHornType = EMayapuriHornType::StandardHonk;

	/** Pothole suspension damage accumulator */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mayapuri|Damage")
	float SuspensionWear = 0.0f;

	/** Chassis rattle intensity multiplier (increases on rough roads and high speed) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Physics")
	float CurrentChassisRattle = 0.0f;
};
