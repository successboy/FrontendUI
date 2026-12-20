// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/ListEntries/WidgetListEntryString.h"
#include "Widgets/Options/DataObjects/ListDataObjectString.h"
#include "Widgets/Components/FrontendCommonRotator.h"
#include "Widgets/Components/FrontendCommonButtonBase.h"
#include "CommonInputSubsystem.h"

void UWidgetListEntryString::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	// Bind callbacks to inherited OnClicked delegate using AddUObject.
	CommonButtonPrevious->OnClicked().AddUObject(this, &ThisClass::OnPreviousOptionButtonClicked);
	CommonButtonNext->OnClicked().AddUObject(this, &ThisClass::OnNextOptionButtonClicked);
	
	// Bind the rotator clicked delegate to a lambda which calls the inherited selection helper.
	CommonRotatorAvailableOptions->OnClicked().AddLambda([this](){ SelectThisEntryWidget(); });
	CommonRotatorAvailableOptions->OnRotatedEvent.AddUObject(this, &ThisClass::OnOptionButtonRotated);
}

void UWidgetListEntryString::OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject)
{
	Super::OnOwningListDataObjectSet(InOwningListDataObject);
	
	// Cache the string data object. CastChecked() Will assert if cast fails.
	CachedOwningStringDataObject = CastChecked<UListDataObjectString>(InOwningListDataObject);
	
	CommonRotatorAvailableOptions->PopulateTextLabels(CachedOwningStringDataObject->
		GetAvailableOptionsDisplayNames());
	
	// Set initial text content of the common rotator each time an option tab changes.
	CommonRotatorAvailableOptions->SetSelectedOptionByText(CachedOwningStringDataObject->GetCurrentDisplayText());
}

void UWidgetListEntryString::OnPreviousOptionButtonClicked()
{
	if (CachedOwningStringDataObject)
	{
		CachedOwningStringDataObject->BackToPreviousOption();
	}
	
	SelectThisEntryWidget();
}

void UWidgetListEntryString::OnNextOptionButtonClicked()
{
	if (CachedOwningStringDataObject)
	{
		CachedOwningStringDataObject->AdvanceToNextOption();
	}
	
	SelectThisEntryWidget();
}

void UWidgetListEntryString::OnOptionButtonRotated(int32 Value, bool bUserInitiated)
{
	if (!CachedOwningStringDataObject)
	{
		return;
	}
	
	const UCommonInputSubsystem* InputSubsystem = GetInputSubsystem();
	if (!InputSubsystem || !bUserInitiated)
	{
		return;
	}
	
	// Rotator value changed via gamepad.
	if (InputSubsystem->GetCurrentInputType() == ECommonInputType::Gamepad)
	{
		CachedOwningStringDataObject->OnOptionRotated(CommonRotatorAvailableOptions->GetSelectedText());
	}
}

void UWidgetListEntryString::OnOwningListDataObjectChanged(UListDataObjectBase* InOwningModifiedObject,
const EOptionsListDataModifyReason ModifyReason)
{
	Super::OnOwningListDataObjectChanged(InOwningModifiedObject, ModifyReason);
	
	if (CachedOwningStringDataObject)
	{
		// Update the rotator's visible text to sync to the data object value
		// via UWidgetListEntryBase::OnOwningListDataObjectSet.
		CommonRotatorAvailableOptions->SetSelectedOptionByText(CachedOwningStringDataObject->GetCurrentDisplayText());
	}
}

void UWidgetListEntryString::OnToggleEditableState(const bool bIsEditable)
{
	Super::OnToggleEditableState(bIsEditable);
	
	CommonButtonPrevious->SetIsEnabled(bIsEditable);
	CommonRotatorAvailableOptions->SetIsEnabled(bIsEditable);
	CommonButtonNext->SetIsEnabled(bIsEditable);
}