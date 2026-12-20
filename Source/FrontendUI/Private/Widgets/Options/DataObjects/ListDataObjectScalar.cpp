// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/DataObjects/ListDataObjectScalar.h"
#include "Widgets/Options/OptionsDataInteractionHelper.h"

FCommonNumberFormattingOptions UListDataObjectScalar::NoDecimal()
{
	FCommonNumberFormattingOptions FormatOptions;
	FormatOptions.MaximumFractionalDigits = 0;
	
	return FormatOptions;
}

FCommonNumberFormattingOptions UListDataObjectScalar::WithDecimal(const int32 InNumFractionalDigits)
{
	FCommonNumberFormattingOptions FormatOptions;
	FormatOptions.MaximumFractionalDigits = InNumFractionalDigits;
	
	return FormatOptions;
}

float UListDataObjectScalar::GetCurrentValue() const
{
	if (DataDynamicGetter)
	{
		// The InputRange for the visual UI element should be within the ClampedValueRange.
		return FMath::GetMappedRangeValueClamped(
			ClampedValueRange,
			DisplayValueRange,
			StringToFloat(DataDynamicGetter->GetValueAsString()));
	}
	
	return 0.0f;
}

float UListDataObjectScalar::StringToFloat(const FString& InString) const
{
	float OutFloat = 0.0f;
	LexFromString(OutFloat, *InString);
	
	return OutFloat;
}

void UListDataObjectScalar::SetCurrentValueFromSlider(float InNewValue)
{
	// Inherited parent member variable.
	if (DataDynamicSetter.IsValid())
	{
		const float ClampedValue = FMath::GetMappedRangeValueClamped(
			DisplayValueRange,
			ClampedValueRange,
			InNewValue);
		DataDynamicSetter->SetValueFromString(LexToString(ClampedValue));
		NotifyListDataChanged(this);
	}
}

bool UListDataObjectScalar::HasOverrideValue() const
{
	if (HasDefaultValue() && DataDynamicGetter.IsValid())
	{
		const float DefaultValue = StringToFloat(GetDefaultValueAsString());
		const float CurrentValue = StringToFloat(DataDynamicGetter->GetValueAsString());
		
		return !FMath::IsNearlyEqual(CurrentValue, DefaultValue, 0.01f);
	}
	
	return false;
}
bool UListDataObjectScalar::TryResetToDefaultValue()
{
	if (HasOverrideValue())
	{
		if (DataDynamicSetter.IsValid())
		{
			DataDynamicSetter->SetValueFromString(GetDefaultValueAsString());
			
			NotifyListDataChanged(this, EOptionsListDataModifyReason::ResetToDefault);
			
			return true;
		}
	}
	
	return false;
}

void UListDataObjectScalar::OnEditDependencyChanged(UListDataObjectBase* InModifiedDependencyData,
	const EOptionsListDataModifyReason InModifyReason)
{
	NotifyListDataChanged(this, EOptionsListDataModifyReason::DependencyModified);
	
	// Broadcast the delegate.
	Super::OnEditDependencyChanged(InModifiedDependencyData, InModifyReason);
}