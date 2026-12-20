// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "GameplayTagContainer.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

#include "WidgetPrimaryLayout.generated.h"

class UCommonActivatableWidgetContainerBase;

/**
 * Marking as Abstract: Set to no instantiate directly (requires widget blueprint subclass).
 * DisableDativeTick: Don't tick this widget for optimization.
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UWidgetPrimaryLayout : public UCommonUserWidget
{
	GENERATED_BODY()
	
public:
	UCommonActivatableWidgetContainerBase* GetWidgetStackByTag(const FGameplayTag& InTag) const;
	
protected:
	UFUNCTION(BlueprintCallable, Category = "Frontend UI")
	void RegisterWidgetStack(UPARAM(meta = (Categories = "FrontEnd.WidgetStack")) const FGameplayTag InStackTag, UCommonActivatableWidgetContainerBase* InStack);
	
private:
	UPROPERTY(Transient)
	TMap<FGameplayTag, UCommonActivatableWidgetContainerBase*> RegisteredWidgetStackMap;
};