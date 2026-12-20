// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/OptionsDataInteractionHelper.h"
#include "FrontendSettings/FrontendGameUserSettings.h"

FOptionsDataInteractionHelper::FOptionsDataInteractionHelper(const FString& InGetterOrSetterFuncPath)
	: CachedDynamicFunctionPath(InGetterOrSetterFuncPath)
{
	CachedWeakGameUserSettings = UFrontendGameUserSettings::Get();
}

FString FOptionsDataInteractionHelper::GetValueAsString() const
{
	FString OutValueString;
	
	// Deference the weak pointer into a raw pointer with the .Get() native helper.
	PropertyPathHelpers::GetPropertyValueAsString(
		CachedWeakGameUserSettings.Get(),
		CachedDynamicFunctionPath,
		OutValueString);
	
	return OutValueString;
}

void FOptionsDataInteractionHelper::SetValueFromString(const FString& InValueString) const
{
	PropertyPathHelpers::SetPropertyValueFromString(
		CachedWeakGameUserSettings.Get(),
		CachedDynamicFunctionPath,
		InValueString);
}
