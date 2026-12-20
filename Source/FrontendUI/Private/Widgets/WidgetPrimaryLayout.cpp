// Copyright MODogma. All Rights Reserved.

#include "Widgets/WidgetPrimaryLayout.h"

void UWidgetPrimaryLayout::RegisterWidgetStack(
	const UPARAM(meta = (Categories = "FrontEnd.WidgetStack")) FGameplayTag InStackTag,
	UCommonActivatableWidgetContainerBase* InStack)
{
	// The widget is not displaying in the designer; we are in runtime.
	if (!IsDesignTime())
	{
		// The widget doesn't exist in the stack.
		if (!RegisteredWidgetStackMap.Contains(InStackTag))
		{
			RegisteredWidgetStackMap.Add(InStackTag, InStack);
		}
	}
}

UCommonActivatableWidgetContainerBase* UWidgetPrimaryLayout::GetWidgetStackByTag(const FGameplayTag& InTag) const
{
	// Cause an assertion if the tag doesn't exist in the map and throw an explicit error.
	checkf(RegisteredWidgetStackMap.Contains(InTag),
		TEXT("Cannot find the widget stack element by the tag '%s'."),
		*InTag.ToString());
	
	return RegisteredWidgetStackMap.FindRef(InTag);
}