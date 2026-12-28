#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MayapuriCombatComponent.generated.h"

UENUM(BlueprintType)
enum class EMayapuriWeaponType : uint8
{
	UnarmedFists,
	PoliceLathi,       // Seasoned bamboo baton
	IronRodSariya,     // Construction rebar rod
	CricketBat,        // Heavy willow bat
	DesiKatta,         // Homemade .315 single-shot country pistol
	ServiceRevolver38, // Standard IOF .38 police revolver
	InsasRifle,        // 5.56mm Indian service rifle (Burst)
	AK47AssaultRifle   // 7.62mm underworld assault weapon
};

USTRUCT(BlueprintType)
struct FMayapuriWeaponData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText WeaponName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsFirearm = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BaseDamage = 25.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float EffectiveRangeMeters = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RecoilPitch = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MisfireChancePercent = 0.0f; // High for Desi Katta

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxMagazineCapacity = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int32 CurrentAmmoInMag = 1;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECTMAYAPURI_API UMayapuriCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMayapuriCombatComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Equip weapon from inventory */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Combat")
	void EquipWeapon(EMayapuriWeaponType NewWeapon);

	/** Fire/Strike action */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Combat")
	bool TriggerAttack(FHitResult& OutHitResult);

	/** Reload active firearm */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Combat")
	void ReloadWeapon();

	/** Police Heat / Wanted Level (0 to 5) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Heat")
	int32 WantedStars = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Combat")
	EMayapuriWeaponType CurrentWeaponType = EMayapuriWeaponType::UnarmedFists;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Combat")
	FMayapuriWeaponData ActiveWeaponData;

protected:
	virtual void BeginPlay() override;

private:
	bool FireFirearm(FHitResult& OutHitResult);
	bool ExecuteMeleeStrike(FHitResult& OutHitResult);
	void DispatchAcousticGunshot(float LoudnessRangeMeters);
	FMayapuriWeaponData GetWeaponPreset(EMayapuriWeaponType WeaponType);
};
