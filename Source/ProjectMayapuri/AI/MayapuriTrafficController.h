#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "MayapuriTrafficController.generated.h"

UCLASS()
class PROJECTMAYAPURI_API AMayapuriTrafficController : public AAIController
{
	GENERATED_BODY()

public:
	AMayapuriTrafficController();

	virtual void Tick(float DeltaTime) override;

	/** Evaluate surrounding traffic and choose an optimal sub-lane lateral offset */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|AI")
	float CalculateSubLaneOffset();

	/** AI Driver Aggression factor (0.0 = timid cab driver, 1.0 = reckless private bus/Scorpio) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mayapuri|AI")
	float AggressionIndex = 0.5f;

	/** Tendency to honk when vehicle ahead slows down or gap closes */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mayapuri|AI")
	float HonkFrequencyProbability = 0.65f;

protected:
	virtual void BeginPlay() override;

private:
	float TimeSinceLastHonk = 0.0f;
	void EvaluateAcousticHonkTrigger(float DeltaTime);
};
