// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/DataObjects/ListDataObjectBase.h"
#include "FrontendSettings/FrontendGameUserSettings.h"

void UListDataObjectBase::InitDataObject()
{
	OnDataObjectInitialized();
}

void UListDataObjectBase::OnDataObjectInitialized() {}

void UListDataObjectBase::NotifyListDataChanged(UListDataObjectBase* InModifiedData,
	const EOptionsListDataModifyReason InModifyReason)
{
	OnListDataChanged.Broadcast(InModifiedData, InModifyReason);
	
	if (bShouldApplyChangeImmediately)
	{
		UFrontendGameUserSettings::Get()->ApplySettings(true);
	}
}

void UListDataObjectBase::AddEditCondition(const FOptionsDataEditConditionDescriptor& InEditCondition)
{
	EditConditionDescriptors.Add(InEditCondition);
}

void UListDataObjectBase::AddEditDependencyData(UListDataObjectBase* InDependencyData)
{
	if (!InDependencyData->OnListDataChanged.IsBoundToObject(this))
	{
		InDependencyData->OnListDataChanged.AddUObject(this, &ThisClass::OnEditDependencyChanged);
	}
}

void UListDataObjectBase::OnEditDependencyChanged(UListDataObjectBase* InModifiedDependencyData,
	const EOptionsListDataModifyReason InModifyReason)
{
	OnDependencyDataChanged.Broadcast(InModifiedDependencyData, InModifyReason);
}

bool UListDataObjectBase::IsDataCurrentlyEditable()
{
	// No conditions mean the setting is always editable.
	bool bIsEditable = true;
	
	FString CachedDisabledRichReason;
	
	for (const auto& EditCondition : EditConditionDescriptors)
	{
		// Continue on invalid edit condition or pre-met condition.
		if (!EditCondition.IsValid() || EditCondition.IsEditConditionMet())
		{
			continue;
		}
		
		// Edit condition is valid but its conditions are unmet.
		bIsEditable = false;
		CachedDisabledRichReason.Append(EditCondition.GetDisabledRichReason());
		SetDisabledRichText(FText::FromString(CachedDisabledRichReason));
		
		if (EditCondition.HasForcedStringValue())
		{
			const FString ForcedStringValue = EditCondition.GetDisabledForcedStringValue();
			
			// If the current data object value can be set to the forced value.
			if (CanSetToForcedStringValue(ForcedStringValue))
			{
				OnSetForcedStringValue(ForcedStringValue);
			}
		}
	}
	
	// False if any edit condition in the array has unmet conditions.
	return bIsEditable;
}