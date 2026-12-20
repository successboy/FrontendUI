// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ListDataObjectValue.h"

#include "ListDataObjectString.generated.h"

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UListDataObjectString : public UListDataObjectValue
{
	GENERATED_BODY()
	
public:
	///////////////////
	// Getters of protected variable members.
	FORCEINLINE const TArray<FText>& GetAvailableOptionsDisplayNames() const { return AvailableOptionsDisplayNames; }
	FORCEINLINE const TArray<FString>& GetAvailableOptions() const { return AvailableOptions; }
	FORCEINLINE const FText& GetCurrentDisplayText() const { return CurrentDisplayText; }
	FORCEINLINE const FString& GetCurrentStringValue() const { return CurrentStringValue; }
	///////////////////
	
	/**
	 * Adds synced string/text values to parallel arrays; String used internally, text displays in UI.
	 * Note: Rotators will not update unless backed by dynamic getter/setter to store the GameUserSettings CVar,
	 * as there is a getter/setter check in UListDataObjectString::AdvanceToNextOption for NotifyListDataModified.
	 */
	void AddDynamicOption(const FString& InCVarString, const FText& InDisplayText);
	
	void AdvanceToNextOption();
	void BackToPreviousOption();
	
	/** Stores the current internal value of the option from its current rotator text. */
	void OnOptionRotated(const FText& InNewSelectedText);
	
protected:
	TArray<FString> AvailableOptions;
	TArray<FText> AvailableOptionsDisplayNames;
	FString CurrentStringValue;
	FText CurrentDisplayText;
	
	//~ Begin UListDataObjectBase interface.
	virtual void OnDataObjectInitialized() override;
	virtual bool HasOverrideValue() const override
	{
		return HasDefaultValue() && CurrentStringValue != GetDefaultValueAsString();
	}
	virtual bool TryResetToDefaultValue() override;
	virtual bool CanSetToForcedStringValue(const FString& InForcedValue) const override;
	virtual void OnSetForcedStringValue(const FString& InForcedValue) override;
	//~ End UListDataObjectBase interface.
	
	/** Convert string value to text display name. Returns the success state of the conversion. */
	bool TrySetDisplayTextFromStringValue(const FString& InStringValue);

private:

};

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UListDataObjectStringBool : public UListDataObjectString
{
	GENERATED_BODY()
	
public:
	void OverrideDisplayText(const FText& InNewDisplayText, const bool bIsTrueText);
	void SetStringBoolDefaultValue(const bool bIsTrueString);
	
protected:
	//~ Begin UListDataObjectString interface.
	virtual void OnDataObjectInitialized() override;
	//~ End UListDataObjectString interface.
	
private:
	/** String representation of internal boolean value. */
	const FString TrueString = TEXT("true");
	
	/** String representation of internal boolean value. */
	const FString FalseString = TEXT("false");
	
	/** Add default bool string values to AvailableOptions if non-existent. */
	void TryInitBoolValue();
};

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UListDataObjectStringEnum : public UListDataObjectString
{
	GENERATED_BODY()
	
public:
	/** Add an enumerator to the enumeration type. This is for matching native enum signatures. */
	template<typename EnumType>
	void AddEnumOption(EnumType InEnumOption, const FText& InDisplayText)
	{
		const UEnum* Enum = StaticEnum<EnumType>();
		const FString ConvertedEnumString = Enum->GetNameStringByValue(static_cast<int64>(InEnumOption));
		AddDynamicOption(ConvertedEnumString, InDisplayText);
	}
	
	template<typename EnumType>
	EnumType GetCurrentValueAsEnum() const
	{
		const UEnum* Enum = StaticEnum<EnumType>();
		const int64 Value = Enum->GetValueByNameString(CurrentStringValue);
		
		// Fallback to default value instead of invalid enum.
		return Value != INDEX_NONE
			? static_cast<EnumType>(Value)
			: static_cast<EnumType>(0);
	}
	
	template<typename EnumType>
	void SetDefaultValueFromEnumOption(EnumType InEnumOption)
	{
		const UEnum* Enum = StaticEnum<EnumType>();
		const FString ConvertedEnumString = Enum->GetNameStringByValue(static_cast<int64>(InEnumOption));
		SetDefaultValueFromString(ConvertedEnumString);
	}
protected:
	
private:
	
};

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UListDataObjectStringInteger : public UListDataObjectString
{
	GENERATED_BODY()
	
public:
	void AddIntegerOption(const int32 InIntegerValue, const FText& InDisplayText);

protected:
	//~ Begin UListDataObjectString interface.
	virtual void OnDataObjectInitialized() override;
	//~ End UListDataObjectString interface.
	
	//~ Begin UListDataObjectBase interface.
	virtual void OnEditDependencyChanged(UListDataObjectBase* InModifiedDependencyData,
		const EOptionsListDataModifyReason InModifyReason = EOptionsListDataModifyReason::DirectlyModified) override;
	//~ End UListDataObjectBase interface.

private:
};