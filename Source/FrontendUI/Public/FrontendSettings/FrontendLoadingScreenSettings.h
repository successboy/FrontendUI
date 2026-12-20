// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"

#include "FrontendLoadingScreenSettings.generated.h"

/**
 *
 */
UCLASS(config = Game, defaultconfig)
class FRONTENDUI_API UFrontendLoadingScreenSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	UPROPERTY(Config, EditAnywhere, Category = "Loading Screen Settings")
	TSoftClassPtr<UUserWidget> SoftLoadingScreenWidgetClass;
	
	/**
	 * Continue display loading screen after the game has finished loading, to give time for texture streaming
	 * (reduce chance of displaying blurry textures to the player ohn first load).
	 */
	UPROPERTY(Config, EditAnywhere, Category = "Loading Screen Settings")
	float HoldLoadingScreenExtraSeconds = 3.0f;
	
	/** Allows the in-game loading screen to display in-editor (e.g. PIE). */
	UPROPERTY(Config, EditAnywhere, Category = "Loading Screen Settings")
	bool bShouldShowLoadingScreenInEditor = false;
	
	/** Converts the soft loading screen reference to valid data for displaying in viewport. */
	TSubclassOf<UUserWidget> GetLoadingScreenWidgetClassChecked() const;

protected:

private:
};