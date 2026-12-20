// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/DataObjects/ListDataObjectString.h"
#include "Widgets/Options/OptionsDataInteractionHelper.h"
#include "FrontendDebugHelper.h"

#define LOCTEXT_NAMESPACE "ListDataObjectString"

void UListDataObjectString::OnDataObjectInitialized()
{
	// Initialize the string value from its first element if data exists.
	if (!AvailableOptions.IsEmpty())
	{
		CurrentStringValue = AvailableOptions[0];
	}
	
	// Override the initialized first element with the saved value. 
	if (HasDefaultValue())
	{
		CurrentStringValue = GetDefaultValueAsString();
	}
	
	// Read from the config-saved string value and use it to set the CurrentStringValue. 
	if (DataDynamicGetter.IsValid())
	{
		if (const FString DynamicGetterString = DataDynamicGetter->GetValueAsString(); !DynamicGetterString.IsEmpty())
		{
			CurrentStringValue = DynamicGetterString;
		}
	}
	
	// Fallback to invalid if the display text was unable to be found from its synced string counterpart.
	if (!TrySetDisplayTextFromStringValue(CurrentStringValue))
	{
		CurrentDisplayText = LOCTEXT("InvalidOption", "Invalid Option");
	}
}

void UListDataObjectString::AddDynamicOption(const FString& InCVarString, const FText& InDisplayText)
{
	// Both parallel type arrays sync indices as new items are added simultaneously.
	AvailableOptions.Add(InCVarString);
	AvailableOptionsDisplayNames.Add(InDisplayText);
}

bool UListDataObjectString::TrySetDisplayTextFromStringValue(const FString& InStringValue)
{	
	const int32 CurrentFoundIndex = AvailableOptions.IndexOfByKey(InStringValue);
	if (AvailableOptionsDisplayNames.IsValidIndex(CurrentFoundIndex))
	{
		// Set the display text from the parallel string array as they are synced from AddDynamicOption.
		CurrentDisplayText = AvailableOptionsDisplayNames[CurrentFoundIndex];
		return true;
	}
	
	return false;
}

void UListDataObjectString::AdvanceToNextOption()
{
	if (AvailableOptions.IsEmpty() || AvailableOptionsDisplayNames.IsEmpty())
	{
		return;
	}
	
	const int32 CurrentOptionIndex = AvailableOptions.IndexOfByKey(CurrentStringValue);
	const int32 NextIndexToDisplay = CurrentOptionIndex + 1;
	
	if (const bool bIsNextIndexValid = AvailableOptions.IsValidIndex(NextIndexToDisplay); bIsNextIndexValid)
	{
		CurrentStringValue = AvailableOptions[NextIndexToDisplay];
	}
	else
	{
		// Rotate back to the first element.
		CurrentStringValue = AvailableOptions[0];
	}
	
	TrySetDisplayTextFromStringValue(CurrentStringValue);
	
	if (DataDynamicSetter.IsValid())
	{
		DataDynamicSetter->SetValueFromString(CurrentStringValue);
		
		// Pass self as the object since it is a child of UListDataObjectBase.
		// Calling notify inside the dynamic delegate check enforces a backed CVar in GameUserSettings;
		// Display text will not change despite valid list data, otherwise.
		NotifyListDataChanged(this);
		
		FrontendDebug::PrintMessage(FString::Printf(
	TEXT("DataDynamicSetter is used. CurrentStringValue=%s"), *CurrentStringValue));
	}
}

void UListDataObjectString::BackToPreviousOption()
{
	if (AvailableOptions.IsEmpty() || AvailableOptionsDisplayNames.IsEmpty())
	{
		return;
	}
	
	const int32 CurrentOptionIndex = AvailableOptions.IndexOfByKey(CurrentStringValue);
	const int32 PreviousIndexToDisplay = CurrentOptionIndex - 1;
		
	if (const bool bIsPreviousIndexValid = AvailableOptions.IsValidIndex(PreviousIndexToDisplay); bIsPreviousIndexValid)
	{
		CurrentStringValue = AvailableOptions[PreviousIndexToDisplay];
	}
	else
	{
		// Rotate back to the last element.
		CurrentStringValue = AvailableOptions.Last();
	}
	
	TrySetDisplayTextFromStringValue(CurrentStringValue);
	
	if (DataDynamicSetter.IsValid())
	{
		DataDynamicSetter->SetValueFromString(CurrentStringValue);
		
		// Pass self as the object since it is a child of UListDataObjectBase.
		// Calling notify inside the dynamic delegate check enforces a backed CVar in GameUserSettings;
		// Display text will not change despite valid list data, otherwise.
		NotifyListDataChanged(this);
		
		FrontendDebug::PrintMessage(FString::Printf(
	TEXT("DataDynamicSetter is used. CurrentStringValue=%s"), *CurrentStringValue));
	}
}

