#include "Environment/MayapuriStreetPCGComponent.h"

UMayapuriStreetPCGComponent::UMayapuriStreetPCGComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UMayapuriStreetPCGComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UMayapuriStreetPCGComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

TArray<FVector> UMayapuriStreetPCGComponent::GenerateHangingCableCatenary(const FVector& StartLocation, const FVector& EndLocation, float SagCm, int32 Subdivisions)
{
	TArray<FVector> SplinePoints;
	if (Subdivisions < 2) return SplinePoints;

	const FVector Delta = EndLocation - StartLocation;
	const float SpanLength = FVector::Dist2D(StartLocation, EndLocation);

	// Approximate catenary curve using inverted parabolic sag: y = 4 * sag * (x/L) * (1 - x/L)
	for (int32 i = 0; i <= Subdivisions; ++i)
	{
		const float Alpha = static_cast<float>(i) / static_cast<float>(Subdivisions);
		FVector Point = FMath::Lerp(StartLocation, EndLocation, Alpha);

		// Parabolic drop
		const float VerticalSag = 4.0f * SagCm * Alpha * (1.0f - Alpha);
		Point.Z -= VerticalSag;

		SplinePoints.Add(Point);
	}

	return SplinePoints;
}

TArray<FTransform> UMayapuriStreetPCGComponent::GenerateRoadsideDebrisTransforms(const TArray<FVector>& RoadCenterline, float RoadWidthCm, float DensityMultiplier)
{
	TArray<FTransform> DebrisTransforms;
	if (RoadCenterline.Num() < 2) return DebrisTransforms;

	const float HalfWidth = RoadWidthCm * 0.5f;

	for (int32 i = 0; i < RoadCenterline.Num() - 1; ++i)
	{
		const FVector Current = RoadCenterline[i];
		const FVector Next = RoadCenterline[i + 1];
		const FVector Forward = (Next - Current).GetSafeNormal();
		const FVector Right = FVector::CrossProduct(Forward, FVector::UpVector).GetSafeNormal();
		const float SegmentLength = FVector::Dist(Current, Next);

		const int32 ItemCount = FMath::CeilToInt((SegmentLength / 180.0f) * DensityMultiplier);

		for (int32 j = 0; j < ItemCount; ++j)
		{
			const float StepAlpha = static_cast<float>(j) / static_cast<float>(FMath::Max(1, ItemCount));
			const FVector BasePos = FMath::Lerp(Current, Next, StepAlpha);

			// Choose Left (-1) or Right (+1) gutter curb
			const float Side = (FMath::FRand() > 0.5f) ? 1.0f : -1.0f;
			const float LateralOffset = (HalfWidth + FMath::FRandRange(15.0f, 90.0f)) * Side;

			FVector FinalLocation = BasePos + (Right * LateralOffset);
			FRotator RandomRotation = FRotator(0.0f, FMath::FRandRange(0.0f, 360.0f), 0.0f);
			FVector RandomScale = FVector(FMath::FRandRange(0.85f, 1.25f));

			DebrisTransforms.Add(FTransform(RandomRotation, FinalLocation, RandomScale));
		}
	}

	return DebrisTransforms;
}
