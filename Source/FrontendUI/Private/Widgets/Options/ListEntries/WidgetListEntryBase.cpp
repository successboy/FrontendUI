// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/ListEntries/WidgetListEntryBase.h"
#include "Widgets/Options/DataObjects/ListDataObjectBase.h"
#include "CommonInputSubsystem.h"
#include "CommonTextBlock.h"
#include "Components/ListView.h"

void UWidgetListEntryBase::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	// The scope needs to be fully qualified for the parent call to the non-UCLASS interface, cannot use super.
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	OnOwningListDataObjectSet(CastChecked<UListDataObjectBase>(ListItemObject));
}

void UWidgetListEntryBase::NativeOnItemSelectionChanged(bool bIsSelected)
{
	// The scope needs to be fully qualified for the parent call to the non-UCLASS interface, cannot use super.
	IUserObjectListEntry::NativeOnItemSelectionChanged(bIsSelected);
	
	BP_OnToggleEntryWidgetHighlightState(bIsSelected);
}

void UWidgetListEntryBase::NativeOnEntryReleased()
{
	// The scope needs to be fully qualified for the parent call to the non-UCLASS interface, cannot use super.
	IUserObjectListEntry::NativeOnEntryReleased();
	
	NativeOnListEntryWidgetHovered(false);
}

FReply UWidgetListEntryBase::NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent)
{
	const UCommonInputSubsystem* InputSubsystem = GetInputSubsystem();
	
	if (InputSubsystem && InputSubsystem->GetCurrentInputType() == ECommonInputType::Gamepad)
	{
		if (const UWidget* FocusWidget = BP_GetWidgetToFocusForGamepad())
		{
			// Convert the local widget pointer to shared ptr, required for shared ref in SetUserFocus.
			if (const TSharedPtr<SWidget> SlateFocusWidget = FocusWidget->GetCachedWidget())
			{
				return FReply::Handled().SetUserFocus(SlateFocusWidget.ToSharedRef());
			}
		}
	}
	
	return Super::NativeOnFocusReceived(InGeometry, InFocusEvent);
}

void UWidgetListEntryBase::OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject)
{
	// Check if a widget is bound to the variable, making it valid.
	if (CommonTextSettingDisplayName)
	{
		CommonTextSettingDisplayName->SetText(InOwningListDataObject->GetDataDisplayName());
	}
	
	// Check if this member function has been bound before.
	if (!InOwningListDataObject->OnListDataChanged.IsBoundToObject(this))
	{
		// Bind the callback once.
		InOwningListDataObject->OnListDataChanged.AddUObject(this, &ThisClass::OnOwningListDataObjectChanged);
	}
	
	if (!InOwningListDataObject->OnDependencyDataChanged.IsBoundToObject(this))
	{
		InOwningListDataObject->OnDependencyDataChanged.AddUObject(this, &ThisClass::OnOwningDependencyObjectChanged);
	}
	
	// Initialize the edit state of the owning widget. 
	OnToggleEditableState(InOwningListDataObject->IsDataCurrentlyEditable());
	
	CachedOwningDataObject = InOwningListDataObject;
}

void UWidgetListEntryBase::OnOwningListDataObjectChanged(UListDataObjectBase* InOwningModifiedObject,
	const EOptionsListDataModifyReason ModifyReason) {}

void UWidgetListEntryBase::OnOwningDependencyObjectChanged(UListDataObjectBase* InOwningModifiedDependency,
	const EOptionsListDataModifyReason ModifyReason)
{
	if (CachedOwningDataObject)
	{
		OnToggleEditableState(CachedOwningDataObject->IsDataCurrentlyEditable());
	}
}
	
void UWidgetListEntryBase::NativeOnListEntryWidgetHovered(const bool& bWasHovered)
{
	BP_OnListEntryWidgetHovered(bWasHovered, GetListItem() ? IsListItemSelected() : false);
	
	if (bWasHovered)
	{
		BP_OnToggleEntryWidgetHighlightState(true);
	}
	else
	{
		BP_OnToggleEntryWidgetHighlightState(GetListItem() && IsListItemSelected() ? true : false);
	}
}

void UWidgetListEntryBase::OnToggleEditableState(const bool bIsEditable)
{
	if (CommonTextSettingDisplayName)
	{
		CommonTextSettingDisplayName->SetIsEnabled(bIsEditable);
	}
}

void UWidgetListEntryBase::SelectThisEntryWidget() const
{
	// Cast the UListViewBase to UListView to gain extra child members.
	CastChecked<UListView>(GetOwningListView())->SetSelectedItem(GetListItem());
}