#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MayapuriMissionManager.generated.h"

UENUM(BlueprintType)
enum class EMissionState : uint8
{
	NotStarted,
	InProgress,
	CheckpointReached,
	Completed,
	Failed
};

UENUM(BlueprintType)
enum class EMissionObjectiveType : uint8
{
	ReachLocation,
	InterceptVehicle,
	EliminateTarget,
	DeliverContraband,
	EvadePolicePursuit
};

USTRUCT(BlueprintType)
struct FMissionObjective
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EMissionObjectiveType Type = EMissionObjectiveType::ReachLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector TargetWorldLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimeLimitSeconds = 0.0f; // 0 = no timer

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsCompleted = false;
};

USTRUCT(BlueprintType)
struct FMissionData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName MissionID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Title;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText BriefingText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FMissionObjective> Objectives;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CashRewardRupees = 50000;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 SyndicateRespectReward = 15;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMissionStateChanged, FName, MissionID, EMissionState, NewState);

UCLASS()
class PROJECTMAYAPURI_API UMayapuriMissionManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Start a specific story or syndicate mission */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Missions")
	bool StartMission(FName MissionID);

	/** Complete current active objective and progress to next */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Missions")
	void AdvanceObjective();

	/** Fail current mission with failure reason */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Missions")
	void FailActiveMission(const FText& FailReason);

	/** Getters */
	UFUNCTION(BlueprintPure, Category = "Mayapuri|Missions")
	bool HasActiveMission() const { return CurrentMissionState == EMissionState::InProgress; }

	UFUNCTION(BlueprintPure, Category = "Mayapuri|Missions")
	const FMissionObjective& GetCurrentObjective() const;

	UPROPERTY(BlueprintAssignable, Category = "Mayapuri|Missions")
	FOnMissionStateChanged OnMissionStateChanged;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Missions")
	FMissionData ActiveMission;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Missions")
	int32 CurrentObjectiveIndex = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Missions")
	EMissionState CurrentMissionState = EMissionState::NotStarted;

private:
	TMap<FName, FMissionData> RegisteredMissions;
	void RegisterActOneMissions();
};
