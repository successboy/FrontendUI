// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/WidgetActivatableBase.h"
#include "CommonInputTypeEnum.h"

#include "WidgetKeyRemapScreen.generated.h"

class UCommonRichTextBlock;
class FKeyRemapScreenInputPreprocessor;

/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UWidgetKeyRemapScreen : public UWidgetActivatableBase
{
	GENERATED_BODY()
	
public:
	void SetDesiredInputTypeToFilter(const ECommonInputType InDesiredInputType)
	{ CachedDesiredInputType = InDesiredInputType; }
	
	DECLARE_DELEGATE_OneParam(FOnKeyRemapScreenKeyPressedDelegate, const FKey& /*PressedKey*/)
	FOnKeyRemapScreenKeyPressedDelegate OnKeyRemapScreenKeyPressed;
	
	DECLARE_DELEGATE_OneParam(FOnKeyRemapScreenKeySelectCanceledDelegate, const FString& /*CanceledReason*/)
	FOnKeyRemapScreenKeySelectCanceledDelegate OnKeyRemapScreenKeySelectCanceled;
	
protected:
	//~ Begin UCommonActivatableWidget interface.
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override; // Called when the options screen is exited.
	//~ End UCommonActivatableWidget interface.
	
private:
	////////////////////////////////////
	// Bound Widgets
	//////
	/** Displays the remap message to the user. */
	UPROPERTY(meta = (BindWidget))
	UCommonRichTextBlock* CommonRichTextRemapMessage;
	///////////////////////////////////////
	
	TSharedPtr<FKeyRemapScreenInputPreprocessor> CachedInputPreprocessor;
	ECommonInputType CachedDesiredInputType;
	
	/** Callback function for FOnInputPreprocessorKeyPressedDelegate delegate binding. */
	void OnValidKeyPressDetected(const FKey& PressedKey);
	
	/** Callback function for FOnInputPreprocessorKeySelectCanceledDelegate delegate binding. */
	void OnKeySelectCanceled(const FString& CanceledReason);
	
	/**
	 * Delay a tick to ensure input key is captured before
	 * calling PreDeactivateCallback and deactivating the widget.
	 */
	void RequestDeactivateWidget(TFunction<void()> PreDeactivateCallback);
};