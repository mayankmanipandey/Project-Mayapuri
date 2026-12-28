#include "UI/MayapuriHUDWidget.h"

void UMayapuriHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void UMayapuriHUDWidget::SetWantedLevel(int32 Stars, bool bActivelySpotted)
{
	CurrentWantedStars = FMath::Clamp(Stars, 0, 5);
	bIsEvadingPoliceSearch = !bActivelySpotted && (CurrentWantedStars > 0);
}

void UMayapuriHUDWidget::UpdateVehicleTelemetry(float SpeedKmh, float RpmNormalized, int32 Gear, float FuelLevel)
{
	DisplaySpeedKmh = FMath::FInterpTo(DisplaySpeedKmh, SpeedKmh, GetWorld()->GetDeltaSeconds(), 15.0f);
	CurrentGear = Gear;
}

void UMayapuriHUDWidget::UpdateFareMeter(bool bMeterActive, float InFareRupees, bool bNightTariff)
{
	bShowFareMeter = bMeterActive;
	FareRupees = InFareRupees;
	bIsNightTariffActive = bNightTariff;
}

void UMayapuriHUDWidget::TuneToNextRadioStation()
{
	uint8 NextVal = (static_cast<uint8>(ActiveRadioStation) + 1) % 5;
	SetRadioStation(static_cast<EMayapuriRadioStation>(NextVal));
}

void UMayapuriHUDWidget::SetRadioStation(EMayapuriRadioStation Station)
{
	ActiveRadioStation = Station;
	RefreshRadioMetadata();
}

void UMayapuriHUDWidget::RefreshRadioMetadata()
{
	switch (ActiveRadioStation)
	{
	case EMayapuriRadioStation::Off:
		CurrentTrackInfo.StationName = FText::FromString(TEXT("Radio Off"));
		CurrentTrackInfo.TrackTitle = FText::GetEmpty();
		CurrentTrackInfo.ArtistName = FText::GetEmpty();
		break;

	case EMayapuriRadioStation::MayapuriMirchi98_3:
		CurrentTrackInfo.StationName = FText::FromString(TEXT("Mayapuri Mirchi 98.3 FM"));
		CurrentTrackInfo.TrackTitle = FText::FromString(TEXT("Kalyug Dhadak"));
		CurrentTrackInfo.ArtistName = FText::FromString(TEXT("DJ Khiladi & Vishal Dadlani"));
		break;

	case EMayapuriRadioStation::AakashwaniLocal102_4:
		CurrentTrackInfo.StationName = FText::FromString(TEXT("Aakashwani Local 102.4 FM"));
		CurrentTrackInfo.TrackTitle = FText::FromString(TEXT("Zindagi Ek Safar (Remastered)"));
		CurrentTrackInfo.ArtistName = FText::FromString(TEXT("Kishore Kumar"));
		break;

	case EMayapuriRadioStation::DharaviUnderground92_7:
		CurrentTrackInfo.StationName = FText::FromString(TEXT("Dharavi Underground 92.7 FM"));
		CurrentTrackInfo.TrackTitle = FText::FromString(TEXT("Gully Ka Baap"));
		CurrentTrackInfo.ArtistName = FText::FromString(TEXT("MC Kaala & Dope Rap Collective"));
		break;

	case EMayapuriRadioStation::PradeshNews24Live:
		CurrentTrackInfo.StationName = FText::FromString(TEXT("Pradesh News 24 (Live)"));
		CurrentTrackInfo.TrackTitle = FText::FromString(TEXT("BREAKING: High Alert across Sea Link!"));
		CurrentTrackInfo.ArtistName = FText::FromString(TEXT("Special Crime Desk"));
		break;
	}
}
