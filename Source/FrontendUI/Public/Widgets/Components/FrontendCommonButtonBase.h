// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"

#include "FrontendCommonButtonBase.generated.h"

class UCommonTextBlock;
class UCommonLazyImage;

#define LOCTEXT_NAMESPACE "UFrontendCommonButtonBase"

/**
 * This class will not be instantiated directly and instead subclassed in a Widget Blueprint asset;
 * (Abstract, BlueprintType, DisableNativeTick specifiers).
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick, AutoExpandCategories = "Frontend UI | Button"))
class FRONTENDUI_API UFrontendCommonButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()
	
public:
	////////////////////////////////////
	// Bound Widgets
	//////
	
	UPROPERTY(meta = (BindWidgetOptional))
	UCommonTextBlock* CommonTextBlockButtonText;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional, AllowPrivateAccess = "true"))
	UCommonLazyImage* CommonLazyImageButton;
	//////
	
	//** Text to display in the button. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Frontend UI | Button", meta = (AllowPrivateAccess = "true"))
	FText ButtonDisplayText = LOCTEXT("ButtonText", "Button Text");
	
	/** Convert casing to upper-case. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Frontend UI | Button", meta = (AllowPrivateAccess = "true"))
	bool bUseUpperCaseForButtonText = false;
	
	/** Descriptive text to display for the button. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Frontend UI | Button", meta = (AllowPrivateAcces = "true"))
	FText ButtonDescriptionText; // Default value is empty as it is optional and empty-checked in code.
	
	/** Setter for custom button text. */
	UFUNCTION(BlueprintCallable, Category = "Frontend UI | Button")
	void SetButtonText(const FText InText);
	
	/** Getter for custom button text. */
	UFUNCTION(BlueprintCallable, Category = "Frontend UI | Button")
	FText GetButtonDisplayText() const;
	
	UFUNCTION(BlueprintCallable)
	void SetButtonDisplayImage(const FSlateBrush& InBrush);
	
protected:

private:
	//~ Begin UserWidget interface.
	virtual void NativePreConstruct() override;
	//~ End UserWidget interface.
	
	//~ Begin UCommonButtonBase interface.
	virtual void NativeOnCurrentTextStyleChanged() override;
	virtual void NativeOnHovered() override;
	virtual void NativeOnUnhovered() override;
	//~ End UCommonButtonBase interface.
};

#undef LOCTEXT_NAMESPACE