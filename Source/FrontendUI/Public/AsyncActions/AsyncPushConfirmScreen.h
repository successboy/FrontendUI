// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "FrontendTypes/FrontendEnumTypes.h"

#include "AsyncPushConfirmScreen.generated.h"

class UWidgetActivatableBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPushConfirmScreenDelegate, UWidgetActivatableBase*, PushedWidget);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FConfirmScreenButtonClickedDelegate, EConfirmScreenButtonType, ClickedButtonType);

/**
* 
*/
UCLASS()
class FRONTENDUI_API UAsyncPushConfirmScreen : public UBlueprintAsyncActionBase
{
    GENERATED_BODY()
    
public:
    UPROPERTY(BlueprintAssignable)
    FConfirmScreenButtonClickedDelegate OnButtonClicked;

    UFUNCTION(
        BlueprintCallable,
        Category = "Frontend UI",
        meta = (
            WorldContext = "WorldContextObject",
            HidePin = "WorldContextObject",
            BlueprintInternalUseOnly = "true",
            DisplayName = "Show Confirmation Screen"))
    static UAsyncPushConfirmScreen* PushConfirmScreen(
        const UObject* WorldContextObject,
        const EConfirmScreenType InScreenType,
        const FText InScreenTitle,
        const FText InScreenMsg);
    
    //~ Begin UBlueprintAsyncActionBase interface.
    virtual void Activate() override;
    //~ End UBlueprintAsyncActionBase interface.
    
protected:
    
private:
    TWeakObjectPtr<UWorld> CachedOwningWorld;
    EConfirmScreenType CachedScreenType;
    FText CachedScreenTitle;
    FText CachedScreenMsg;
};