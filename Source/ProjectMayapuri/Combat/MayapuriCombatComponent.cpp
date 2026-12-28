#include "Combat/MayapuriCombatComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

UMayapuriCombatComponent::UMayapuriCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	CurrentWeaponType = EMayapuriWeaponType::UnarmedFists;
	ActiveWeaponData = GetWeaponPreset(CurrentWeaponType);
}

void UMayapuriCombatComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UMayapuriCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

FMayapuriWeaponData UMayapuriCombatComponent::GetWeaponPreset(EMayapuriWeaponType WeaponType)
{
	FMayapuriWeaponData Data;
	switch (WeaponType)
	{
	case EMayapuriWeaponType::UnarmedFists:
		Data.WeaponName = FText::FromString(TEXT("Bare Fists"));
		Data.bIsFirearm = false;
		Data.BaseDamage = 18.0f;
		Data.EffectiveRangeMeters = 1.8f;
		break;

	case EMayapuriWeaponType::PoliceLathi:
		Data.WeaponName = FText::FromString(TEXT("Seasoned Bamboo Lathi"));
		Data.bIsFirearm = false;
		Data.BaseDamage = 35.0f;
		Data.EffectiveRangeMeters = 2.4f;
		break;

	case EMayapuriWeaponType::IronRodSariya:
		Data.WeaponName = FText::FromString(TEXT("TMT Steel Rebar (Sariya)"));
		Data.bIsFirearm = false;
		Data.BaseDamage = 55.0f;
		Data.EffectiveRangeMeters = 2.2f;
		break;

	case EMayapuriWeaponType::CricketBat:
		Data.WeaponName = FText::FromString(TEXT("Kashmir Willow Cricket Bat"));
		Data.bIsFirearm = false;
		Data.BaseDamage = 45.0f;
		Data.EffectiveRangeMeters = 2.1f;
		break;

	case EMayapuriWeaponType::DesiKatta:
		Data.WeaponName = FText::FromString(TEXT("Country-Made .315 Desi Katta"));
		Data.bIsFirearm = true;
		Data.BaseDamage = 95.0f; // Lethal at close quarters
		Data.EffectiveRangeMeters = 15.0f;
		Data.RecoilPitch = 5.5f; // Violent upward kick
		Data.MisfireChancePercent = 8.0f; // Homemade weapon unreliability
		Data.MaxMagazineCapacity = 1;
		Data.CurrentAmmoInMag = 1;
		break;

	case EMayapuriWeaponType::ServiceRevolver38:
		Data.WeaponName = FText::FromString(TEXT("IOF .38 Police Revolver"));
		Data.bIsFirearm = true;
		Data.BaseDamage = 42.0f;
		Data.EffectiveRangeMeters = 35.0f;
		Data.RecoilPitch = 2.2f;
		Data.MisfireChancePercent = 0.5f;
		Data.MaxMagazineCapacity = 6;
		Data.CurrentAmmoInMag = 6;
		break;

	case EMayapuriWeaponType::InsasRifle:
		Data.WeaponName = FText::FromString(TEXT("1B1 INSAS 5.56mm Assault Rifle"));
		Data.bIsFirearm = true;
		Data.BaseDamage = 52.0f;
		Data.EffectiveRangeMeters = 120.0f;
		Data.RecoilPitch = 1.6f;
		Data.MisfireChancePercent = 1.5f;
		Data.MaxMagazineCapacity = 20;
		Data.CurrentAmmoInMag = 20;
		break;

	case EMayapuriWeaponType::AK47AssaultRifle:
		Data.WeaponName = FText::FromString(TEXT("Type 56 / AK-47 (7.62x39mm)"));
		Data.bIsFirearm = true;
		Data.BaseDamage = 68.0f;
		Data.EffectiveRangeMeters = 150.0f;
		Data.RecoilPitch = 3.2f;
		Data.MisfireChancePercent = 0.1f;
		Data.MaxMagazineCapacity = 30;
		Data.CurrentAmmoInMag = 30;
		break;
	}
	return Data;
}

void UMayapuriCombatComponent::EquipWeapon(EMayapuriWeaponType NewWeapon)
{
	CurrentWeaponType = NewWeapon;
	ActiveWeaponData = GetWeaponPreset(NewWeapon);
}

bool UMayapuriCombatComponent::TriggerAttack(FHitResult& OutHitResult)
{
	if (ActiveWeaponData.bIsFirearm)
	{
		return FireFirearm(OutHitResult);
	}
	else
	{
		return ExecuteMeleeStrike(OutHitResult);
	}
}

bool UMayapuriCombatComponent::FireFirearm(FHitResult& OutHitResult)
{
	if (ActiveWeaponData.CurrentAmmoInMag <= 0)
	{
		// Click on empty chamber
		return false;
	}

	// Check Misfire probability
	if (ActiveWeaponData.MisfireChancePercent > 0.0f)
	{
		const float Roll = FMath::FRandRange(0.0f, 100.0f);
		if (Roll <= ActiveWeaponData.MisfireChancePercent)
		{
			// Weapon jammed or misfired
			return false;
		}
	}

	ActiveWeaponData.CurrentAmmoInMag--;

	AActor* OwnerActor = GetOwner();
	if (!OwnerActor) return false;

	ACharacter* CharacterOwner = Cast<ACharacter>(OwnerActor);
	const FVector CameraLocation = CharacterOwner ? CharacterOwner->GetActorLocation() + FVector(0, 0, 65.0f) : OwnerActor->GetActorLocation();
	const FVector ForwardVector = OwnerActor->GetActorForwardVector();
	const FVector TraceEnd = CameraLocation + (ForwardVector * (ActiveWeaponData.EffectiveRangeMeters * 100.0f));

	FCollisionQueryParams TraceParams;
	TraceParams.AddIgnoredActor(OwnerActor);

	bool bHit = GetWorld()->LineTraceSingleByChannel(OutHitResult, CameraLocation, TraceEnd, ECC_Visibility, TraceParams);

	// Alert law enforcement & crowds via acoustic propagation
	DispatchAcousticGunshot(ActiveWeaponData.EffectiveRangeMeters * 5.0f);

	return true;
}

bool UMayapuriCombatComponent::ExecuteMeleeStrike(FHitResult& OutHitResult)
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor) return false;

	const FVector Start = OwnerActor->GetActorLocation() + FVector(0, 0, 40.0f);
	const FVector End = Start + (OwnerActor->GetActorForwardVector() * (ActiveWeaponData.EffectiveRangeMeters * 100.0f));

	FCollisionShape SphereShape = FCollisionShape::MakeSphere(35.0f);
	FCollisionQueryParams TraceParams;
	TraceParams.AddIgnoredActor(OwnerActor);

	return GetWorld()->SweepSingleByChannel(OutHitResult, Start, End, FQuat::Identity, ECC_Visibility, SphereShape, TraceParams);
}

void UMayapuriCombatComponent::ReloadWeapon()
{
	if (ActiveWeaponData.bIsFirearm)
	{
		ActiveWeaponData.CurrentAmmoInMag = ActiveWeaponData.MaxMagazineCapacity;
	}
}

void UMayapuriCombatComponent::DispatchAcousticGunshot(float LoudnessRangeMeters)
{
	if (AActor* Owner = GetOwner())
	{
		MakeNoise(1.0f, Cast<APawn>(Owner), Owner->GetActorLocation(), LoudnessRangeMeters * 100.0f, FName("Gunshot"));

		// Increase wanted heat if firing unsilenced in crowded streets
		if (WantedStars == 0)
		{
			WantedStars = 1;
		}
	}
}
