// Copyright MODogma. All Rights Reserved.

#include "FrontendFunctionLibrary.h"
#include "FrontEndSettings/FrontendDeveloperSettings.h"

TSoftClassPtr<UWidgetActivatableBase> UFrontendFunctionLibrary::GetFrontendSoftWidgetClassByTag(
	UPARAM(meta = (Categories = "Frontend.Widget")) const FGameplayTag InWidgetTag)
{
	const UFrontendDeveloperSettings* Settings = GetDefault<UFrontendDeveloperSettings>();
	
	checkf(Settings->FrontendWidgetClassMap.Contains(InWidgetTag),
		TEXT("Could not find widget using tag=%s. Verify FrontendWidgetClassMap project setting."),
		*InWidgetTag.ToString());
	
	return Settings->FrontendWidgetClassMap.FindRef(InWidgetTag);
}

TSoftObjectPtr<UTexture2D> UFrontendFunctionLibrary::GetOptionsSoftImageByTag(
	UPARAM(meta = (Categories = "Frontend.Image")) const FGameplayTag InImageTag)
{
	const UFrontendDeveloperSettings* Settings = GetDefault<UFrontendDeveloperSettings>();
	
	checkf(Settings->OptionsScreenSoftImageMap.Contains(InImageTag),
		TEXT("Could not find image using tag=%s. Verify OptionsScreenSoftImageMap project setting."),
		*InImageTag.ToString());
	
	return Settings->OptionsScreenSoftImageMap.FindRef(InImageTag);
}