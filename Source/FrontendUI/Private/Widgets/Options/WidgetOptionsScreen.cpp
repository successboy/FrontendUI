// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/WidgetOptionsScreen.h"
#include "Input/CommonUIInputTypes.h"
#include "ICommonInputModule.h"
#include "FrontendDebugHelper.h"
#include "Widgets/Options/OptionsDataRegistry.h"
#include "Widgets/Components/FrontendTabListWidgetBase.h"
#include "Widgets/Options/DataObjects/ListDataObjectCollection.h"
#include "Widgets/Options/DataObjects/ListDataObjectBase.h"
#include "Widgets/Components/FrontendCommonListView.h"
#include "FrontendSettings/FrontendGameUserSettings.h"
#include "Widgets/Options/ListEntries/WidgetListEntryBase.h"
#include "Widgets/Options/WidgetOptionsDetailsView.h"
#include "Subsystems/FrontendUISubsystem.h"
#include "Widgets/Components/FrontendCommonButtonBase.h"

#define LOCTEXT_NAMESPACE "WidgetOptionsScreen"

void UWidgetOptionsScreen::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (!ResetAction.IsNull())
	{
		ResetActionHandle = RegisterUIActionBinding(FBindUIActionArgs(
			ResetAction,
			true,
			FSimpleDelegate::CreateUObject(this, &ThisClass::OnResetBoundActionTriggered)));
	}
	
	RegisterUIActionBinding(
		FBindUIActionArgs(
			ICommonInputModule::GetSettings().GetDefaultBackAction(),
			true,
			FSimpleDelegate::CreateUObject(this, &ThisClass::UWidgetOptionsScreen::OnBackBoundActionTriggered)));
	
	// Should always be valid from the BindWidget meta specifier; guarding anyway for extra safety.
	if (TabListWidgetOptionsTabs)
	{
		TabListWidgetOptionsTabs->OnTabSelected.AddUniqueDynamic(this, &ThisClass::OnOptionsTabSelected);
	}
	
	// Bind callback functions to native delegates.
	CommonListViewOptionsList->OnItemIsHoveredChanged().AddUObject(this, &ThisClass::OnListViewItemHovered);
	CommonListViewOptionsList->OnItemSelectionChanged().AddUObject(this, &ThisClass::OnListViewItemSelected);
}

void UWidgetOptionsScreen::NativeOnActivated()
{
	Super::NativeOnActivated();
	
	for (const UListDataObjectCollection* OptionsTab : GetOrCreateDataRegistry()->GetRegisteredOptionsTabCollections())
	{
		if (!OptionsTab)
		{
			continue;
		}
		
		const FName TabID = OptionsTab->GetDataID();
		
		// Skip buttons which have already been constructed.
		if (TabListWidgetOptionsTabs->GetTabButtonBaseByID(TabID))
		{
			continue;
		}
		
		// Register a new button.
		TabListWidgetOptionsTabs->RequestRegisterTab(TabID, OptionsTab->GetDataDisplayName());
	}
}

void UWidgetOptionsScreen::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();
	
	UFrontendGameUserSettings::Get()->ApplySettings(true);
}

UWidget* UWidgetOptionsScreen::NativeGetDesiredFocusTarget() const
{
	// Gamepad focus fix when reset screen is canceled: force the selected item when input type changes.
	if (const UObject* SelectedListViewItem = CommonListViewOptionsList->GetSelectedItem())
	{
		// GetEntryWidgetFromItem returns a UUserWidget pointer by default.
		if (UUserWidget* SelectedEntryWidget = CommonListViewOptionsList->GetEntryWidgetFromItem(SelectedListViewItem))
		{
			return SelectedEntryWidget;
		}
	}
	
	return Super::NativeGetDesiredFocusTarget();
}

void UWidgetOptionsScreen::OnResetBoundActionTriggered()
{
	const UCommonButtonBase* SelectedTabButton = TabListWidgetOptionsTabs->
	GetTabButtonBaseByID(TabListWidgetOptionsTabs->GetActiveTab());
	
	const FText SelectedTabButtonName = CastChecked<UFrontendCommonButtonBase>(SelectedTabButton)->
	GetButtonDisplayText();
	
	// Display confirmation screen.
	if (UFrontendUISubsystem* UISubsystem = UFrontendUISubsystem::Get(this))
	{
		UISubsystem->PushConfirmScreenToModalStackAsync(
			EConfirmScreenType::YesNo,
			LOCTEXT("ResetSettings", "Reset Settings"),
			FText::Format(
				LOCTEXT("Message", "Are you sure you would like to reset all settings in '{0}'?"),
				SelectedTabButtonName),
			[this](const EConfirmScreenButtonType ClickedButtonType)
			{
				if (ClickedButtonType == EConfirmScreenButtonType::Canceled)
				{
					return;
				}
				
				bool bHasDataFailedToReset = false;
				
				// Begin Gate the array from changing to prevent ensure by changing during range-for loop.
				bIsResettingData = true;
				
				for (UListDataObjectBase* DataToReset : ResettableDataArray)
				{
					if (!DataToReset)
					{
						continue;
					}
					
					if (DataToReset->TryResetToDefaultValue())
					{
						FrontendDebug::PrintMessage(FString::Printf(TEXT("'%s' was reset."),
							*DataToReset->GetDataDisplayName().ToString()));
					}
					else
					{
						bHasDataFailedToReset = true;
						FrontendDebug::PrintMessage(FString::Printf(TEXT("'%s' failed to reset."),
							*DataToReset->GetDataDisplayName().ToString()));
					}
				}
				
				// Reset array and action binding when data is valid.
				if (!bHasDataFailedToReset)
				{
					ResettableDataArray.Empty();
					RemoveActionBinding(ResetActionHandle);
				}
				
				// End Gate the array from changing to prevent ensure by changing during range-for loop.
				bIsResettingData = false;
			});
	}
}

