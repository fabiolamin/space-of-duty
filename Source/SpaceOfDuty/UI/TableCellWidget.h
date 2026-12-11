#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TableCellWidget.generated.h"

UCLASS()
class SPACEOFDUTY_API UTableCellWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetText(const FText& InText);

protected:
	virtual void NativeConstruct() override;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UScaleBox> TextScaleBox;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TextBlock;
};
