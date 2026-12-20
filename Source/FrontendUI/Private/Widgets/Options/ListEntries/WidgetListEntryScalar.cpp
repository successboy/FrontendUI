// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/ListEntries/WidgetListEntryScalar.h"
#include "Widgets/Options/DataObjects/ListDataObjectScalar.h"
#include "AnalogSlider.h"

void UWidgetListEntryScalar::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	// ...
	AnalogSliderSetting->OnValueChanged.AddUniqueDynamic(this, &ThisClass::OnSliderValueChanged);
	AnalogSliderSetting->OnMouseCaptureBegin.AddUniqueDynamic(this, &ThisClass::OnSliderMouseCaptureBegin);
}

void UWidgetListEntryScalar::OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject)
{
	Super::OnOwningListDataObjectSet(InOwningListDataObject);
	
	// CastChecked will assert if returning nullptr;
	CachedOwningScalarDataObject = CastChecked<UListDataObjectScalar>(InOwningListDataObject);
	
	// Initialize the numeric text block.
	CommonNumericSettingValue->SetNumericType(CachedOwningScalarDataObject->GetDisplayNumericType());
	CommonNumericSettingValue->FormattingSpecification = CachedOwningScalarDataObject->GetNumericFormattingOptions();
	CommonNumericSettingValue->SetCurrentValue(CachedOwningScalarDataObject->GetCurrentValue());
	
	// Initialize the slider.
	AnalogSliderSetting->SetMinValue(CachedOwningScalarDataObject->GetDisplayValueRange().GetLowerBoundValue());
	AnalogSliderSetting->SetMaxValue(CachedOwningScalarDataObject->GetDisplayValueRange().GetUpperBoundValue());
	AnalogSliderSetting->SetStepSize(CachedOwningScalarDataObject->GetSliderStepSize());
	AnalogSliderSetting->SetValue(CachedOwningScalarDataObject->GetCurrentValue());
}

void UWidgetListEntryScalar::OnOwningListDataObjectChanged(UListDataObjectBase* InOwningModifiedObject,
	const EOptionsListDataModifyReason ModifyReason)
{
	if (CachedOwningScalarDataObject)
	{
		// Cache the current numeric text and slider to the new value.
		CommonNumericSettingValue->SetCurrentValue(CachedOwningScalarDataObject->GetCurrentValue());
		AnalogSliderSetting->SetValue(CachedOwningScalarDataObject->GetCurrentValue());
	}
}

void UWidgetListEntryScalar::OnSliderValueChanged(float InCurrentValue)
{
	if (!CachedOwningScalarDataObject)
	{
		return;
	}
	
	// Indirectly call delegate broadcast from the external ListDataObject.
	CachedOwningScalarDataObject->SetCurrentValueFromSlider(InCurrentValue);
}

void UWidgetListEntryScalar::OnSliderMouseCaptureBegin()
{
	SelectThisEntryWidget();
}