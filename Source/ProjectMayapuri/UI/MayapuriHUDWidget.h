#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MayapuriHUDWidget.generated.h"

UENUM(BlueprintType)
enum class EMayapuriRadioStation : uint8
{
	Off,
	MayapuriMirchi98_3,    // Bollywood, high-octane tracks & masala ads
	AakashwaniLocal102_4,  // Retro golden era classics & cricket updates
	DharaviUnderground92_7,// Raw gully rap & street hip-hop
	PradeshNews24Live      // Dynamic news reporting player actions
};

USTRUCT(BlueprintType)
struct FMayapuriRadioTrackInfo
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FText StationName;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FText TrackTitle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FText ArtistName;
};

UCLASS(Abstract)
class PROJECTMAYAPURI_API UMayapuriHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Police Heat display */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|HUD")
	void SetWantedLevel(int32 Stars, bool bActivelySpotted);

	/** Vehicle Cockpit & Taxi Meter */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|HUD")
	void UpdateVehicleTelemetry(float SpeedKmh, float RpmNormalized, int32 Gear, float FuelLevel);

	UFUNCTION(BlueprintCallable, Category = "Mayapuri|HUD")
	void UpdateFareMeter(bool bMeterActive, float CurrentFareRupees, bool bNightTariff);

	/** In-Car Radio Tuner */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Radio")
	void TuneToNextRadioStation();

	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Radio")
	void SetRadioStation(EMayapuriRadioStation Station);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Heat")
	int32 CurrentWantedStars = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Heat")
	bool bIsEvadingPoliceSearch = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Telemetry")
	float DisplaySpeedKmh = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Telemetry")
	int32 CurrentGear = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Meter")
	bool bShowFareMeter = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Meter")
	float FareRupees = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Meter")
	bool bIsNightTariffActive = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Radio")
	EMayapuriRadioStation ActiveRadioStation = EMayapuriRadioStation::MayapuriMirchi98_3;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Radio")
	FMayapuriRadioTrackInfo CurrentTrackInfo;

private:
	void RefreshRadioMetadata();
};
