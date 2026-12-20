// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettingsBackedByCVars.h"
#include "GameplayTagContainer.h"

#include "FrontendDeveloperSettings.generated.h"

class UWidgetActivatableBase;

/**
 * Settings to change the frontend UI experience.
 */
UCLASS(Config=Game, DefaultConfig, meta = (DisplayName = "Frontend UI Settings"))
class FRONTENDUI_API UFrontendDeveloperSettings : public UDeveloperSettingsBackedByCVars
{
	GENERATED_BODY()
	
public:
	/** Container storing all available widget references. */
	UPROPERTY(Config, EditAnywhere, Category = "Widget Reference",
		meta = (ForceInlineRow, Categories = "Frontend.Widget"))
	TMap<FGameplayTag, TSoftClassPtr<UWidgetActivatableBase>> FrontendWidgetClassMap;
	
	UPROPERTY(Config, EditAnywhere, Category = "Options Image Reference",
		meta = (ForceInlineRow, Categories = "Frontend.Image"))
	TMap<FGameplayTag, TSoftObjectPtr<UTexture2D>> OptionsScreenSoftImageMap;
	
protected:
	
private:
};