// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "GameplayTagContainer.h"

#include "AsyncPushSoftWidget.generated.h"

class UWidgetActivatableBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPushSoftWidgetDelegate, UWidgetActivatableBase*, PushedWidget);

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UAsyncPushSoftWidget : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()
    
public:
    UPROPERTY(BlueprintAssignable, Category = "Frontend UI")
    FOnPushSoftWidgetDelegate OnWidgetCreatedBeforePush;
    
    UPROPERTY(BlueprintAssignable, Category = "Frontend UI")
    FOnPushSoftWidgetDelegate OnWidgetCreatedAfterPush;
    
    UFUNCTION(
        BlueprintCallable,
        Category = "Frontend UI",
        meta = (
            WorldContext = "WorldContextObject",
            HidePin = "WorldContextObject",
            BlueprintInternalUseOnly = "true",
            DisplayName = "Push Soft Widget to Widget Stack"))
    static UAsyncPushSoftWidget* PushSoftWidget(
        const UObject* WorldContextObject,
        APlayerController* OwningPlayerController,
        const TSoftClassPtr<UWidgetActivatableBase> InSoftWidgetClass,
        UPARAM(meta = (Categories = "FrontEnd.WidgetStack")) const FGameplayTag InWidgetStackTag,
        const bool bFocusOnNewlyPushedWidget = true);
    
    //~ Begin UBlueprintAsyncActionBase interface.
    virtual void Activate() override;
    //~ End UBlueprintAsyncActionBase interface.
    
protected:

private:
    // Caches for parameter list in PushSoftWidget().
    TWeakObjectPtr<UWorld> CachedOwningWorld;
    TWeakObjectPtr<APlayerController> CachedOwningPlayer;
    TSoftClassPtr<UWidgetActivatableBase> CachedSoftWidgetClass;
    FGameplayTag CachedWidgetStackTag;
    bool bCachedFocusOnNewlyPushedWidget = false;
};