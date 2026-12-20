// Copyright MODogma. All Rights Reserved.

#include "Widgets/WidgetActivatableBase.h"
#include "Controllers/FrontendPlayerController.h"

AFrontendPlayerController* UWidgetActivatableBase::GetOwningFrontendPlayerController()
{
	if (!CachedFrontendPlayer.IsValid())
	{
		// Cache the owning player of the UI.
		CachedFrontendPlayer = GetOwningPlayer<AFrontendPlayerController>();
	}
	
	// .Get() dereferences the weak object pointer.
	return CachedFrontendPlayer.IsValid() ? CachedFrontendPlayer.Get() : nullptr;
}