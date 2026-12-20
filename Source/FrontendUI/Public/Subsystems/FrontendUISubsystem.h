// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "FrontendTypes/FrontendEnumTypes.h"

#include "FrontendUISubsystem.generated.h"

class UWidgetPrimaryLayout;
class UWidgetActivatableBase;
class UFrontendCommonButtonBase;
struct FGameplayTag;

enum class EAsyncPushWidgetState : uint8 // Specifies the enum memory size.
{
    OnCreatedBeforePush,
    AfterPush,
};

/** Get the description text from the broadcasting button. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOnButtonTextDescriptionUpdatedDelegate,
    UFrontendCommonButtonBase*,
    BroadcastingButton,
    FText,
    DescriptionText);

/**
* 
*/
UCLASS()
class FRONTENDUI_API UFrontendUISubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
    
public:
    /** Get the description text from the broadcasting button. */
    UPROPERTY(BlueprintAssignable, Category = "Frontend UI")
    FOnButtonTextDescriptionUpdatedDelegate OnButtonTextDescriptionUpdatedDelegate;
    
    UFUNCTION(BlueprintCallable, Category = "Frontend UI")
    void RegisterCreatedPrimaryLayout(UWidgetPrimaryLayout* InCreatedWidget);
    
    static UFrontendUISubsystem* Get(const UObject* WorldContextObject);
    
    /** C++ internal function: allows setting FGameplayTag to const reference for optimization. */
    void PushSoftWidgetToStackAsync_Internal(
        const FGameplayTag& InWidgetStackTag,
        TSoftClassPtr<UWidgetActivatableBase> InSoftWidgetClass,
        TFunction<void(EAsyncPushWidgetState, UWidgetActivatableBase*)> InAsyncPushStateCallback);
    
    /** C++ internal function for displaying a confirmation dialog to the user. */
    void PushConfirmScreenToModalStackAsync(
        const EConfirmScreenType InConfirmScreenType,
        const FText& InScreenTitle,
        const FText& InScreenMsg,
        TFunction<void(EConfirmScreenButtonType)> ButtonClickedCallback);
    
    //~ Begin USubsystem interface.
    virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
    //~ End USubsystem interface.

protected:
    
private:
    /** Marked as transient because value will always be valid at runtime. */
    UPROPERTY(Transient)
    UWidgetPrimaryLayout* CreatedPrimaryLayout;
};