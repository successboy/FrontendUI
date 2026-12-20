// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/ListEntries/WidgetListEntryKeyRemap.h"
#include "Widgets/Options/DataObjects/ListDataObjectKeyRemap.h"
#include "Widgets/Components/FrontendCommonButtonBase.h"
#include "Subsystems/FrontendUISubsystem.h"
#include "FrontendGameplayTags.h"
#include "FrontendFunctionLibrary.h"
#include "Widgets/Options/WidgetKeyRemapScreen.h"

#define LOCTEXT_NAMESPACE "WidgetListEntryKeyRemap"

void UWidgetListEntryKeyRemap::OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject)
{
	Super::OnOwningListDataObjectSet(InOwningListDataObject);
	
	CachedOwningKeyRemapDataObject = CastChecked<UListDataObjectKeyRemap>(InOwningListDataObject);
	CommonButtonRemapKey->SetButtonDisplayImage(CachedOwningKeyRemapDataObject->GetIconFromCurrentKey());
}

void UWidgetListEntryKeyRemap::OnOwningListDataObjectChanged(UListDataObjectBase* InOwningModifiedObject,
	const EOptionsListDataModifyReason ModifyReason)
{
	if (CachedOwningKeyRemapDataObject)
	{
		CommonButtonRemapKey->SetButtonDisplayImage(CachedOwningKeyRemapDataObject->GetIconFromCurrentKey());
	}
}

void UWidgetListEntryKeyRemap::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	CommonButtonRemapKey->OnClicked().AddUObject(this, &ThisClass::OnRemapKeyButtonClicked);
	CommonButtonResetKeyBinding->OnClicked().AddUObject(this, &ThisClass::OnResetKeyBindingButtonClicked);
}

void UWidgetListEntryKeyRemap::OnRemapKeyButtonClicked()
{
	SelectThisEntryWidget();
	
	UFrontendUISubsystem::Get(this)->PushSoftWidgetToStackAsync_Internal(FrontendGameplayTags::Frontend_WidgetStack_Modal,
		UFrontendFunctionLibrary::GetFrontendSoftWidgetClassByTag(FrontendGameplayTags::Frontend_Widget_KeyRemapScreen),
		[this](const EAsyncPushWidgetState PushState, UWidgetActivatableBase* PushedWidget)
		{
			if (PushState == EAsyncPushWidgetState::OnCreatedBeforePush)
			{
				// Convert PushedWidget to our screen type to set the value of the enum.
				// This should always return valid data or cause an assertion.
				UWidgetKeyRemapScreen* CreatedKeyRemapScreen = CastChecked<UWidgetKeyRemapScreen>(PushedWidget);
				CreatedKeyRemapScreen->OnKeyRemapScreenKeyPressed.BindUObject(this, &ThisClass::OnKeyToRemapPressed);
				CreatedKeyRemapScreen->OnKeyRemapScreenKeySelectCanceled.BindUObject(this, &ThisClass::OnKeyRemapCanceled);
				
				if (CachedOwningKeyRemapDataObject)
				{
					CreatedKeyRemapScreen->SetDesiredInputTypeToFilter(
						CachedOwningKeyRemapDataObject->GetDesiredInputKeyType());
				}
			}
		});
}

void UWidgetListEntryKeyRemap::OnResetKeyBindingButtonClicked()
{
	SelectThisEntryWidget();
	
	if (!CachedOwningKeyRemapDataObject)
	{
		return;
	}
	
	// Check if the current key is the default key.
	if (!CachedOwningKeyRemapDataObject->HasOverrideValue())
	{
		UFrontendUISubsystem::Get(this)->PushConfirmScreenToModalStackAsync(
			EConfirmScreenType::Ok,
			LOCTEXT("ResetTitle", "Reset Key Mapping"),
			FText::Format(LOCTEXT("ResetMessage",
				"The '{0}' key binding cannot be reset as it is already the default key!"),
				CachedOwningKeyRemapDataObject->GetDataDisplayName()),
			[](const EConfirmScreenButtonType ClickedButton)
			{
				// Intentionally blank as nothing executes after the screen is closed.
			});
		
		return;
	}
	
	// Reset the key binding back to default.
	UFrontendUISubsystem::Get(this)->PushConfirmScreenToModalStackAsync(
		EConfirmScreenType::YesNo,
		LOCTEXT("ResetTitle", "Reset Key Mapping"),
		FText::Format(LOCTEXT("ResetMessage",
			"Are you sure you want to reset the key binding for '{0}'?"),
			CachedOwningKeyRemapDataObject->GetDataDisplayName()),
		[this](const EConfirmScreenButtonType ClickedButton)
		{
			if (ClickedButton == EConfirmScreenButtonType::Confirmed)
			{
				CachedOwningKeyRemapDataObject->TryResetToDefaultValue();
			}
		});
}

void UWidgetListEntryKeyRemap::OnKeyToRemapPressed(const FKey& PressedKey)
{
	if (CachedOwningKeyRemapDataObject)
	{
		CachedOwningKeyRemapDataObject->BindNewInputKey(PressedKey);
	}
}
	
void UWidgetListEntryKeyRemap::OnKeyRemapCanceled(const FString& CanceledReason)
{
	UFrontendUISubsystem::Get(this)->PushConfirmScreenToModalStackAsync(
		EConfirmScreenType::Ok, // Would prefer OkCancel, but not currently working so setting to Ok to remove confusion.
		LOCTEXT("CanceledTitle", "Cancel remapping"),
		FText::FromString(CanceledReason),
		[](const EConfirmScreenButtonType ClickedButton)
		{
			// // Currently doesn't prevent the screen from closing.
			// if (ClickedButton == EConfirmScreenButtonType::Canceled)
			// {
			// 	
			// }
		});
}

#undef LOCTEXT_NAMESPACE