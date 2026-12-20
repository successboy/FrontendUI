// Copyright MODogma. All Rights Reserved.

#include "Widgets/Components/FrontendCommonButtonBase.h"
#include "CommonTextBlock.h"
#include "Subsystems/FrontendUISubsystem.h"
#include "CommonLazyImage.h"

void UFrontendCommonButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	SetButtonText(ButtonDisplayText);
}

void UFrontendCommonButtonBase::NativeOnCurrentTextStyleChanged()
{
	Super::NativeOnCurrentTextStyleChanged();
	
	if (CommonTextBlockButtonText && GetCurrentTextStyleClass())
	{
		CommonTextBlockButtonText->SetStyle(GetCurrentTextStyleClass());
	}
}

void UFrontendCommonButtonBase::NativeOnHovered()
{
	Super::NativeOnHovered();
	
	if (!ButtonDescriptionText.IsEmpty())
	{
		UFrontendUISubsystem::Get(this)->
		OnButtonTextDescriptionUpdatedDelegate.Broadcast(this, ButtonDescriptionText);
	}
}

void UFrontendCommonButtonBase::NativeOnUnhovered()
{
	Super::NativeOnUnhovered();
	
	// Broadcast an empty text description.
	UFrontendUISubsystem::Get(this)->
	OnButtonTextDescriptionUpdatedDelegate.Broadcast(this, FText::GetEmpty());
}

void UFrontendCommonButtonBase::SetButtonText(const FText InText)
{
	if (CommonTextBlockButtonText && !InText.IsEmpty())
	{
		CommonTextBlockButtonText->SetText(bUseUpperCaseForButtonText ? InText.ToUpper() : InText);
	}
}

FText UFrontendCommonButtonBase::GetButtonDisplayText() const
{
	if (CommonTextBlockButtonText)
	{
		return CommonTextBlockButtonText->GetText();
	}
	
	return FText::FromString(TEXT("Unknown"));
}

void UFrontendCommonButtonBase::SetButtonDisplayImage(const FSlateBrush& InBrush)
{
	if (CommonLazyImageButton)
	{
		CommonLazyImageButton->SetBrush(InBrush);
	}
}