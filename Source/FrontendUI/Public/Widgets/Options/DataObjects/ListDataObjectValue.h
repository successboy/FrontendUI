// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ListDataObjectBase.h"

#include "ListDataObjectValue.generated.h"

class FOptionsDataInteractionHelper;

/**
 * Broad class marked as abstract to not allow instantiating directly; it must be subclassed by an asset.
 */
UCLASS(Abstract)
class FRONTENDUI_API UListDataObjectValue : public UListDataObjectBase
{
	GENERATED_BODY()
	
public:
	/** 
	 * Cache the matching shared pointer which is used to mutate GameUserSettings.
	 * This is required for the display value via dynamic option of a WidgetListEntry* to rotate.
	 */
	void SetDataDynamicGetter(const TSharedPtr<FOptionsDataInteractionHelper>& InDynamicGetter)
	{ DataDynamicGetter = InDynamicGetter; }
	
	/** 
	 * Cache the matching shared pointer which is used to mutate GameUserSettings.
	 * This is required for the display value of a WidgetListEntry* to rotate.
	 */
	void SetDataDynamicSetter(const TSharedPtr<FOptionsDataInteractionHelper>& InDynamicSetter)
	{ DataDynamicSetter = InDynamicSetter; }
	
	/* Set the default value of the object as a flexible string. */
	void SetDefaultValueFromString(const FString& InDefaultValueString) { DefaultValueString = InDefaultValueString; }

	//~ Begin UListDataObjectBase interface.
	virtual bool HasDefaultValue() const override { return DefaultValueString.IsSet(); }
	//~ End UListDataObjectBase interface.
	
protected:
	// The raw property can be accessed since the UCLASS is derived from UObject.
	// To defend against a memory leak, use a smart instead of raw pointer.
	
	/** Caches the native getter for mutating GameUserSettings. */
	TSharedPtr<FOptionsDataInteractionHelper> DataDynamicGetter;
	
	/** Caches the native setter for mutating GameUserSettings. */
	TSharedPtr<FOptionsDataInteractionHelper> DataDynamicSetter;
	
	FString GetDefaultValueAsString() const { return DefaultValueString.IsSet() ?
		DefaultValueString.GetValue() : FString(); }

private:
	TOptional<FString> DefaultValueString;
};