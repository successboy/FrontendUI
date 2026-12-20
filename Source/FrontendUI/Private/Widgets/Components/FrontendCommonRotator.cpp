// Copyright MODogma. All Rights Reserved.

#include "Widgets/Components/FrontendCommonRotator.h"
#include "CommonTextBlock.h"

void UFrontendCommonRotator::SetSelectedOptionByText(const FText& InTextOption)
{
	if (TextLabels.IsEmpty())
	{
		return;
	}
	
	// IndexOfByPredicate takes a custom lambda for the text comparison.
	const int32 CurrentFoundIndex = TextLabels.IndexOfByPredicate([&InTextOption](const FText& InLabel)
	{
		// Search the current array element against our function argument.
		return InLabel.EqualToCaseIgnored(InTextOption); // Use EqualTo for case-sensitive search.
	});
	
	if (CurrentFoundIndex != INDEX_NONE)
	{
		SetSelectedItem(CurrentFoundIndex); // Calls MyText->SetText directly.
	}
	else
	{
		// Text is likely using "Invalid" default value, override the text block element directly.
		MyText->SetText(InTextOption);
	}
}