// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonRotator.h"

#include "FrontendCommonRotator.generated.h"

/**
 * The class is marked as Abstract as it should always be subclassed from an asset and not instantiated directly.
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UFrontendCommonRotator : public UCommonRotator
{
	GENERATED_BODY()
	
public:
	void SetSelectedOptionByText(const FText& InTextOption);
	
protected:
	
private:
};
