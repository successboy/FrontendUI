// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ListDataObjectValue.h"
#include "CommonNumericTextBlock.h"

#include "ListDataObjectScalar.generated.h"

/**
 * The class is marked as Abstract as it should always be subclassed from an asset and not instantiated directly.
 */
UCLASS()
class FRONTENDUI_API UListDataObjectScalar : public UListDataObjectValue
{
	GENERATED_BODY()
	
public:
	// TODO: Remove (unused). This is the wrong pattern for internal C++ clamps.
	UPROPERTY(BlueprintType, meta = (ClampMin = "0.0", UIMin = "0.0", ClampMax = "1.0", UIMax = "1.0"))
	float TestScalarValue = 0.0f;
	
	LIST_DATA_ACCESSOR(TRange<float>, DisplayValueRange)
	LIST_DATA_ACCESSOR(TRange<float>, ClampedValueRange)
	LIST_DATA_ACCESSOR(float, SliderStepSize)
	LIST_DATA_ACCESSOR(ECommonNumericType, DisplayNumericType)
	LIST_DATA_ACCESSOR(FCommonNumberFormattingOptions, NumericFormattingOptions)
	
	////////////////
	// Static helper functions to quickly retrieve a formatting option preset struct.
	////
	/** Convert decimal to whole number representation by rounding from the nearest half fractional number. */
	static FCommonNumberFormattingOptions NoDecimal();
	
	/** Get the decimal representation of the number at the specified precision of fractional digits. */
	static FCommonNumberFormattingOptions WithDecimal(const int32 InNumFractionalDigits);
	
	/** Gets the current value of the scalar data object as a mapped range clamp from GameUserSettings. */
	float GetCurrentValue() const;
	////////////////
	
	/** Syncs the current value of the internal data to the current UI slider state. */
	void SetCurrentValueFromSlider(float InNewValue);

protected:

private:
	/** Used to display the cosmetic value range in the UI. */
	TRange<float> DisplayValueRange = TRange<float>(0.0f, 1.0f);
	
	/** Used to set the value range in the config. */
	TRange<float> ClampedValueRange = TRange<float>(0.0f, 1.0f);
	
	float SliderStepSize = 0.1f;
	ECommonNumericType DisplayNumericType = ECommonNumericType::Number;
	FCommonNumberFormattingOptions NumericFormattingOptions;
	
	//~ Begin UListDataObjectBase interface.
	virtual bool HasOverrideValue() const override;
	virtual bool TryResetToDefaultValue() override;
	virtual void OnEditDependencyChanged(UListDataObjectBase* InModifiedDependencyData,
		const EOptionsListDataModifyReason InModifyReason = EOptionsListDataModifyReason::DirectlyModified) override;
	//~ End UListDataObjectBase interface.
	
	float StringToFloat(const FString& InString) const;
};
