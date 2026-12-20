// Copyright MODogma. All Rights Reserved.

#pragma once

#include "FrontendStructTypes.generated.h"

USTRUCT()
struct FOptionsDataEditConditionDescriptor
{
	GENERATED_BODY()
	
public:
	/** Sets the EditConditionFunc pointer. */
	void SetEditConditionFunc(const TFunction<bool()>& InEditConditionFunc)
	{
		EditConditionFunc = InEditConditionFunc;
	}
	
	/** Checks the validity of the struct through the EditConditionFunc pointer.  */
	bool IsValid() const
	{
		return EditConditionFunc != nullptr;
	}
	
	bool IsEditConditionMet() const
	{
		if (IsValid())
		{
			// Return the TFunction's return boolean.
			return EditConditionFunc();
		}
		
		return true;
	}

	FString GetDisabledRichReason() const
	{
		return DisabledRichReason;
	}
	
	void SetDisabledRichReason(const FString& InDisabledRichReason)
	{
		DisabledRichReason = InDisabledRichReason;
	}

	bool HasForcedStringValue() const
	{
		return DisabledForcedStringValue.IsSet();
	}
	
	FString GetDisabledForcedStringValue() const
	{
		return DisabledForcedStringValue.GetValue();
	}
	
	/** Falls back to the specified value when disabled by an edit condition. */
	void SetDisabledForcedStringValue (const FString& InDisabledForcedStringValue)
	{
		DisabledForcedStringValue = InDisabledForcedStringValue;
	}

private:
	/** Temporary lambda-like object function for storing and returning the edit condition. */
	TFunction<bool()> EditConditionFunc;
	
	/** This is not a FText, for now, for easier maintenance. */
	FString DisabledRichReason = TEXT("Disabled until other options are set.");
	TOptional<FString> DisabledForcedStringValue;
};