// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/Options/ListEntries/WidgetListEntryBase.h"

#include "WidgetListEntryKeyRemap.generated.h"

class UFrontendCommonButtonBase;
class UListDataObjectKeyRemap;

/**
 *
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UWidgetListEntryKeyRemap : public UWidgetListEntryBase
{
	GENERATED_BODY()
	
public:

protected:
	//~ Begin UWidgetListEntryBase Interface.
	virtual void OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject) override;
	virtual void OnOwningListDataObjectChanged(UListDataObjectBase* InOwningModifiedObject,
		const EOptionsListDataModifyReason ModifyReason) override;
	//~ End UWidgetListEntryBase Interface.
	
	//~ Begin UUserWidget interface.
	virtual void NativeOnInitialized() override;
	//~ End UUserWidget interface.

private:
	////////////////////////////////////
	// Bound Widgets
	//////
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UFrontendCommonButtonBase* CommonButtonRemapKey;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UFrontendCommonButtonBase* CommonButtonResetKeyBinding;
	////////////////////////////////////
	
	UPROPERTY(Transient)
	UListDataObjectKeyRemap* CachedOwningKeyRemapDataObject;
	
	void OnRemapKeyButtonClicked();
	void OnResetKeyBindingButtonClicked();
	
	/** Callback function for FOnKeyRemapScreenKeyPressedDelegate delegate. */
	void OnKeyToRemapPressed(const FKey& PressedKey);
	
	/** Callback function for FOnKeyRemapScreenKeySelectCanceledDelegate delegate. */
	void OnKeyRemapCanceled(const FString& CanceledReason);
};