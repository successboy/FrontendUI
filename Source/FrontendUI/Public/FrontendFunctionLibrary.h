// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "FrontendSettings/FrontendDeveloperSettings.h"
// #include "GameplayTagContainer.h"

#include "FrontendFunctionLibrary.generated.h"

class UWidgetActivatableBase;

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UFrontendFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	// Since we can't mark FGameplayTag as ref with blueprint (removes the dropdown menu),
	// we'll include the header for FGameplayTag.
	
	/** Returns the widget class from tag stored in the FrontendUI section of DefaultGame.ini. */
	UFUNCTION(BlueprintPure, Category = "Frontend UI | Function Library")
	static TSoftClassPtr<UWidgetActivatableBase> GetFrontendSoftWidgetClassByTag(
		UPARAM(meta = (Categories = "Frontend.Widget")) const FGameplayTag InWidgetTag);
	
	UFUNCTION(BlueprintPure, Category = "Frontend UI | Function Library")
	static TSoftObjectPtr<UTexture2D> GetOptionsSoftImageByTag(
		UPARAM(meta = (Categories = "Frontend.Image")) const FGameplayTag InImageTag);
	
protected:
	
private:
};