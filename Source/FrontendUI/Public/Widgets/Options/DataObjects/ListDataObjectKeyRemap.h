// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/Options/DataObjects/ListDataObjectBase.h"
#include "CommonInputTypeEnum.h"
#include "UserSettings/EnhancedInputUserSettings.h"

#include "ListDataObjectKeyRemap.generated.h"

class UEnhancedInputUserSettings;
class UEnhancedPlayerMappableKeyProfile;

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UListDataObjectKeyRemap : public UListDataObjectBase
{
	GENERATED_BODY()
	
public:
	//~ Begin UListDataObjectBase interface.
	virtual bool HasDefaultValue() const override;
	virtual bool HasOverrideValue() const override;
	virtual bool TryResetToDefaultValue() override;
	//~ End UListDataObjectBase interface.
	
	/** Caches the Enhanced Input settings. */
	void InitKeyRemapData(
		UEnhancedInputUserSettings* InOwningInputUserSettings,
		UEnhancedPlayerMappableKeyProfile* InKeyProfile,
		const ECommonInputType InDesiredInputKeyType,
		const FPlayerKeyMapping& InOwningPlayerMapping);
	
	/** Gets the icon defined in CommonInputBaseControllerData class assets. */
	FSlateBrush GetIconFromCurrentKey() const;
	
	FORCEINLINE ECommonInputType GetDesiredInputKeyType() const { return CachedDesiredInputKeyType; }
	
	/** Thin wrapper to bind the newly pressed key to the existing player mapped key. */
	void BindNewInputKey(const FKey& InNewKey);
	
protected:
	
private:
	// Marking as transient for automatic pointer garbage collection.
	UPROPERTY(Transient)
	UEnhancedInputUserSettings* CachedOwningInputUserSettings;
	
	UPROPERTY(Transient)
	UEnhancedPlayerMappableKeyProfile* CachedOwningMappableKeyProfile;
	
	ECommonInputType CachedDesiredInputKeyType;
	FName CachedOwningMappingName;
	EPlayerMappableKeySlot CachedOwningMappableKeySlot;
	
	FPlayerKeyMapping* GetOwningKeyMapping() const;
};