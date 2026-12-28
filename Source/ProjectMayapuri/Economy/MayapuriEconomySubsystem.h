#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MayapuriEconomySubsystem.generated.h"

USTRUCT(BlueprintType)
struct FSafehouseProperty
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName PropertyID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Name;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText LocationZone;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 PurchasePriceRupees = 500000;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 DailyIncomeRupees = 0; // For commercial businesses like dhabas

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsOwned = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCashBalanceChanged, int64, NewBalance);

UCLASS()
class PROJECTMAYAPURI_API UMayapuriEconomySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Hawala / Cash transactions */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Economy")
	bool DeductCash(int64 Amount);

	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Economy")
	void AddCash(int64 Amount);

	/** Safehouse & Property Acquisition */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Economy")
	bool PurchaseProperty(FName PropertyID);

	/** Syndicate Respect */
	UFUNCTION(BlueprintCallable, Category = "Mayapuri|Economy")
	void AddRespect(int32 Amount);

	UFUNCTION(BlueprintPure, Category = "Mayapuri|Economy")
	int64 GetCurrentCash() const { return PlayerCashRupees; }

	UFUNCTION(BlueprintPure, Category = "Mayapuri|Economy")
	int32 GetSyndicateRespect() const { return SyndicateRespect; }

	UPROPERTY(BlueprintAssignable, Category = "Mayapuri|Economy")
	FOnCashBalanceChanged OnCashBalanceChanged;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Economy")
	int64 PlayerCashRupees = 45000; // Starting street cash

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Economy")
	int32 SyndicateRespect = 10; // Street reputation (0 to 100)

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mayapuri|Economy")
	TArray<FSafehouseProperty> PropertiesCatalog;

private:
	void InitializeProperties();
};
