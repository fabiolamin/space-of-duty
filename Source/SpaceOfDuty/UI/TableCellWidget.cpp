#include "UI/TableCellWidget.h"
#include "Components/TextBlock.h"

void UTableCellWidget::SetText(const FText& InText)
{
	if (TextBlock)
	{
		TextBlock->SetText(InText);
	}
}

void UTableCellWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SetText(FText::FromString(TEXT("BOT")));
}