void UListDataObjectString::OnOptionRotated(const FText& InNewSelectedText)
{
	const int32 FoundIndex = AvailableOptionsDisplayNames.IndexOfByPredicate([&InNewSelectedText](const FText& DisplayName)->bool
	{
		return DisplayName.EqualTo(InNewSelectedText);
	});
	
	// Compare the found text array element to the parallel string array element. 
	if (FoundIndex != INDEX_NONE && AvailableOptions.IsValidIndex(FoundIndex))
	{
		CurrentDisplayText = InNewSelectedText;
		CurrentStringValue = AvailableOptions[FoundIndex];
		
		if (DataDynamicSetter.IsValid())
		{
			// Write value to GameUserSettings.
			DataDynamicSetter->SetValueFromString(CurrentStringValue);
			NotifyListDataChanged(this);
			
			FrontendDebug::PrintMessage(FString::Printf(
		TEXT("DataDynamicSetter is used. CurrentStringValue=%s"), *CurrentStringValue));
		}
	}
}

bool UListDataObjectString::TryResetToDefaultValue()
{
	if (HasOverrideValue())
	{
		CurrentStringValue = GetDefaultValueAsString();
		TrySetDisplayTextFromStringValue(CurrentStringValue);
		
		if (DataDynamicSetter.IsValid())
		{
			DataDynamicSetter->SetValueFromString(CurrentStringValue);
			NotifyListDataChanged(this, EOptionsListDataModifyReason::ResetToDefault);
			return true;
		}
	}
	
	return false;
}

bool UListDataObjectString::CanSetToForcedStringValue(const FString& InForcedValue) const
{
	return CurrentStringValue != InForcedValue;
}

void UListDataObjectString::OnSetForcedStringValue(const FString& InForcedValue)
{
	Super::OnSetForcedStringValue(InForcedValue);
	
	CurrentStringValue = InForcedValue;
	TrySetDisplayTextFromStringValue(CurrentStringValue);
	
	if (DataDynamicSetter.IsValid())
	{
		// Update the config variable.
		DataDynamicSetter->SetValueFromString(CurrentStringValue);
		NotifyListDataChanged(this, EOptionsListDataModifyReason::DependencyModified);
	}
}

/////////////////////////////////
// UListDataObjectStringBool
/////////

void UListDataObjectStringBool::TryInitBoolValue()
{
	if (!AvailableOptions.Contains(TrueString))
	{
		AddDynamicOption(TrueString, LOCTEXT("ON", "ON"));
	}
	
	if (!AvailableOptions.Contains(FalseString))
	{
		AddDynamicOption(FalseString, LOCTEXT("OFF", "OFF"));
	}
}

void UListDataObjectStringBool::OnDataObjectInitialized()
{
	// Add values to the string array.
	TryInitBoolValue();
	
	// Super is called after the default string bool values are added to the string array.
	Super::OnDataObjectInitialized();
}

void UListDataObjectStringBool::OverrideDisplayText(const FText& InNewDisplayText, const bool bIsTrueText)
{
	if (bIsTrueText && !AvailableOptions.Contains(TrueString))
	{
		AddDynamicOption(TrueString, InNewDisplayText);
	}
	else if (!bIsTrueText && !AvailableOptions.Contains(FalseString))
	{
		AddDynamicOption(FalseString, InNewDisplayText);
	}
}

void UListDataObjectStringBool::SetStringBoolDefaultValue(const bool bIsTrueString)
{
	if (bIsTrueString)
	{
		SetDefaultValueFromString(TrueString);
	}
	else
	{
		SetDefaultValueFromString(FalseString);
	}
}

/////////////////////////////////
// UListDataObjectStringInteger
/////////
void UListDataObjectStringInteger::AddIntegerOption(const int32 InIntegerValue, const FText& InDisplayText)
{
	// LexToString has same performance result, but usually for generic type metaprogramming for flexibility.
	AddDynamicOption(FString::FromInt(InIntegerValue), InDisplayText);
}

void UListDataObjectStringInteger::OnDataObjectInitialized()
{
	Super::OnDataObjectInitialized();
	
	if (!TrySetDisplayTextFromStringValue(CurrentStringValue))
	{
		// If string getter is -1, set display text to "Custom" to handle unspecified value.
		CurrentDisplayText = LOCTEXT("Custom", "Custom");
	}
}

void UListDataObjectStringInteger::OnEditDependencyChanged(UListDataObjectBase* InModifiedDependencyData,
	const EOptionsListDataModifyReason InModifyReason)
{
	if (DataDynamicGetter.IsValid())
	{
		// Early exit to prevent infinite recursion from delegates re-broadcasting from two-way dependency.
		if (CurrentStringValue == DataDynamicGetter->GetValueAsString())
		{
			return;
		}
		
		// Cache the latest value from the config file via dynamic getter.
		CurrentStringValue = DataDynamicGetter->GetValueAsString();
		
		if (!TrySetDisplayTextFromStringValue(CurrentStringValue))
		{
			// If string getter is -1, set display text to "Custom" to handle unspecified value.
			CurrentDisplayText = LOCTEXT("Custom", "Custom");
		}
		
		NotifyListDataChanged(this, EOptionsListDataModifyReason::DependencyModified);
	}
	
	// Broadcast the delegate.
	Super::OnEditDependencyChanged(InModifiedDependencyData, InModifyReason);
}

#undef LOCTEXT_NAMESPACE