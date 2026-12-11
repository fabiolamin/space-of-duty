#include "UI/TableWidget.h"
#include "TableRowWidget.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"

void UTableWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UTableWidget::AddRow(const FText& InUserName, const FText& InUserKills, const FText& InUserDeaths)
{
	if (!IsValid(RowWidgetClass) || !IsValid(VerticalBox))
	{
		return;
	}

	UTableRowWidget* RowWidget = CreateWidget<UTableRowWidget>(this, RowWidgetClass);
	if (!IsValid(RowWidget))
	{
		return;
	}

	RowWidget->SetRowData(InUserName, InUserKills, InUserDeaths);
	UPanelSlot* PanelSlot = VerticalBox->AddChild(RowWidget);

	if (UVerticalBoxSlot* VerticalSlot = Cast<UVerticalBoxSlot>(PanelSlot))
	{
		VerticalSlot->SetPadding(FMargin(0.f,10,0.f,10));
		VerticalSlot->SetSize(ESlateSizeRule::Fill);
	}

	RowWidgets.Add(RowWidget);
}

void UTableWidget::ClearRows()
{
	RowWidgets.Empty();
}
