// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "FrontendplayerController.generated.h"

/**
 * 
 */
UCLASS()
class FRONTENDUI_API AFrontendPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:

protected:
	//~ Begin APlayerController Interface.
	virtual void OnPossess(APawn* aPawn) override;
	//~ End APlayerController Interface.
	
private:
};