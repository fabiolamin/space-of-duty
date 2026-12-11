#include "UI/TableRowWidget.h"
#include "TableCellWidget.h"
#include "Components/HorizontalBox.h"

void UTableRowWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SetUserName(FText::FromString(TEXT("BOT")));
	SetUserKills(FText::FromString(TEXT("0")));
	SetUserDeaths(FText::FromString(TEXT("0")));
}

void UTableRowWidget::SetRowData(const FText& InUserName, const FText& InUserKills, const FText& InUserDeaths)
{
	SetUserName(InUserName);
	SetUserKills(InUserKills);
	SetUserDeaths(InUserDeaths);
}

void UTableRowWidget::SetUserName(const FText& InText)
{
	if (UserNameCell)
	{
		UserNameCell->SetText(InText);
	}
}

void UTableRowWidget::SetUserKills(const FText& InText)
{
	if (UserKillsCell)
	{
		UserKillsCell->SetText(InText);
	}
}

void UTableRowWidget::SetUserDeaths(const FText& InText)
{
	if (UserDeathCell)
	{
		UserDeathCell->SetText(InText);
	}
}
