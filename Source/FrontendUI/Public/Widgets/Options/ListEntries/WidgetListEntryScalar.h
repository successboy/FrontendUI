// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "WidgetListEntryBase.h"

#include "WidgetListEntryScalar.generated.h"

class UCommonNumericTextBlock;
class UAnalogSlider;
class UListDataObjectScalar;

/**
 * The class is marked as Abstract as it should always be subclassed from an asset and not instantiated directly.
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UWidgetListEntryScalar : public UWidgetListEntryBase
{
	GENERATED_BODY()
	
public:

protected:
	//~ Begin UUserWidget interface.
	virtual void NativeOnInitialized() override;
	//~ End UUserWidget interface.
	
	//~ Begin UWidgetListEntryBase interface.
	virtual void OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject) override;
	virtual void OnOwningListDataObjectChanged(UListDataObjectBase* InOwningModifiedObject,
		const EOptionsListDataModifyReason ModifyReason) override;
	//~ End UWidgetListEntryBase interface.

private:
	
	////////////////////////////////////
	// Bound Widgets
	//////
	/** The text defining the setting for the scalar value. */
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UCommonNumericTextBlock* CommonNumericSettingValue;
	
	/** The analog slider element for changing the scalar value. */
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UAnalogSlider* AnalogSliderSetting;
	
	////////////////////////////////////
	
	UPROPERTY(Transient)
	UListDataObjectScalar* CachedOwningScalarDataObject;
	
	/**
	 * Callback to sync slider change to the current internal value for UI updates.
	 * Marked as BlueprintCallable for optional graph event access (good for delegates).
	 */
	UFUNCTION(BlueprintCallable)
	void OnSliderValueChanged(float InCurrentValue);

	/** Callback to sync slider mouse capture for UI updates. */
	UFUNCTION(BlueprintCallable)
	void OnSliderMouseCaptureBegin();
};
