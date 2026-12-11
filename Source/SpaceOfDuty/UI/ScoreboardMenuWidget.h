#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ScoreboardMenuWidget.generated.h"

UCLASS()
class SPACEOFDUTY_API UScoreboardMenuWidget : public UUserWidget
{
	GENERATED_BODY()

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTableWidget> TableWidget;

public:
	UFUNCTION(BlueprintCallable, Category = "Scoreboard")
	void CreateScoreboard();
};
