// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "WidgetActivatableBase.h"
#include "FrontendTypes/FrontendEnumTypes.h"

#include "WidgetConfirmScreen.generated.h"

class UCommonTextBlock;
class UDynamicEntryBox;

USTRUCT(BlueprintType)
struct FConfirmScreenButtonInfo
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintType)
	EConfirmScreenButtonType ConfirmScreenButtonType = EConfirmScreenButtonType::Unknown;
	
	UPROPERTY(EditAnywhere, BlueprintType)
	FText ButtonTextToDisplay;
};

/**
 * Internal runtime C++ class which will be instantiated in code, not subclassed by a blueprint asset.
 * Variables are marked as Transient as they are temporarily set and accessed at runtime-only.
 */
UCLASS()
class FRONTENDUI_API UConfirmedScreenInfoObject : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(Transient)
	FText ScreenTitle;
	
	UPROPERTY(Transient)
	FText ScreenMessage;
	
	UPROPERTY(Transient)
	TArray<FConfirmScreenButtonInfo> AvailableScreenButtons;
	
	/** Creates a confirm screen with OK button and confirmation message. */
	static UConfirmedScreenInfoObject* CreateOkScreen(const FText& InScreenTitle, const FText& InScreenMsg);
	
	/** Creates a confirm screen with Yes/No buttons and status message. */
	static UConfirmedScreenInfoObject* CreateYesNoScreen(const FText& InScreenTitle, const FText& InScreenMsg);
	
	/** Creates a confirm screen with OK/Cancel buttons and status message. */
	static UConfirmedScreenInfoObject* CreateOkCancelScreen(const FText& InScreenTitle, const FText& InScreenMsg);
	
protected:
	
private:
	
};

/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UWidgetConfirmScreen : public UWidgetActivatableBase
{
	GENERATED_BODY()
	
public:
	/** Notify the caller to the clicked button. Gets called outside the class when this widget is constructed,
	 * before pushing to the modal stack. */
	void InitConfirmScreen(const UConfirmedScreenInfoObject* InScreenInfoObject,
		TFunction<void(EConfirmScreenButtonType)> ClickedButtonCallback);

protected:
	//~ Begin UCommonActivatableWidget interface.
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	//~ End UCommonActivatableWidget interface.
	
private:
	UPROPERTY(meta = (BindWidget))
	UCommonTextBlock* CommonTextBlockTitle;
	
	UPROPERTY(meta = (BindWidget))
	UCommonTextBlock* CommonTextBlockMessage;
	
	UPROPERTY(meta = (BindWidget))
	UDynamicEntryBox* DynamicEntryBoxButtons;
};