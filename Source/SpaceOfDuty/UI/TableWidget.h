#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TableWidget.generated.h"

UCLASS()
class SPACEOFDUTY_API UTableWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void AddRow(const FText& InUserName, const FText& InUserKills, const FText& InUserDeaths);
	void ClearRows();

protected:
	virtual void NativeConstruct() override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Table")
	TSubclassOf<class UTableRowWidget> RowWidgetClass;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UVerticalBox> VerticalBox;

	TArray<TObjectPtr< class UTableRowWidget>> RowWidgets;
};
