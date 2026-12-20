// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "WidgetListEntryBase.h"

#include "WidgetListEntryString.generated.h"

class UFrontendCommonRotator;
class UFrontendCommonButtonBase;
class UListDataObjectString;

/**
 * The class is marked as Abstract as it should always be subclassed from an asset and not instantiated directly.
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UWidgetListEntryString : public UWidgetListEntryBase
{
	GENERATED_BODY()
	
public:
	
protected:
	//~ Begin UUserWidget interface.
	virtual void NativeOnInitialized() override;
	//~ End UUserWidget interface.
	
	//~ Begin UWidgetListEntryBase interface.
	virtual void OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject) override;
	virtual void OnOwningListDataObjectChanged(UListDataObjectBase* InOwningModifiedObject,
		const EOptionsListDataModifyReason ModifyReason) override;
	virtual void OnToggleEditableState(const bool bIsEditable) override;
	//~ End UWidgetListEntryBase interface.
	
private:
	UPROPERTY(Transient)
	UListDataObjectString* CachedOwningStringDataObject;
	
	////////////////////////////////////
	// Bound Widgets
	//////
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UFrontendCommonRotator* CommonRotatorAvailableOptions;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UFrontendCommonButtonBase* CommonButtonPrevious;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UFrontendCommonButtonBase* CommonButtonNext;
	////////////////////////////////////
	
	void OnPreviousOptionButtonClicked();
	void OnNextOptionButtonClicked();
	void OnOptionButtonRotated(int32 Value, bool bUserInitiated);
};