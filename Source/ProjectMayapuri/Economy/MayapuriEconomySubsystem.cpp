#include "Economy/MayapuriEconomySubsystem.h"

void UMayapuriEconomySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	InitializeProperties();
}

void UMayapuriEconomySubsystem::InitializeProperties()
{
	FSafehouseProperty DharaviRoom;
	DharaviRoom.PropertyID = FName("PROP_DHARAVI_ROOM");
	DharaviRoom.Name = FText::FromString(TEXT("Dharavi Chawl Single Room"));
	DharaviRoom.LocationZone = FText::FromString(TEXT("Dharavi Leather District"));
	DharaviRoom.PurchasePriceRupees = 150000;
	DharaviRoom.DailyIncomeRupees = 0;
	DharaviRoom.bIsOwned = true; // Starter safehouse
	PropertiesCatalog.Add(DharaviRoom);

	FSafehouseProperty HighwayDhaba;
	HighwayDhaba.PropertyID = FName("PROP_NH48_DHABA");
	HighwayDhaba.Name = FText::FromString(TEXT("Sher-e-Punjab Highway Dhaba"));
	HighwayDhaba.LocationZone = FText::FromString(TEXT("NH-48 Corridor"));
	HighwayDhaba.PurchasePriceRupees = 1800000;
	HighwayDhaba.DailyIncomeRupees = 22000; // Generates passive laundering income
	DharaviRoom.bIsOwned = false;
	PropertiesCatalog.Add(HighwayDhaba);

	FSafehouseProperty WorliPenthouse;
	WorliPenthouse.PropertyID = FName("PROP_WORLI_PENTHOUSE");
	WorliPenthouse.Name = FText::FromString(TEXT("The Sea Link Glass Penthouse"));
	WorliPenthouse.LocationZone = FText::FromString(TEXT("Worli Sea Face"));
	WorliPenthouse.PurchasePriceRupees = 12000000;
	WorliPenthouse.DailyIncomeRupees = 0;
	WorliPenthouse.bIsOwned = false;
	PropertiesCatalog.Add(WorliPenthouse);
}

bool UMayapuriEconomySubsystem::DeductCash(int64 Amount)
{
	if (Amount <= 0) return true;
	if (PlayerCashRupees >= Amount)
	{
		PlayerCashRupees -= Amount;
		OnCashBalanceChanged.Broadcast(PlayerCashRupees);
		return true;
	}
	return false;
}

void UMayapuriEconomySubsystem::AddCash(int64 Amount)
{
	if (Amount > 0)
	{
		PlayerCashRupees += Amount;
		OnCashBalanceChanged.Broadcast(PlayerCashRupees);
	}
}

bool UMayapuriEconomySubsystem::PurchaseProperty(FName PropertyID)
{
	for (FSafehouseProperty& Prop : PropertiesCatalog)
	{
		if (Prop.PropertyID == PropertyID && !Prop.bIsOwned)
		{
			if (DeductCash(Prop.PurchasePriceRupees))
			{
				Prop.bIsOwned = true;
				AddRespect(15);
				return true;
			}
		}
	}
	return false;
}

void UMayapuriEconomySubsystem::AddRespect(int32 Amount)
{
	SyndicateRespect = FMath::Clamp(SyndicateRespect + Amount, 0, 100);
}
