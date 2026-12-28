#pragma once

#include "CoreMinimal.h"
#include "Vehicles/MayapuriVehiclePawn.h"
#include "MayapuriAutoRickshawPawn.generated.h"

UCLASS()
class PROJECTMAYAPURI_API AMayapuriAutoRickshawPawn : public AMayapuriVehiclePawn
{
	GENERATED_BODY()

public:
	AMayapuriAutoRickshawPawn();

	virtual void Tick(float DeltaTime) override;

	/** Toggle the mechanical fare meter on/off */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Rickshaw")
	void ToggleFareMeter(bool bActive);

	/** Stunt trigger: Intentionally bias weight to drive on 2 side wheels */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Rickshaw")
	void InitiateTwoWheelStunt(float SideDirection);

	/** Check whether the vehicle is currently balanced on two wheels */
	UFUNCTION(BlueprintPure, Category = "Mayapuri|Rickshaw")
	bool IsPerformingTwoWheelStunt() const { return bIsTwoWheeling; }

	/** Meter fare amount */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Rickshaw")
	float CurrentFareRupees = 23.0f;

protected:
	virtual void BeginPlay() override;

	/** Dynamic center of mass offset for authentic tipping & 2-wheel balance */
	UPROPERTY(EditDefaultsOnly, Category = "Mayapuri|Physics")
	FVector BaseCenterOfMassOffset = FVector(10.0f, 0.0f, -15.0f);

	/** Rollover safety threshold: if lean angle exceeds this, auto flips */
	UPROPERTY(EditDefaultsOnly, Category = "Mayapuri|Physics")
	float RolloverAngleThresholdDegrees = 52.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Rickshaw")
	bool bIsTwoWheeling = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Rickshaw")
	bool bMeterActive = false;

private:
	void UpdateStuntStability(float DeltaTime);
};
