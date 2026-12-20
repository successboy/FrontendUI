// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"

#include "WidgetActivatableBase.generated.h"

class UFrontendPlayerController;
class AFrontendPlayerController;

/**
 *
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UWidgetActivatableBase : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
public:
	
protected:
	UFUNCTION(BlueprintPure, Category = "Frontend UI")
	AFrontendPlayerController* GetOwningFrontendPlayerController();
	
private:
	TWeakObjectPtr<AFrontendPlayerController> CachedFrontendPlayer;
};

