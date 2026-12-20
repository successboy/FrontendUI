// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/DataObjects/ListDataObjectKeyRemap.h"
#include "CommonInputBaseTypes.h"
#include "CommonInputSubsystem.h"
#include "FrontendDebugHelper.h"

void UListDataObjectKeyRemap::InitKeyRemapData(
	UEnhancedInputUserSettings* InOwningInputUserSettings,
	UEnhancedPlayerMappableKeyProfile* InKeyProfile,
	const ECommonInputType InDesiredInputKeyType,
	const FPlayerKeyMapping& InOwningPlayerMapping)
{
	CachedOwningInputUserSettings = InOwningInputUserSettings;
	CachedOwningMappableKeyProfile = InKeyProfile;
	CachedDesiredInputKeyType = InDesiredInputKeyType;
	CachedOwningMappingName = InOwningPlayerMapping.GetMappingName();
	CachedOwningMappableKeySlot = InOwningPlayerMapping.GetSlot();
}

FSlateBrush UListDataObjectKeyRemap::GetIconFromCurrentKey() const
{
	check(CachedOwningInputUserSettings);
	
	FSlateBrush FoundBrush;
	
	const UCommonInputSubsystem* CommonInputSubsystem =
		UCommonInputSubsystem::Get(CachedOwningInputUserSettings->GetLocalPlayer());
	
	check (CommonInputSubsystem);
	
	// Set the brush output when retrieved successfully, for displaying the key icon.
	const bool bHasFoundBrush = UCommonInputPlatformSettings::Get()->TryGetInputBrush(
		FoundBrush,
		GetOwningKeyMapping()->GetCurrentKey(),
		CachedDesiredInputKeyType,
		CommonInputSubsystem->GetCurrentGamepadName());
	
	if (!bHasFoundBrush)
	{
		FrontendDebug::PrintMessage(FString::Printf(
			TEXT("Couldn't find an icon for the key='%s', empty brush applied."),
			*GetOwningKeyMapping()->GetDisplayName().ToString()));
	}
	
	return FoundBrush;
}

FPlayerKeyMapping* UListDataObjectKeyRemap::GetOwningKeyMapping() const
{
	check(CachedOwningMappableKeyProfile);
	
	// Construct the needed args for UEnhancedPlayerMappableKeyProfile::FindKeyMapping.
	FMapPlayerKeyArgs Args;
	Args.MappingName = CachedOwningMappingName;
	Args.Slot = CachedOwningMappableKeySlot;
	
	return CachedOwningMappableKeyProfile->FindKeyMapping(Args);
}

void UListDataObjectKeyRemap::BindNewInputKey(const FKey& InNewKey)
{
	check(CachedOwningInputUserSettings);
	
	// Construct the needed args for UEnhancedInputUserSettings::MapPlayerKey.
	FMapPlayerKeyArgs Args;
	Args.MappingName = CachedOwningMappingName;
	Args.Slot = CachedOwningMappableKeySlot;
	Args.NewKey = InNewKey;
	
	FGameplayTagContainer TagContainer;
	
	CachedOwningInputUserSettings->MapPlayerKey(Args, TagContainer);
	CachedOwningInputUserSettings->SaveSettings();
	NotifyListDataChanged(this);
}

bool UListDataObjectKeyRemap::HasDefaultValue() const
{
	return GetOwningKeyMapping()->GetDefaultKey().IsValid();
}

bool UListDataObjectKeyRemap::HasOverrideValue() const
{
	// Check that the current key is not the default key.
	return HasDefaultValue() && GetOwningKeyMapping()->IsCustomized();
}

bool UListDataObjectKeyRemap::TryResetToDefaultValue()
{
	if (HasOverrideValue())
	{
		check(CachedOwningInputUserSettings);
		
		GetOwningKeyMapping()->ResetToDefault();
		CachedOwningInputUserSettings->SaveSettings();
		NotifyListDataChanged(this, EOptionsListDataModifyReason::ResetToDefault);
		return true;
	}
	
	return false;
}