void UWidgetOptionsScreen::OnBackBoundActionTriggered()
{
	DeactivateWidget();
}

UOptionsDataRegistry* UWidgetOptionsScreen::GetOrCreateDataRegistry()
{
	// Create new object if none exists.
	if (!CreatedOwningDataRegistry)
	{
		CreatedOwningDataRegistry = NewObject<UOptionsDataRegistry>();
		CreatedOwningDataRegistry->InitOptionsDataRegistry(GetOwningLocalPlayer());
	}
	
	checkf(CreatedOwningDataRegistry, TEXT("The data registry for the options screen is invalid."));

	return CreatedOwningDataRegistry;
}

void UWidgetOptionsScreen::OnOptionsTabSelected(FName TabID)
{
	// Clear stale list entry details view from previous tab.
	DetailsViewListEntryInfo->ClearDetailsViewInfo();
	
	const TArray<UListDataObjectBase*> FoundListSourceItems =
	 GetOrCreateDataRegistry()->GetListSourceItemsWithID(TabID);
	CommonListViewOptionsList->SetListItems(FoundListSourceItems);
	
	// Refresh the common list view after setting its new items.
	CommonListViewOptionsList->RequestRefresh();
	
	if (CommonListViewOptionsList->GetNumItems() > 0)
	{
		// Jump to the top of the list and select the item.
		CommonListViewOptionsList->NavigateToIndex(0);
		CommonListViewOptionsList->SetSelectedIndex(0);
	}
	
	ResettableDataArray.Empty();
	
	// Cache list entry overrides.
	for (UListDataObjectBase* FoundListSourceItem : FoundListSourceItems)
	{
		if (!FoundListSourceItem)
		{
			continue;
		}
		
		if (!FoundListSourceItem->OnListDataChanged.IsBoundToObject(this))
		{
			FoundListSourceItem->OnListDataChanged.AddUObject(this, &ThisClass::OnListViewListDataChanged);
		}
		
		if (FoundListSourceItem->HasOverrideValue())
		{
			ResettableDataArray.AddUnique(FoundListSourceItem);
		}
	}
	
	// Remove the reset button if all data for this screen is already defaulted.
	if (ResettableDataArray.IsEmpty())
	{
		RemoveActionBinding(ResetActionHandle);
	}
	else
	{
		// Add the action binding for reset button if it doesn't exist already on resettable data.
		if (!GetActionBindings().Contains(ResetActionHandle))
		{
			AddActionBinding(ResetActionHandle);
		}
	}
}

void UWidgetOptionsScreen::OnListViewItemHovered(UObject* InHoveredItem, bool bWasHovered)
{
	if (!InHoveredItem)
	{
		return;
	}
	
	UWidgetListEntryBase* HoveredListEntry = CommonListViewOptionsList->
	GetEntryWidgetFromItem<UWidgetListEntryBase>(InHoveredItem);
	
	check(HoveredListEntry);
	
	HoveredListEntry->NativeOnListEntryWidgetHovered(bWasHovered);
	
	// Display details view when the entry is hovered.
	if (bWasHovered)
	{
		DetailsViewListEntryInfo->UpdateDetailsViewInfo(
			CastChecked<UListDataObjectBase>(InHoveredItem),
			TryGetEntryWidgetClassName(InHoveredItem));
	}
	else
	{
		// Check if the item is still selected and update the entry if so.
		if (UListDataObjectBase* SelectedItem = CommonListViewOptionsList->GetSelectedItem<UListDataObjectBase>())
		{
			DetailsViewListEntryInfo->UpdateDetailsViewInfo(
				SelectedItem,
				TryGetEntryWidgetClassName(SelectedItem));
		}
	}
}

void UWidgetOptionsScreen::OnListViewItemSelected(UObject* InSelectedItem)
{
	if (!InSelectedItem)
	{
		return;
	}
	
	DetailsViewListEntryInfo->UpdateDetailsViewInfo(
		CastChecked<UListDataObjectBase>(InSelectedItem),
		TryGetEntryWidgetClassName(InSelectedItem));
}

FString UWidgetOptionsScreen::TryGetEntryWidgetClassName(const UObject* InOwningListItem) const
{
	if (const UUserWidget* FoundEntryWidget = CommonListViewOptionsList->GetEntryWidgetFromItem(InOwningListItem))
	{
		return FoundEntryWidget->GetClass()->GetName();
	}
	
	return TEXT("Entry widget is invalid!");
}

void UWidgetOptionsScreen::OnListViewListDataChanged(
	UListDataObjectBase* ChangedData,
	EOptionsListDataModifyReason ModifyReason)
{
	if (!ChangedData || bIsResettingData)
	{
		return;
	}
	
	if (ChangedData->HasOverrideValue())
	{
		ResettableDataArray.AddUnique(ChangedData);
		
		// If the reset button is not visible after adding data to the array, force the binding.
		if (!GetActionBindings().Contains(ResetActionHandle))
		{
			AddActionBinding(ResetActionHandle);
		}
	}
	else
	{
		// Remove the changed data from reset array if there are no default value overrides.
		if (ResettableDataArray.Contains(ChangedData))
		{
			ResettableDataArray.Remove(ChangedData);	
		}
	}
	
	if (ResettableDataArray.IsEmpty())
	{
		// Prevent reset button from displaying by removing its hooked action binding.
		RemoveActionBinding(ResetActionHandle);
	}
}

#undef LOCTEXT_NAMESPACE