// Copyright MODogma. All Rights Reserved.

#include "Widgets/WidgetConfirmScreen.h"
#include "CommonTextBlock.h"
#include "Components/DynamicEntryBox.h"
#include "Widgets/Components/FrontendCommonButtonBase.h"

#define LOCTEXT_NAMESPACE "Widget_ConfirmScreen"

UConfirmedScreenInfoObject* UConfirmedScreenInfoObject::CreateOkScreen(
	const FText& InScreenTitle,
	const FText& InScreenMsg)
{
	// Cache the screen information.
	UConfirmedScreenInfoObject* InfoObject = NewObject<UConfirmedScreenInfoObject>();
	InfoObject->ScreenTitle = InScreenTitle;
	InfoObject->ScreenMessage = InScreenMsg;
	
	// Create button.
	FConfirmScreenButtonInfo OkButtonInfo;
	OkButtonInfo.ConfirmScreenButtonType = EConfirmScreenButtonType::Closed;
	OkButtonInfo.ButtonTextToDisplay = LOCTEXT("OK", "OK");
	
	InfoObject->AvailableScreenButtons.Add(OkButtonInfo);
	
	return InfoObject;
}

UConfirmedScreenInfoObject* UConfirmedScreenInfoObject::CreateYesNoScreen(
	const FText& InScreenTitle,
	const FText& InScreenMsg)
{
	// Cache the screen information.
	UConfirmedScreenInfoObject* InfoObject = NewObject<UConfirmedScreenInfoObject>();
	InfoObject->ScreenTitle = InScreenTitle;
	InfoObject->ScreenMessage = InScreenMsg;

	// Create buttons.
	FConfirmScreenButtonInfo YesButtonInfo;
	YesButtonInfo.ConfirmScreenButtonType = EConfirmScreenButtonType::Confirmed;
	YesButtonInfo.ButtonTextToDisplay = LOCTEXT("Yes", "Yes");

	FConfirmScreenButtonInfo NoButtonInfo;
	NoButtonInfo.ConfirmScreenButtonType = EConfirmScreenButtonType::Canceled;
	NoButtonInfo.ButtonTextToDisplay = LOCTEXT("No", "No");

	InfoObject->AvailableScreenButtons.Add(YesButtonInfo);
	InfoObject->AvailableScreenButtons.Add(NoButtonInfo);

	return InfoObject;
}

UConfirmedScreenInfoObject* UConfirmedScreenInfoObject::CreateOkCancelScreen(
	const FText& InScreenTitle,
	const FText& InScreenMsg)
{
	// Cache the screen information.
	UConfirmedScreenInfoObject* InfoObject = NewObject<UConfirmedScreenInfoObject>();
	InfoObject->ScreenTitle = InScreenTitle;
	InfoObject->ScreenMessage = InScreenMsg;

	// Create buttons.
	FConfirmScreenButtonInfo OkButtonInfo;
	OkButtonInfo.ConfirmScreenButtonType = EConfirmScreenButtonType::Closed;
	OkButtonInfo.ButtonTextToDisplay = LOCTEXT("OK", "OK");

	FConfirmScreenButtonInfo CancelButtonInfo;
	CancelButtonInfo.ConfirmScreenButtonType = EConfirmScreenButtonType::Canceled;
	CancelButtonInfo.ButtonTextToDisplay = LOCTEXT("Cancel", "Cancel");

	InfoObject->AvailableScreenButtons.Add(OkButtonInfo);
	InfoObject->AvailableScreenButtons.Add(CancelButtonInfo);

	return InfoObject;
}

void UWidgetConfirmScreen::InitConfirmScreen(const UConfirmedScreenInfoObject* InScreenInfoObject,
	TFunction<void(EConfirmScreenButtonType)> ClickedButtonCallback)
{
	// Check that cached widget objects are valid.
	check(InScreenInfoObject && CommonTextBlockTitle && CommonTextBlockMessage && DynamicEntryBoxButtons);
	
	CommonTextBlockTitle->SetText(InScreenInfoObject->ScreenTitle);
	CommonTextBlockMessage->SetText(InScreenInfoObject->ScreenMessage);
	
	// Check if the entry box has old buttons.
	if (DynamicEntryBoxButtons->GetNumEntries() > 0)
	{
		// Clear the old buttons. The entry box widget type is defined in the child widget blueprint.
		DynamicEntryBoxButtons->Reset<UFrontendCommonButtonBase>([](const UFrontendCommonButtonBase& ExistingButtons)
		{
			// Clear the function bound to the clicked delegate.
			ExistingButtons.OnClicked().Clear();
		});
	}
	
	// The screen should always have buttons.
	check(!InScreenInfoObject->AvailableScreenButtons.IsEmpty());
	
	// Bind button delegates.
	for (const auto& [ConfirmScreenButtonType, ButtonTextToDisplay] : InScreenInfoObject->AvailableScreenButtons)
	{		
		// Create dynamic runtime widget.
		if (UFrontendCommonButtonBase* AddedButton = DynamicEntryBoxButtons->CreateEntry<UFrontendCommonButtonBase>())
		{
			AddedButton->SetButtonText(ButtonTextToDisplay);
		
			// Bind lambda function to button OnClicked delegate.
			AddedButton->OnClicked().AddLambda([this, ClickedButtonCallback, ConfirmScreenButtonType]()
			{
				// Notify the caller to the owning button which was clicked.
				ClickedButtonCallback(ConfirmScreenButtonType);
			
				// Requires passing "this" ref to the lambda's capture list.
				DeactivateWidget();
			});
		}
	}
}

UWidget* UWidgetConfirmScreen::NativeGetDesiredFocusTarget() const
{
	if (DynamicEntryBoxButtons->GetNumEntries() > 0)
	{
		// Set focus on the last button in the array. Gamepad focuses on the No button.
		DynamicEntryBoxButtons->GetAllEntries().Last()->SetFocus();
	}
	
	return Super::NativeGetDesiredFocusTarget();
}

#undef LOCTEXT_NAMESPACE