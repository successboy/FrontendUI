// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/WidgetOptionsDetailsView.h"
#include "CommonTextBlock.h"
#include "CommonLazyImage.h"
#include "CommonRichTextBlock.h"
#include "Widgets/Options/DataObjects/ListDataObjectBase.h"

void UWidgetOptionsDetailsView::UpdateDetailsViewInfo(UListDataObjectBase* InDataObject,
	const FString& InEntryWidgetClassName)
{
	if (!InDataObject)
	{
		return;
	}
	
	CommonTextBlockTitle->SetText(InDataObject->GetDataDisplayName());
	
	// Images need to be checked as non-null instead of valid.
	if (const TSoftObjectPtr<UTexture2D> BrushTexture = InDataObject->GetSoftDescriptionImage(); !BrushTexture.IsNull())
	{
		CommonLazyImageDescription->SetBrushFromLazyTexture(BrushTexture);
		CommonLazyImageDescription->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}
	else
	{
		// Hide the image when hovering a new list entry widget with no description image set.
		CommonLazyImageDescription->SetVisibility(ESlateVisibility::Collapsed);
	}
	
	// Dynamically construct the details string.
	const FString DynamicDetails = FString::Printf(
		TEXT("Data Object Class: <Bold>%s</>\n\nEntryWidgetClass: <Bold>%s</>"),
		*InDataObject->GetClass()->GetName(), *InEntryWidgetClassName);
	
	CommonRichTextBlockDescription->SetText(InDataObject->GetDescriptionRichText());
	CommonRichTextBlockDynamicDetails->SetText(FText::FromString(DynamicDetails));
	CommonRichTextBlockDisabledReason->SetText(InDataObject->IsDataCurrentlyEditable() ?
		FText::GetEmpty() : InDataObject->GetDisabledRichText());
}

void UWidgetOptionsDetailsView::ClearDetailsViewInfo() const
{
	CommonTextBlockTitle->SetText(FText::GetEmpty());
	CommonLazyImageDescription->SetVisibility(ESlateVisibility::Collapsed);
	CommonRichTextBlockDescription->SetText(FText::GetEmpty());
	CommonRichTextBlockDynamicDetails->SetText(FText::GetEmpty());
	CommonRichTextBlockDisabledReason->SetText(FText::GetEmpty());
}

void UWidgetOptionsDetailsView::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	ClearDetailsViewInfo();
}