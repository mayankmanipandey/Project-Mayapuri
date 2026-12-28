#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "MayapuriPoliceAIController.generated.h"

UENUM(BlueprintType)
enum class EPoliceAIState : uint8
{
	RoutinePatrol,        // Cruising on beat, listening to wireless radio
	AcousticInvestigation,// Investigating gunshot / horn sound source
	ActivePursuit,        // Sirens blaring, following suspect vector
	CoordinatingNakabandi,// Racing ahead to establish roadblock at choke point
	LathiChargeMelee,     // On-foot baton rush and arrest attempt
	LethalGunfight        // Taking cover behind squad car and opening fire
};

UENUM(BlueprintType)
enum class EPoliceUnitRank : uint8
{
	BeatConstable,   // Khaki uniform, motorcycle, lathi & whistle
	PCRPatrolVan,    // Bolero / Gypsy van, driver + 2 armed officers
	AntiTerrorSquad  // Tactical armor, interceptor SUV, INSAS rifles
};

UCLASS()
class PROJECTMAYAPURI_API AMayapuriPoliceAIController : public AAIController
{
	GENERATED_BODY()

public:
	AMayapuriPoliceAIController();

	virtual void Tick(float DeltaTime) override;

	/** Called when police dispatch broadcasts a crime location */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Police")
	void ReceiveDispatchAlert(const FVector& SuspectLocation, const FVector& SuspectVelocity, int32 HeatLevel);

	/** Calculate road choke point ahead of suspect to deploy a Nakabandi */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Police")
	bool CalculateNakabandiInterceptLocation(const FVector& SuspectPos, const FVector& SuspectVel, FVector& OutBarricadeLocation);

	/** Current tactical state */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Police")
	EPoliceAIState CurrentState = EPoliceAIState::RoutinePatrol;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mayapuri|Police")
	EPoliceUnitRank UnitRank = EPoliceUnitRank::BeatConstable;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Police")
	int32 ActiveHeatLevel = 0;

protected:
	virtual void BeginPlay() override;

private:
	FVector LastKnownSuspectLocation;
	FVector EstimatedSuspectVelocity;
	float PursuitTimer = 0.0f;
	void UpdateTacticalDecisions(float DeltaTime);
};
