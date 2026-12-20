// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/WidgetActivatableBase.h"
#include "FrontendTypes/FrontendEnumTypes.h"

#include "WidgetOptionsScreen.generated.h"

class UOptionsDataRegistry;
class UFrontendTabListWidgetBase;
class UFrontendCommonListView;
class UWidgetOptionsDetailsView;
class UListDataObjectBase;

/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UWidgetOptionsScreen : public UWidgetActivatableBase
{
	GENERATED_BODY()
	
public:
	
protected:
	//~ Begin UUserWidget interface.
	virtual void NativeOnInitialized() override;
	//~ End UUserWidget interface.
	
	//~ Begin UCommonActivatableWidget interface.
    virtual void NativeOnActivated() override;
    virtual void NativeOnDeactivated() override; // Called when the options screen is exited.
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
    //~ End UCommonActivatableWidget interface.
	
private:
	// The RowType meta specifier limits the range of available data table assets.
	/** Resets the currently selected setting. */
	UPROPERTY(EditDefaultsOnly, Category = "Frontend UI", meta = (RowType = "/Script/CommonUI.CommonInputActionDataBAse"))
	FDataTableRowHandle ResetAction;
	
	/** Container for all overridden data. */
	UPROPERTY(Transient)
	TArray<UListDataObjectBase*> ResettableDataArray;
	
	/** Manages data for the options screen; direct access is forbidden--use GetOrCreateDataRegistry. */
	UPROPERTY(Transient)
	UOptionsDataRegistry* CreatedOwningDataRegistry;
	
	////////////////////////////////////
	// Bound Widgets
	//////
	/** TODO: Should be converted to a smart pointer type? */
	UPROPERTY(meta = (BindWidget))
	UFrontendTabListWidgetBase* TabListWidgetOptionsTabs;
	
	UPROPERTY(meta = (BindWidget))
	UFrontendCommonListView* CommonListViewOptionsList;
	
	UPROPERTY(meta = (BindWidget))
	UWidgetOptionsDetailsView* DetailsViewListEntryInfo;
	////////////////////////////////////
	
	/** Callback function for FOnTabSelected delegate. */
	UFUNCTION()
	void OnOptionsTabSelected(FName TabID);
	
	FUIActionBindingHandle ResetActionHandle;
	
	/** Tracks the reset state of data to guard against resizing an array via callback within a loop. */
	bool bIsResettingData = false;
	
	/** Callback function for OnItemIsHoveredChanged delegate. */
	void OnListViewItemHovered(UObject* InHoveredItem, bool bWasHovered);
	
	/** Callback function for OnItemSelectionChanged delegate. */
	void OnListViewItemSelected(UObject* InSelectedItem);
	
	/** Callback function for OnListDataChanged delegate in UListDataObjectBase. */
	void OnListViewListDataChanged(UListDataObjectBase* ChangedData, EOptionsListDataModifyReason ModifyReason);
	
	FString TryGetEntryWidgetClassName(const UObject* InOwningListItem) const;

	// These do not need the UFUNCTION macro since it will not be called by a dynamic multicast delegate.
	void OnResetBoundActionTriggered();
	void OnBackBoundActionTriggered();
	
	/** Get the current data registry or create if missing. */
	UOptionsDataRegistry* GetOrCreateDataRegistry();
};
