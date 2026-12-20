// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "PropertyPathHelpers.h"

class UFrontendGameUserSettings;

/**
 * 
 */
class FRONTENDUI_API FOptionsDataInteractionHelper
{

public:
	FOptionsDataInteractionHelper(const FString& InGetterOrSetterFuncPath);

	FString GetValueAsString() const;
	
	/**
	 * Set the value represented by this property path from a string.
	 * Thin wrapper around PropertyPathHelpers::SetPropertyValueFromString.
	 */
	void SetValueFromString(const FString& InValueString) const;
protected:

private:
	/** Used to store data object variable via getter/setter function. */
	FCachedPropertyPath CachedDynamicFunctionPath;
	
	/** Non-UCLASS native C++ class doesn't have access to raw pointer, must use weak pointer. */
	TWeakObjectPtr<UFrontendGameUserSettings> CachedWeakGameUserSettings;
};