#include "Characters/MayapuriCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Combat/MayapuriCombatComponent.h"
#include "DrawDebugHelpers.h"

AMayapuriCharacter::AMayapuriCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Character movement setup for grounded physics
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 480.0f;
	GetCharacterMovement()->AirControl = 0.2f;
	GetCharacterMovement()->MaxWalkSpeed = 280.0f; // Casual walking pace

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Camera Boom
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 260.0f;
	CameraBoom->SocketOffset = FVector(0.0f, 45.0f, 25.0f); // Over-the-right-shoulder camera
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 12.0f;

	// Camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Combat Component
	CombatComponent = CreateDefaultSubobject<UMayapuriCombatComponent>(TEXT("CombatComponent"));

	CurrentHealth = MaxHealth;
	CurrentStamina = MaxStamina;
	LocomotionState = EMayapuriLocomotionState::Walking;
}

void AMayapuriCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AMayapuriCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateStaminaRegeneration(DeltaTime);
}

void AMayapuriCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveForward", this, &AMayapuriCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AMayapuriCharacter::MoveRight);

	PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &AMayapuriCharacter::StartSprinting);
	PlayerInputComponent->BindAction("Sprint", IE_Released, this, &AMayapuriCharacter::StopSprinting);

	PlayerInputComponent->BindAction("Crouch", IE_Pressed, this, &AMayapuriCharacter::StartCrouching);
	PlayerInputComponent->BindAction("Crouch", IE_Released, this, &AMayapuriCharacter::StopCrouching);
}

void AMayapuriCharacter::MoveForward(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
}

void AMayapuriCharacter::MoveRight(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Direction, Value);
	}
}

void AMayapuriCharacter::StartSprinting()
{
	if (CurrentStamina > 10.0f)
	{
		GetCharacterMovement()->MaxWalkSpeed = 580.0f;
		LocomotionState = EMayapuriLocomotionState::Sprinting;
	}
}

void AMayapuriCharacter::StopSprinting()
{
	GetCharacterMovement()->MaxWalkSpeed = 280.0f;
	LocomotionState = EMayapuriLocomotionState::Walking;
}

void AMayapuriCharacter::StartCrouching()
{
	Crouch();
	LocomotionState = EMayapuriLocomotionState::Crouching;
}

void AMayapuriCharacter::StopCrouching()
{
	UnCrouch();
	LocomotionState = EMayapuriLocomotionState::Walking;
}

void AMayapuriCharacter::UpdateStaminaRegeneration(float DeltaTime)
{
	if (LocomotionState == EMayapuriLocomotionState::Sprinting)
	{
		CurrentStamina = FMath::Clamp(CurrentStamina - (18.0f * DeltaTime), 0.0f, MaxStamina);
		if (CurrentStamina <= 0.0f)
		{
			StopSprinting();
		}
	}
	else
	{
		// Passive recovery (affected by hydration)
		CurrentStamina = FMath::Clamp(CurrentStamina + (12.0f * DeltaTime), 0.0f, MaxStamina);
	}
}

void AMayapuriCharacter::ConsumeStreetFood(float HealthRestored, float StaminaBoost)
{
	CurrentHealth = FMath::Clamp(CurrentHealth + HealthRestored, 0.0f, MaxHealth);
	CurrentStamina = FMath::Clamp(CurrentStamina + StaminaBoost, 0.0f, MaxStamina);
}

bool AMayapuriCharacter::TryParkourVault()
{
	FVector VaultTarget;
	if (TraceObstacleForVault(VaultTarget))
	{
		LocomotionState = EMayapuriLocomotionState::Vaulting;
		if (VaultMontage)
		{
			PlayAnimMontage(VaultMontage);
		}
		SetActorLocation(VaultTarget, true);
		return true;
	}
	return false;
}

bool AMayapuriCharacter::TraceObstacleForVault(FVector& OutVaultTarget)
{
	const FVector Start = GetActorLocation() + FVector(0, 0, 10);
	const FVector Forward = GetActorForwardVector();
	const FVector End = Start + (Forward * 120.0f);

	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_WorldStatic, Params))
	{
		// Check obstacle height (should be waist to chest level: 60cm to 130cm)
		const FVector HighStart = HitResult.ImpactPoint + FVector(0, 0, 140.0f) + (Forward * 20.0f);
		const FVector HighEnd = HighStart - FVector(0, 0, 160.0f);
		FHitResult HeightResult;

		if (GetWorld()->LineTraceSingleByChannel(HeightResult, HighStart, HighEnd, ECC_WorldStatic, Params))
		{
			const float ObstacleHeight = HeightResult.ImpactPoint.Z - GetActorLocation().Z;
			if (ObstacleHeight >= 40.0f && ObstacleHeight <= 135.0f)
			{
				OutVaultTarget = HeightResult.ImpactPoint + (Forward * 40.0f) + FVector(0, 0, 90.0f);
				return true;
			}
		}
	}
	return false;
}
