// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "WidgetOptionsDetailsView.generated.h"

class UCommonTextBlock;
class UCommonLazyImage;
class UCommonRichTextBlock;
class UListDataObjectBase;

/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UWidgetOptionsDetailsView : public UUserWidget
{
	GENERATED_BODY()
	
public:
	/**
	 * Cannot be const since callers cannot switch to const qualified;
	 * UListDataObjectBase* is non-const so that state writing (non-const) callers can call it.
	 */
	void UpdateDetailsViewInfo(UListDataObjectBase* InDataObject,
		const FString& InEntryWidgetClassName = FString());
	
	/** Hide/clear all details view elements. */
	void ClearDetailsViewInfo() const;
	
protected:
	//~ Begin UUserWidget interface.
	virtual void NativeOnInitialized() override;
	//~ End UUserWidget interface.
	
private:
	//////////////////////
	// Bound Widgets
	//////
	UPROPERTY(meta = (BindWidget))
	UCommonTextBlock* CommonTextBlockTitle;
	
	UPROPERTY(meta = (BindWidget))
	UCommonLazyImage* CommonLazyImageDescription;
	
	UPROPERTY(meta = (BindWidget))
	UCommonRichTextBlock* CommonRichTextBlockDescription;
	
	UPROPERTY(meta = (BindWidget))
	UCommonRichTextBlock* CommonRichTextBlockDynamicDetails;
	
	UPROPERTY(meta = (BindWidget))
	UCommonRichTextBlock* CommonRichTextBlockDisabledReason;
	//////////////////////
};