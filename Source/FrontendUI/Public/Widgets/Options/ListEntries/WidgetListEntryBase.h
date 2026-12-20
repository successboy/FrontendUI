// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "FrontendTypes/FrontendEnumTypes.h"

#include "WidgetListEntryBase.generated.h"

class UCommonTextBlock;
class UListDataObjectBase;

/**
 * The class is marked as Abstract as it should always be subclassed from an asset and not instantiated directly.
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UWidgetListEntryBase : public UCommonUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()
	
public:
	/** Blueprint delegate for overriding the hovered state of the list entry. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Frontend UI",
		meta = (DisplayName = "On List Entry Widget Hovered"))
	void BP_OnListEntryWidgetHovered(const bool bWasHovered, const bool bIsEntryWidgetSelected);
	
	/** Internal C++ delegate for tracking hovered state of the list entry. Thin wrapper around blueprint version. */
	void NativeOnListEntryWidgetHovered(const bool& bWasHovered);

protected:
	/** Child widget blueprint should override for gamepad input to function properly. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Frontend UI",
		meta = (DisplayName = "Get Widget to Focus for Gamepad"))
	UWidget* BP_GetWidgetToFocusForGamepad() const;
	
	/** The child widget blueprint should override to handle the highlight state when the widget is hovered/selected. */
	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Toggle Entry Widget Highlight State"))
	void BP_OnToggleEntryWidgetHighlightState(bool bShouldHighlight) const;
	
	//~ Begin IUserObjectListEntry interface.
	virtual void NativeOnItemSelectionChanged(bool bIsSelected) override;
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;
	virtual void NativeOnEntryReleased() override;
	//~ End IUserObjectListEntry interface.
	
	//~ Begin UUserWidget interface.
	virtual FReply NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent) override;
	//~ End UUserWidget interface.
	
	// TODO: Convert the raw pointer parameter to smart?
	/**
	 * The child class override should handle initialization; super call is expected.
	 * Gets called when the widget is generated.
	 */
	virtual void OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject);
	
	/** 
	 * The child class override should handle initialization; super call is unnecessary, as parent is empty.
	 * Matches declared delegate signature in ListDataObjectBase.
	 */
	virtual void OnOwningListDataObjectChanged(UListDataObjectBase* InOwningModifiedObject,
		const EOptionsListDataModifyReason ModifyReason);
	
	/** 
	 * Syncs editable states between edit conditions of dependent objects.
	 * Matches declared delegate signature of OnOwningListDataObjectChanged.
	 */
	virtual void OnOwningDependencyObjectChanged(UListDataObjectBase* InOwningModifiedDependency,
		const EOptionsListDataModifyReason ModifyReason);
	
	/**
	 * The child class override should handle initialization; super call is expected.
	 * Changes editable state of owned widgets.
	 */
	virtual void OnToggleEditableState(const bool bIsEditable);

	/**
	 * Change the selection state of the owning list view item for highlight coloration.
	 * All other list view widgets will be deselected as only one is allowed.
	 */
	void SelectThisEntryWidget() const;
private:
	////////////////////////////////////
	// Bound Widgets
	//////
	// TODO: Promote the raw pointer to smart pointer for optimization?
	/** Requires AllowPrivateAccess meta specifier since it is marked as BlueprintReadOnly. */
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional, AllowPrivateAccess = "true"))
	UCommonTextBlock* CommonTextSettingDisplayName;
	////////////////////////////////////
	
	UPROPERTY(Transient)
	UListDataObjectBase* CachedOwningDataObject;
};