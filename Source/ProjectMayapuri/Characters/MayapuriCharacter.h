#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MayapuriCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UMayapuriCombatComponent;
class UAnimMontage;

UENUM(BlueprintType)
enum class EMayapuriLocomotionState : uint8
{
	Walking,
	Jogging,
	Sprinting,
	Crouching,
	Vaulting,
	InCover
};

UCLASS()
class PROJECTMAYAPURI_API AMayapuriCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AMayapuriCharacter();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Core Movement API */
	void MoveForward(float Value);
	void MoveRight(float Value);
	void StartSprinting();
	void StopSprinting();
	void StartCrouching();
	void StopCrouching();

	/** Contextual Actions */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Movement")
	bool TryParkourVault();

	/** Street Nutrition & Health Restoration */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Stats")
	void ConsumeStreetFood(float HealthRestored, float StaminaBoost);

	/** Getters */
	UFUNCTION(BlueprintPure, Category = "Mayapuri|Stats")
	float GetHealthNormalized() const { return CurrentHealth / MaxHealth; }

	UFUNCTION(BlueprintPure, Category = "Mayapuri|Stats")
	float GetStaminaNormalized() const { return CurrentStamina / MaxStamina; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Combat")
	UMayapuriCombatComponent* CombatComponent;

protected:
	virtual void BeginPlay() override;

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Camera")
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Camera")
	UCameraComponent* FollowCamera;

	/** Health & Vitals */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mayapuri|Stats")
	float MaxHealth = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Stats")
	float CurrentHealth = 100.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mayapuri|Stats")
	float MaxStamina = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Stats")
	float CurrentStamina = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|State")
	EMayapuriLocomotionState LocomotionState = EMayapuriLocomotionState::Walking;

	/** Vault Montage for climbing low chawl walls or dividers */
	UPROPERTY(EditDefaultsOnly, Category = "Mayapuri|Animations")
	UAnimMontage* VaultMontage;

private:
	void UpdateStaminaRegeneration(float DeltaTime);
	bool TraceObstacleForVault(FVector& OutVaultTarget);
};
