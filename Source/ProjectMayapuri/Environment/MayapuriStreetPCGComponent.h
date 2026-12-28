#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Components/SplineComponent.h"
#include "MayapuriStreetPCGComponent.generated.h"

USTRUCT(BlueprintType)
struct FCableSuspensionPoint
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector StartPoint = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector EndPoint = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SagFactor = 45.0f; // Centimeters of catenary droop
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECTMAYAPURI_API UMayapuriStreetPCGComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMayapuriStreetPCGComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Calculate 3D points along a hanging cable following authentic catenary physics */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|PCG")
	TArray<FVector> GenerateHangingCableCatenary(const FVector& StartLocation, const FVector& EndLocation, float SagCm, int32 Subdivisions = 16);

	/** Generate Roadside Clutter Points (Paan stains, plastic chai cups, coconut husks) along a road edge */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|PCG")
	TArray<FTransform> GenerateRoadsideDebrisTransforms(const TArray<FVector>& RoadCenterline, float RoadWidthCm, float DensityMultiplier = 1.0f);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Mayapuri|PCG")
	float MinCableSagCm = 30.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Mayapuri|PCG")
	float MaxCableSagCm = 85.0f;
};
