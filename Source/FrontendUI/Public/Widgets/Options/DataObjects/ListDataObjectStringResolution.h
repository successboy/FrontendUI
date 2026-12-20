// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ListDataObjectString.h"

#include "ListDataObjectStringResolution.generated.h"

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UListDataObjectStringResolution : public UListDataObjectString
{
	GENERATED_BODY()
	
public:
	void InitResolutionValues();
	
	/** Gets the maximum allowed resolution of the current monitor. */
	FORCEINLINE FString GetNativeResolution() const { return NativeResolution; }
	
protected:
	//~ Begin UListDataObjectString interface.
	virtual void OnDataObjectInitialized() override;
	//~ End UListDataObjectString interface.
	
private:
	/** Get the resolution in string format acceptable by the DataDynamicGetter, to be used as a CVar value. */
	FString ResToValueString(const FIntPoint& InResolution) const;
	
	/** Get the resolution in friendly text format displayed to the user in menus. */
	FText ResToDisplayText(const FIntPoint& InResolution) const;
	
	/** Maximum allowed resolution of the current monitor. */
	FString NativeResolution;
};