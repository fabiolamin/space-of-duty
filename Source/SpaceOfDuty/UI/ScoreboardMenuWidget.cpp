#include "UI/ScoreboardMenuWidget.h"
#include "TableWidget.h"

void UScoreboardMenuWidget::CreateScoreboard()
{
	TableWidget->AddRow(FText::FromString(TEXT("Player1")), FText::FromString(TEXT("10")), FText::FromString(TEXT("5")));
	TableWidget->AddRow(FText::FromString(TEXT("Player2")), FText::FromString(TEXT("15")), FText::FromString(TEXT("3")));
	TableWidget->AddRow(FText::FromString(TEXT("Player3")), FText::FromString(TEXT("8")), FText::FromString(TEXT("7")));
	TableWidget->AddRow(FText::FromString(TEXT("Player4")), FText::FromString(TEXT("12")), FText::FromString(TEXT("4")));
	TableWidget->AddRow(FText::FromString(TEXT("Player5")), FText::FromString(TEXT("20")), FText::FromString(TEXT("2")));
	TableWidget->AddRow(FText::FromString(TEXT("Player6")), FText::FromString(TEXT("5")), FText::FromString(TEXT("10")));
}
