#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TableRowWidget.generated.h"

UCLASS()
class SPACEOFDUTY_API UTableRowWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetRowData(const FText& InUserName, const FText& InUserKills, const FText& InUserDeaths);
	void Table(const FText& InText);
	void SetUserName(const FText& InText);
	void SetUserKills(const FText& InText);
	void SetUserDeaths(const FText& InText);

protected:
	virtual void NativeConstruct() override;

private:
	UPROPERTY(meta = (BindWidget))
	class UHorizontalBox* HorizontalBox;

	UPROPERTY(meta = (BindWidget))
	class UTableCellWidget* UserNameCell;

	UPROPERTY(meta = (BindWidget))
	class UTableCellWidget* UserKillsCell;

	UPROPERTY(meta = (BindWidget))
	class UTableCellWidget* UserDeathCell;
};
