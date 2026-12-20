// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "FrontendTypes/FrontendEnumTypes.h"
#include "FrontendTypes/FrontendStructTypes.h"

#include "ListDataObjectBase.generated.h"

class UTexture2D;

/** Generates a getter/setter for a supplied member property. The property must be declared to be cached. */
#define LIST_DATA_ACCESSOR(DataType, CachedPropertyName) \
	FORCEINLINE DataType Get##CachedPropertyName() const { return CachedPropertyName; } \
	void Set##CachedPropertyName(DataType In##CachedPropertyName) { CachedPropertyName = In##CachedPropertyName; }

#define LIST_DATA_ACCESSOR_CONST(DataType, CachedPropertyName) \
	FORCEINLINE DataType Get##CachedPropertyName() const { return CachedPropertyName; } \
	void Set##CachedPropertyName(const DataType In##CachedPropertyName) const { CachedPropertyName = In##CachedPropertyName;}

/**
 * Broad class marked as abstract to not allow instantiating directly; it must be subclassed by an asset.
 */
UCLASS(Abstract)
class FRONTENDUI_API UListDataObjectBase : public UObject
{
	GENERATED_BODY()
	
public:
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnListDataChanged, UListDataObjectBase*, EOptionsListDataModifyReason);
	FOnListDataChanged OnListDataChanged;
	FOnListDataChanged OnDependencyDataChanged;
	
	LIST_DATA_ACCESSOR(FName, DataID)
	LIST_DATA_ACCESSOR(FText, DataDisplayName)
	LIST_DATA_ACCESSOR(FText, DescriptionRichText)
	LIST_DATA_ACCESSOR_CONST(FText, DisabledRichText)
	LIST_DATA_ACCESSOR(TSoftObjectPtr<UTexture2D>, SoftDescriptionImage)
	LIST_DATA_ACCESSOR(UListDataObjectBase*, ParentData)
	
	
	/** Returns data of the child class. Empty in base class, to be overriden by subclasses. */
	virtual TArray<UListDataObjectBase*> GetAllChildListData() const { return TArray<UListDataObjectBase*>(); }
	
	/** Returns data of the child class. Empty in base class, to be overriden by subclasses. */
	virtual bool HasAnyChildListData() const { return false; }
	
	/** Returns default value state of the object. Empty in base class, to be overriden by subclasses. */
	virtual bool HasDefaultValue() const { return false; }
	
	/** Returns default value reset state of the object. Empty in base class, to be overriden by subclasses. */
	virtual bool HasOverrideValue() const { return false; }
	
	/** Resets the value state of the object. Empty in base class, to be overriden by subclasses. */
	virtual bool TryResetToDefaultValue() { return false; }
	
	void InitDataObject();
	
	/** 
	 * Applies GameUserSettings changes immediately from UListDataObjectBase::NotifyListDataChanged without
	 * waiting for the UWidgetOptionsScreen::NativeOnDeactivated delegate.
	 * Settings must be backed by UFUNCTION getter/setter and UPROPERTY members in UFrontendGameUserSettings.
	 */
	void SetShouldApplySettingsImmediately(const bool InApplyImmediately) { bShouldApplyChangeImmediately = InApplyImmediately; }
	
	/** Gets called from OptionsDataRegistry to add edit conditions for constructed list data objects. */
	void AddEditCondition(const FOptionsDataEditConditionDescriptor& InEditCondition);
	
	/** Gets called from OptionsDataRegistry to add edit condition dependency list data objects. */
	void AddEditDependencyData(UListDataObjectBase* InDependencyData);
	
	/** Evaluate edit conditions and apply any forced values. Not const: unmet conditions write state. */
	bool IsDataCurrentlyEditable();
	
protected:
	/** Empty in base class; overridden by child classes to handle data initialization. */
	virtual void OnDataObjectInitialized();
	
	/**
	 * Helper function for broadcasting the FOnListDataChanged delegate (shares parameter list).
	 * Notifies GameUserSettings to update.
	 */
	virtual void NotifyListDataChanged(UListDataObjectBase* InModifiedData,
		const EOptionsListDataModifyReason InModifyReason = EOptionsListDataModifyReason::DirectlyModified);
	
	/** Override in child class to allow setting current value to forced. */
	virtual bool CanSetToForcedStringValue(const FString& InForcedValue) const { return false; }
	
	/** Override in child class to specify current-to-forced value mapping. */
	virtual void OnSetForcedStringValue(const FString& InForcedValue) {}
	
	/** Broadcast a new dependency delegate change to dependents. Super call is expected from the child override. */
	virtual void OnEditDependencyChanged(UListDataObjectBase* InModifiedDependencyData,
		const EOptionsListDataModifyReason InModifyReason = EOptionsListDataModifyReason::DirectlyModified);
	
private:
	UPROPERTY(Transient)
	UListDataObjectBase* ParentData;
	
	/**
	 * Container for list object edit conditions.
	 * Note: Transient macro specifier is only allowed for USTRUCT structs.
	 */
	UPROPERTY(Transient)
	TArray<FOptionsDataEditConditionDescriptor> EditConditionDescriptors;
	
	FName DataID;
	FText DataDisplayName;
	
	/** Displays multiple styles in one text block. */
	FText DescriptionRichText;
	
	/** Mutable so the const setter used by IsDataCurrentlyEditable can cache the disabled reason. */
	mutable FText DisabledRichText;
	
	/** Sets the image for displaying in list data item description panel. */
	TSoftObjectPtr<UTexture2D> SoftDescriptionImage;
	
	bool bShouldApplyChangeImmediately = false;
};