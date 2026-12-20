// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/OptionsDataRegistry.h"

#include "EnhancedInputSubsystems.h"
#include "Widgets/Options/DataObjects/ListDataObjectCollection.h"
#include "Widgets/Options/DataObjects/ListDataObjectString.h"
#include "Widgets/Options/OptionsDataInteractionHelper.h"
#include "Widgets/Options/DataObjects/ListDataObjectScalar.h"
#include "Widgets/Options/DataObjects/ListDataObjectStringResolution.h"
#include "FrontendSettings/FrontendGameUserSettings.h"
#include "FrontendTypes/FrontendStructTypes.h"
#include "FrontendFunctionLibrary.h"
#include "FrontendGameplayTags.h"
#include "PlayerMappableKeySettings.h"
#include "Internationalization/StringTableRegistry.h"
#include "UserSettings/EnhancedInputUserSettings.h"
#include "Widgets/Options/DataObjects/ListDataObjectKeyRemap.h"

#define LOCTEXT_NAMESPACE "OptionsDataRegistry"

/** Constructs the data interaction helper from getter/setter function path to mutate values in GameUserSettings.ini. */
#define MAKE_OPTIONS_DATA_CONTROL(SetterOrGetterFuncName) \
	MakeShared<FOptionsDataInteractionHelper>(\
	GET_FUNCTION_NAME_STRING_CHECKED(UFrontendGameUserSettings, SetterOrGetterFuncName))

/** Constructs the LOCTABLE using fixed raw text relative string table asset path. */
#define GET_DESCRIPTION(InKey) \
	LOCTABLE("/Game/UI/StringTable/ST_OptionsScreenDescription.ST_OptionsScreenDescription", InKey)

void UOptionsDataRegistry::InitOptionsDataRegistry(const ULocalPlayer* InOwningLocalPlayer)
{
	InitGameplayCollectionTab();
	InitAudioCollectionTab();
	InitGraphicsCollectionTab();
	InitControlsCollectionTab(InOwningLocalPlayer);
	InitPrivacyCollectionTab();
}

void UOptionsDataRegistry::InitGameplayCollectionTab()
{
	// Construct the tab object.
	UListDataObjectCollection* TabCollection = NewObject<UListDataObjectCollection>();
	TabCollection->SetDataID(FName("GameplayTabCollection"));
	TabCollection->SetDataDisplayName(LOCTEXT("Gameplay", "Gameplay"));
	
	// This is the full code for constructing the data interaction helper; replaced with a macro for reusability.
	// Native GET_FUNCTION_NAME* macro retrieves the function paths for
	// the FOptionsDataInteractionHelper constructor.
	// TSharedPtr<FOptionsDataInteractionHelper> ConstructedHelper = MakeShared<FOptionsDataInteractionHelper>(GET_FUNCTION_NAME_STRING_CHECKED(UFrontendGameUserSettings, GetGameDifficulty));
	
	UListDataObjectString* Difficulty = NewObject<UListDataObjectString>();
	Difficulty->SetDataID(FName("Difficulty"));
	Difficulty->SetDataDisplayName(LOCTEXT("Difficulty", "Difficulty"));
	Difficulty->SetDescriptionRichText(GET_DESCRIPTION("DifficultyDescKey"));
	Difficulty->AddDynamicOption(TEXT("Easy"), LOCTEXT("Easy", "Easy"));
	Difficulty->AddDynamicOption(TEXT("Regular"), LOCTEXT("Regular", "Regular"));
	Difficulty->AddDynamicOption(TEXT("Hard"), LOCTEXT("Hard", "Hard"));
	Difficulty->AddDynamicOption(TEXT("Insane"), LOCTEXT("Insane", "Insane"));
	Difficulty->SetDefaultValueFromString(TEXT("Regular"));
	Difficulty->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetGameDifficulty));
	Difficulty->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetGameDifficulty));
	Difficulty->SetShouldApplySettingsImmediately(true);
	
	UListDataObjectString* TestItem = NewObject<UListDataObjectString>();
	TestItem->SetDataID(FName("TestSetting"));
	TestItem->SetDataDisplayName(LOCTEXT("TestSetting", "Test Setting"));
	TestItem->SetDescriptionRichText(GET_DESCRIPTION("TestSettingDescKey"));
	TestItem->AddDynamicOption(TEXT("TestSettingA"), LOCTEXT("TestSettingA", "Test Setting A!"));
	// More options are not necessary, as display text is enforced to be backed by a valid dynamic getter/setter.
	// TestItem->AddDynamicOption(TEXT("TestSettingB"), LOCTEXT("TestSettingB", "TestSettingB"));
	TestItem->SetDefaultValueFromString(TEXT("TestSettingA"));
	TestItem->SetSoftDescriptionImage(
		UFrontendFunctionLibrary::GetOptionsSoftImageByTag(FrontendGameplayTags::Frontend_Image_TestImage));
	TestItem->SetShouldApplySettingsImmediately(true);
	
	TabCollection->AddChildListData(Difficulty);
	TabCollection->AddChildListData(TestItem);
	
	RegisteredOptionsTabCollections.Add(TabCollection);
}

void UOptionsDataRegistry::InitAudioCollectionTab()
{
	// Construct the tab object.
	UListDataObjectCollection* TabCollection = NewObject<UListDataObjectCollection>();
	TabCollection->SetDataID(FName("AudioTabCollection"));
	TabCollection->SetDataDisplayName(LOCTEXT("Audio", "Audio"));
	
	/////////////////////////
	// Volume category.
	///////
	UListDataObjectCollection* VolumeCollection = NewObject<UListDataObjectCollection>();
	VolumeCollection->SetDataID(FName("VolumeCollection"));
	VolumeCollection->SetDataDisplayName(LOCTEXT("Volume", "Volume"));
	
	// Overall volume.
	UListDataObjectScalar* OverallVolume = NewObject<UListDataObjectScalar>();
	OverallVolume->SetDataID(FName("OverallVolume"));
	OverallVolume->SetDataDisplayName(LOCTEXT("OverallVolume", "Overall Volume"));
	OverallVolume->SetDescriptionRichText(GET_DESCRIPTION("OverallVolumeDescKey"));
	OverallVolume->SetDisplayValueRange(TRange<float>(0.0f, 1.0f));
	OverallVolume->SetClampedValueRange(TRange<float>(0.0f, 1.0f));
	OverallVolume->SetSliderStepSize(0.01f);
	OverallVolume->SetDefaultValueFromString(LexToString(0.5f)); // Half of clamped range for slider-middle.
	OverallVolume->SetDisplayNumericType(ECommonNumericType::Percentage);
	OverallVolume->SetNumericFormattingOptions(UListDataObjectScalar::NoDecimal()); // NoDecimal=50% Decimal=50.5%
	OverallVolume->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetOverallVolume));
	OverallVolume->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetOverallVolume));
	OverallVolume->SetShouldApplySettingsImmediately(true);
	
	// Music volume.
	UListDataObjectScalar* MusicVolume = NewObject<UListDataObjectScalar>();
	MusicVolume->SetDataID(FName("MusicVolume"));
	MusicVolume->SetDataDisplayName(LOCTEXT("MusicVolume", "Music Volume"));
	MusicVolume->SetDescriptionRichText(GET_DESCRIPTION("MusicVolumeDescKey"));
	MusicVolume->SetDisplayValueRange(TRange<float>(0.0f, 1.0f));
	MusicVolume->SetClampedValueRange(TRange<float>(0.0f, 1.0f));
	MusicVolume->SetSliderStepSize(0.01f);
	MusicVolume->SetDefaultValueFromString(LexToString(0.5f)); // Half of clamped range for slider-middle.
	MusicVolume->SetDisplayNumericType(ECommonNumericType::Percentage);
	MusicVolume->SetNumericFormattingOptions(UListDataObjectScalar::NoDecimal()); // NoDecimal=50% Decimal=50.5%
	MusicVolume->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetMusicVolume));
	MusicVolume->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetMusicVolume));
	MusicVolume->SetShouldApplySettingsImmediately(true);
	
	// SFX Volume.
	UListDataObjectScalar* EffectsVolume = NewObject<UListDataObjectScalar>();
	EffectsVolume->SetDataID(FName("EffectsVolume"));
	EffectsVolume->SetDataDisplayName(LOCTEXT("EffectsVolume", "Sound Effects Volume"));
	EffectsVolume->SetDescriptionRichText(GET_DESCRIPTION("EffectsVolumeDescKey"));
	EffectsVolume->SetDisplayValueRange(TRange<float>(0.0f, 1.0f));
	EffectsVolume->SetClampedValueRange(TRange<float>(0.0f, 1.0f));
	EffectsVolume->SetSliderStepSize(0.01f);
	EffectsVolume->SetDefaultValueFromString(LexToString(0.5f)); // Half of clamped range for slider-middle.
	EffectsVolume->SetDisplayNumericType(ECommonNumericType::Percentage);
	EffectsVolume->SetNumericFormattingOptions(UListDataObjectScalar::NoDecimal()); // NoDecimal=50% Decimal=50.5%
	EffectsVolume->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetEffectsVolume));
	EffectsVolume->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetEffectsVolume));
	EffectsVolume->SetShouldApplySettingsImmediately(true);
	
	/////////////////////////
	// Sound category.
	///////
	UListDataObjectCollection* SoundCollection = NewObject<UListDataObjectCollection>();
	SoundCollection->SetDataID(FName("SoundCollection"));
	SoundCollection->SetDataDisplayName(LOCTEXT("Sound", "Sound"));
	
	// Background Audio.
	UListDataObjectStringBool* BackgroundAudio = NewObject<UListDataObjectStringBool>();
	BackgroundAudio->SetDataID(FName("BackgroundAudio"));
	BackgroundAudio->SetDataDisplayName(LOCTEXT("BackgroundAudio", "Background Audio"));
	BackgroundAudio->SetDescriptionRichText(GET_DESCRIPTION(
		"BackgroundAudioDescKey"));
	BackgroundAudio->OverrideDisplayText(LOCTEXT("Enabled", "Enabled"), true);
	BackgroundAudio->OverrideDisplayText(LOCTEXT("Disabled", "Disabled"), false);
	BackgroundAudio->SetStringBoolDefaultValue(true);
	BackgroundAudio->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetBackgroundAudioEnabled));
	BackgroundAudio->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetBackgroundAudioEnabled));
	BackgroundAudio->SetShouldApplySettingsImmediately(true);
	
	// HDR Audio.
	UListDataObjectStringBool* HDRAudio = NewObject<UListDataObjectStringBool>();
	HDRAudio->SetDataID(FName("HDRAudio"));
	HDRAudio->SetDataDisplayName(LOCTEXT("HDRAudio", "HDR Audio"));
	HDRAudio->SetDescriptionRichText(GET_DESCRIPTION("HDRAudioDescKey"));
	HDRAudio->SetStringBoolDefaultValue(false);
	HDRAudio->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetHDRAudioEnabled));
	HDRAudio->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetHDRAudioEnabled));
	HDRAudio->SetShouldApplySettingsImmediately(true);
	/////////////////////////
	
	// Volume category.
	TabCollection->AddChildListData(VolumeCollection); // Nested collection becomes a category heading.
	TabCollection->AddChildListData(OverallVolume);
	TabCollection->AddChildListData(MusicVolume);
	TabCollection->AddChildListData(EffectsVolume);
	
	// Sound category.
	TabCollection->AddChildListData(SoundCollection); // Nested collection becomes a category heading.
	TabCollection->AddChildListData(BackgroundAudio);
	TabCollection->AddChildListData(HDRAudio);
	
	RegisteredOptionsTabCollections.Add(TabCollection);
}

// There are native settings for these which may be better than adding new names, see GameUserSettings.ini; Ex:
// ResolutionSizeX/Y, FullscreenMode, bUseDynamicResolution, bUseVSync.
void UOptionsDataRegistry::InitGraphicsCollectionTab()
{
	// Construct the tab object.
	UListDataObjectCollection* TabCollection = NewObject<UListDataObjectCollection>();
	TabCollection->SetDataID(FName("GraphicsTabCollection"));
	TabCollection->SetDataDisplayName(LOCTEXT("Graphics", "Graphics"));
	UListDataObjectStringEnum* CreatedWindowMode = nullptr;
	
	/////////////////////////
	// Display category.
	///////
	UListDataObjectCollection* DisplayCollection = NewObject<UListDataObjectCollection>();
	DisplayCollection->SetDataID(FName("DisplayTabCollection"));
	DisplayCollection->SetDataDisplayName(LOCTEXT("Display", "Display"));
	
	// Edit condition for enabling Window Mode setting.
	FOptionsDataEditConditionDescriptor PackageBuildOnlyCondition;
	PackageBuildOnlyCondition.SetEditConditionFunc([]() -> bool
	{
		const bool bIsEditor = GIsEditor || GIsPlayInEditorWorld;
		
		return !bIsEditor;
	});
	PackageBuildOnlyCondition.SetDisabledRichReason(
		TEXT("\n\n<Disabled>This setting can only be modified in a package build.</>"));
	
	UListDataObjectStringEnum* WindowMode = NewObject<UListDataObjectStringEnum>();
	WindowMode->SetDataID(FName("WindowMode"));
	WindowMode->SetDataDisplayName(LOCTEXT("WindowMode", "Window Mode"));
	WindowMode->SetDescriptionRichText(GET_DESCRIPTION("WindowModeDescKey"));
	WindowMode->AddEnumOption(EWindowMode::WindowedFullscreen, LOCTEXT("BorderlessWindow", "Borderless Window"));
	WindowMode->AddEnumOption(EWindowMode::Fullscreen, LOCTEXT("Fullscreen", "Full Screen"));
	WindowMode->AddEnumOption(EWindowMode::Windowed , LOCTEXT("Windowed", "Windowed"));
	WindowMode->SetDefaultValueFromEnumOption(EWindowMode::WindowedFullscreen);
	WindowMode->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetFullscreenMode));
	WindowMode->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetFullscreenMode));
	WindowMode->SetShouldApplySettingsImmediately(true);
	WindowMode->AddEditCondition(PackageBuildOnlyCondition);
	CreatedWindowMode = WindowMode;
	
	// Edit condition for enabling Resolution setting.
	FOptionsDataEditConditionDescriptor WindowModeEditCondition;
	WindowModeEditCondition.SetEditConditionFunc([CreatedWindowMode]() -> bool
	{
		// Allow editing of resolution only when not in borderless window mode.
		return CreatedWindowMode->GetCurrentValueAsEnum<EWindowMode::Type>() != EWindowMode::WindowedFullscreen;
	});
	WindowModeEditCondition.SetDisabledRichReason(
		TEXT("\n\n<Disabled>Resolution is not adjustable when Window Mode is Borderless Window. The maximum allowed resolution will be used.</>"));

	UListDataObjectStringResolution* Resolution = NewObject<UListDataObjectStringResolution>();
	Resolution->SetDataID(FName("Resolution"));
	Resolution->SetDataDisplayName(LOCTEXT("Resolution", "Resolution"));
	Resolution->SetDescriptionRichText(GET_DESCRIPTION("ResolutionDescKey"));
	// Resolution->SetDefaultValueFromString(TEXT("Native"));
	Resolution->InitResolutionValues();
	Resolution->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetScreenResolution));
	Resolution->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetScreenResolution));
	Resolution->SetShouldApplySettingsImmediately(true);
	Resolution->AddEditCondition(PackageBuildOnlyCondition);
	Resolution->AddEditCondition(WindowModeEditCondition);
	Resolution->AddEditDependencyData(CreatedWindowMode);
	WindowModeEditCondition.SetDisabledForcedStringValue(Resolution->GetNativeResolution());
	
	/////////////////////////
	// Graphics category.
	///////
	UListDataObjectCollection* GraphicsCollection = NewObject<UListDataObjectCollection>();
	GraphicsCollection->SetDataID(FName("GraphicsTabCollection"));
	GraphicsCollection->SetDataDisplayName(LOCTEXT("Graphics", "Graphics"));
	
	UListDataObjectScalar* DisplayGamma = NewObject<UListDataObjectScalar>();
	DisplayGamma->SetDataID(FName("DisplayGamma"));
	DisplayGamma->SetDataDisplayName(LOCTEXT("Gamma", "Gamma"));
	DisplayGamma->SetDescriptionRichText(GET_DESCRIPTION("DisplayGammaDescKey"));
	DisplayGamma->SetDisplayValueRange(TRange<float>(0.0f, 1.0f));
	DisplayGamma->SetClampedValueRange(TRange<float>(1.7f, 2.7f)); // Epic default = 2.2f.
	DisplayGamma->SetSliderStepSize(0.01f);
	DisplayGamma->SetDefaultValueFromString(LexToString(2.2f));
	DisplayGamma->SetDisplayNumericType(ECommonNumericType::Percentage);
	DisplayGamma->SetNumericFormattingOptions(UListDataObjectScalar::NoDecimal());
	DisplayGamma->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetCurrentDisplayGamma));
	DisplayGamma->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetCurrentDisplayGamma));
	
	UListDataObjectStringInteger* OverallQuality = NewObject<UListDataObjectStringInteger>();
	OverallQuality->SetDataID(FName("OverallQuality"));
	OverallQuality->SetDataDisplayName(LOCTEXT("OverallQuality", "Overall Quality"));
	OverallQuality->SetDescriptionRichText(GET_DESCRIPTION("OverallQualityDescKey"));
	OverallQuality->AddIntegerOption(0, LOCTEXT("Low", "Low"));
	OverallQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	OverallQuality->AddIntegerOption(2, LOCTEXT("High", "High"));
	OverallQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// OverallQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// TODO: This int string lookup works, but the screen print throws a "failed to reset".
	OverallQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	OverallQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetOverallScalabilityLevel));
	OverallQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetOverallScalabilityLevel));
	OverallQuality->SetShouldApplySettingsImmediately(true);
	
	UListDataObjectScalar* ResolutionScale = NewObject<UListDataObjectScalar>();
	ResolutionScale->SetDataID(FName("ResolutionScale"));
	ResolutionScale->SetDataDisplayName(LOCTEXT("ResolutionScale", "Resolution Scale"));
	ResolutionScale->SetDescriptionRichText(GET_DESCRIPTION("ResolutionScaleDescKey"));
	ResolutionScale->SetDisplayValueRange(TRange<float>(0.0f, 1.0f));
	ResolutionScale->SetClampedValueRange(TRange<float>(0.0f, 1.0f));
	ResolutionScale->SetSliderStepSize(0.01f);
	ResolutionScale->SetDisplayNumericType(ECommonNumericType::Percentage);
	ResolutionScale->SetNumericFormattingOptions(UListDataObjectScalar::NoDecimal());
	ResolutionScale->SetDefaultValueFromString(LexToString(1.0f));
	ResolutionScale->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetResolutionScaleNormalized));
	ResolutionScale->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetResolutionScaleNormalized));
	ResolutionScale->SetShouldApplySettingsImmediately(true);
	ResolutionScale->AddEditDependencyData(OverallQuality);
	OverallQuality->AddEditDependencyData(ResolutionScale); // Two-way dependency.
	
	UListDataObjectStringInteger* GlobalIlluminationQuality = NewObject<UListDataObjectStringInteger>();
	GlobalIlluminationQuality->SetDataID(FName("GlobalIlluminationQuality"));
	GlobalIlluminationQuality->SetDataDisplayName(LOCTEXT("GlobalIlluminationQuality", "Global Illumination Quality"));
	GlobalIlluminationQuality->SetDescriptionRichText(GET_DESCRIPTION("GlobalIlluminationQualityDescKey"));
	GlobalIlluminationQuality->AddIntegerOption(0, LOCTEXT("Low", "Low"));
	GlobalIlluminationQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	GlobalIlluminationQuality->AddIntegerOption(2, LOCTEXT("High", "High"));
	GlobalIlluminationQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// GlobalIlluminationQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// TODO: This int string lookup works, but the screen print throws a "failed to reset".
	GlobalIlluminationQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	GlobalIlluminationQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetGlobalIlluminationQuality));
	GlobalIlluminationQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetGlobalIlluminationQuality));
	GlobalIlluminationQuality->SetShouldApplySettingsImmediately(true);
	GlobalIlluminationQuality->AddEditDependencyData(OverallQuality);
	OverallQuality->AddEditDependencyData(GlobalIlluminationQuality); // Two-way dependency.
	
	UListDataObjectStringInteger* ShadowQuality = NewObject<UListDataObjectStringInteger>();
	ShadowQuality->SetDataID(FName("ShadowQuality"));
	ShadowQuality->SetDataDisplayName(LOCTEXT("ShadowQuality", "Shadow Quality"));
	ShadowQuality->SetDescriptionRichText(GET_DESCRIPTION("ShadowQualityDescKey"));
	ShadowQuality->AddIntegerOption(0, LOCTEXT("Low", "Low"));
	ShadowQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	ShadowQuality->AddIntegerOption(2, LOCTEXT("High", "High"));
	ShadowQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// ShadowQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// TODO: This int string lookup works, but the screen print throws a "failed to reset".
	ShadowQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	ShadowQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetShadowQuality));
	ShadowQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetShadowQuality));
	ShadowQuality->SetShouldApplySettingsImmediately(true);
	ShadowQuality->AddEditDependencyData(OverallQuality);
	OverallQuality->AddEditDependencyData(ShadowQuality); // Two-way dependency.
	
	UListDataObjectStringInteger* AntiAliasingQuality = NewObject<UListDataObjectStringInteger>();
	AntiAliasingQuality->SetDataID(FName("AntiAliasingQuality"));
	AntiAliasingQuality->SetDataDisplayName(LOCTEXT("AntiAliasingQuality", "Anti-aliasing Quality"));
	AntiAliasingQuality->SetDescriptionRichText(GET_DESCRIPTION("AntiAliasingQualityDescKey"));
	AntiAliasingQuality->AddIntegerOption(0, LOCTEXT("Low", "Low"));
	AntiAliasingQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	AntiAliasingQuality->AddIntegerOption(2, LOCTEXT("High", "High"));
	AntiAliasingQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// AntiAliasingQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// TODO: This int string lookup works, but the screen print throws a "failed to reset".
	AntiAliasingQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	AntiAliasingQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetAntiAliasingQuality));
	AntiAliasingQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetAntiAliasingQuality));
	AntiAliasingQuality->SetShouldApplySettingsImmediately(true);
	AntiAliasingQuality->AddEditDependencyData(OverallQuality);
	OverallQuality->AddEditDependencyData(AntiAliasingQuality); // Two-way dependency.
	
	UListDataObjectStringInteger* ViewDistanceQuality = NewObject<UListDataObjectStringInteger>();
	ViewDistanceQuality->SetDataID(FName("ViewDistanceQuality"));
	ViewDistanceQuality->SetDataDisplayName(LOCTEXT("ViewDistanceQuality", "View Distance Quality"));
	ViewDistanceQuality->SetDescriptionRichText(GET_DESCRIPTION("ViewDistanceQualityDescKey"));
	ViewDistanceQuality->AddIntegerOption(0, LOCTEXT("Near", "Near"));
	ViewDistanceQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	ViewDistanceQuality->AddIntegerOption(2, LOCTEXT("Far", "Far"));
	ViewDistanceQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// ViewDistanceQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// TODO: This int string lookup works, but the screen print throws a "failed to reset".
	ViewDistanceQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	ViewDistanceQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetViewDistanceQuality));
	ViewDistanceQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetViewDistanceQuality));
	ViewDistanceQuality->SetShouldApplySettingsImmediately(true);
	ViewDistanceQuality->AddEditDependencyData(OverallQuality);
	OverallQuality->AddEditDependencyData(ViewDistanceQuality); // Two-way dependency.
	
	UListDataObjectStringInteger* TextureQuality = NewObject<UListDataObjectStringInteger>();
	TextureQuality->SetDataID(FName("TextureQuality"));
	TextureQuality->SetDataDisplayName(LOCTEXT("TextureQuality", "Texture Quality"));
	TextureQuality->SetDescriptionRichText(GET_DESCRIPTION("TextureQualityDescKey"));
	TextureQuality->AddIntegerOption(0, LOCTEXT("Low", "Low"));
	TextureQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	TextureQuality->AddIntegerOption(2, LOCTEXT("High", "High"));
	TextureQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// TextureQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// TODO: This int string lookup works, but the screen print throws a "failed to reset".
	TextureQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	TextureQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetTextureQuality));
	TextureQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetTextureQuality));
	TextureQuality->SetShouldApplySettingsImmediately(true);
	TextureQuality->AddEditDependencyData(OverallQuality);
	OverallQuality->AddEditDependencyData(TextureQuality); // Two-way dependency.
	
	UListDataObjectStringInteger* EffectsQuality = NewObject<UListDataObjectStringInteger>();
	EffectsQuality->SetDataID(FName("EffectsQuality"));
	EffectsQuality->SetDataDisplayName(LOCTEXT("EffectsQuality", "Effects Quality"));
	EffectsQuality->SetDescriptionRichText(GET_DESCRIPTION("EffectsQualityDescKey"));
	EffectsQuality->AddIntegerOption(0, LOCTEXT("Low", "Low"));
	EffectsQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	EffectsQuality->AddIntegerOption(2, LOCTEXT("High", "High"));
	EffectsQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// EffectsQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// TODO: This int string lookup works, but the screen print throws a "failed to reset".
	EffectsQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	EffectsQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetVisualEffectQuality));
	EffectsQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetVisualEffectQuality));
	EffectsQuality->SetShouldApplySettingsImmediately(true);
	EffectsQuality->AddEditDependencyData(OverallQuality);
	OverallQuality->AddEditDependencyData(EffectsQuality); // Two-way dependency.
	
	UListDataObjectStringInteger* FoliageQuality = NewObject<UListDataObjectStringInteger>();
	FoliageQuality->SetDataID(FName("FoliageQuality"));
	FoliageQuality->SetDataDisplayName(LOCTEXT("FoliageQuality", "Foliage Quality"));
	FoliageQuality->SetDescriptionRichText(GET_DESCRIPTION("FoliageQualityDescKey"));
	FoliageQuality->AddIntegerOption(0, LOCTEXT("Low", "Low"));
	FoliageQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	FoliageQuality->AddIntegerOption(2, LOCTEXT("High", "High"));
	FoliageQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// FoliageQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// TODO: This int string lookup works, but the screen print throws a "failed to reset".
	FoliageQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	FoliageQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetFoliageQuality));
	FoliageQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetFoliageQuality));
	FoliageQuality->SetShouldApplySettingsImmediately(true);
	FoliageQuality->AddEditDependencyData(OverallQuality);
	OverallQuality->AddEditDependencyData(FoliageQuality); // Two-way dependency.
	
	UListDataObjectStringInteger* ShadingQuality = NewObject<UListDataObjectStringInteger>();
	ShadingQuality->SetDataID(FName("ShadingQuality"));
	ShadingQuality->SetDataDisplayName(LOCTEXT("ShadingQuality", "Shading Quality"));
	ShadingQuality->SetDescriptionRichText(GET_DESCRIPTION("ShadingQualityDescKey"));
	ShadingQuality->AddIntegerOption(0, LOCTEXT("Low", "Low"));
	ShadingQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	ShadingQuality->AddIntegerOption(2, LOCTEXT("High", "High"));
	ShadingQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// ShadingQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// TODO: This int string lookup works, but the screen print throws a "failed to reset".
	ShadingQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	ShadingQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetShadingQuality));
	ShadingQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetShadingQuality));
	ShadingQuality->SetShouldApplySettingsImmediately(true);
	ShadingQuality->AddEditDependencyData(OverallQuality);
	OverallQuality->AddEditDependencyData(ShadingQuality); // Two-way dependency.
	
	UListDataObjectStringInteger* PostProcessQuality = NewObject<UListDataObjectStringInteger>();
	PostProcessQuality->SetDataID(FName("PostProcessQuality"));
	PostProcessQuality->SetDataDisplayName(LOCTEXT("PostProcessQuality", "Post-processing Quality"));
	PostProcessQuality->SetDescriptionRichText(GET_DESCRIPTION("PostProcessQualityDescKey"));
	PostProcessQuality->AddIntegerOption(0, LOCTEXT("Low", "Low"));
	PostProcessQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	PostProcessQuality->AddIntegerOption(2, LOCTEXT("High", "High"));
	PostProcessQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// PostProcessQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// TODO: This int string lookup works, but the screen print throws a "failed to reset".
	PostProcessQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	PostProcessQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetPostProcessingQuality));
	PostProcessQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetPostProcessingQuality));
	PostProcessQuality->SetShouldApplySettingsImmediately(true);
	PostProcessQuality->AddEditDependencyData(OverallQuality);
	OverallQuality->AddEditDependencyData(PostProcessQuality); // Two-way dependency.
	
	UListDataObjectStringInteger* ReflectionQuality = NewObject<UListDataObjectStringInteger>();
	ReflectionQuality->SetDataID(FName("ReflectionQuality"));
	ReflectionQuality->SetDataDisplayName(LOCTEXT("ReflectionQuality", "Reflection Quality"));
	ReflectionQuality->SetDescriptionRichText(GET_DESCRIPTION("ReflectionQualityDescKey"));
	ReflectionQuality->AddIntegerOption(0, LOCTEXT("Low", "Low"));
	ReflectionQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	ReflectionQuality->AddIntegerOption(2, LOCTEXT("High", "High"));
	ReflectionQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// ReflectionQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// TODO: This int string lookup works, but the screen print throws a "failed to reset".
	ReflectionQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	ReflectionQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetReflectionQuality));
	ReflectionQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetReflectionQuality));
	ReflectionQuality->SetShouldApplySettingsImmediately(true);
	ReflectionQuality->AddEditDependencyData(OverallQuality);
	OverallQuality->AddEditDependencyData(ReflectionQuality); // Two-way dependency.
	
	// TODO: This is not implemented in native GameUserSettings. Needs to be a thin wrapper
	// around ScalabilityQuality.TextureQuality (like the other graphics quality getter/setters).
	// UListDataObjectStringInteger* LandscapeQuality = NewObject<UListDataObjectStringInteger>();
	// LandscapeQuality->SetDataID(FName("LandscapeQuality"));
	// LandscapeQuality->SetDataDisplayName(LOCTEXT("LandscapeQuality", "Landscape Quality"));
	// LandscapeQuality->SetDescriptionRichText(
	// 	GET_DESCRIPTION("LandscapeQualityDescKey"));
	// LandscapeQuality->AddIntegerOption(0, LOCTEXT("Low", "Low"));
	// LandscapeQuality->AddIntegerOption(1, LOCTEXT("Medium", "Medium"));
	// LandscapeQuality->AddIntegerOption(2, LOCTEXT("High", "High"));
	// LandscapeQuality->AddIntegerOption(3, LOCTEXT("Epic", "Epic"));
	// // Not using cinematic quality as it is not optimized for acceptable runtime performance.
	// // LandscapeQuality->AddIntegerOption(4, LOCTEXT("Cinematic", "Cinematic"));
	// // TODO: This int string lookup works, but the screen print throws a "failed to reset".
	// LandscapeQuality->SetDefaultValueFromString(FString::FromInt(3)); // Must map to int.
	// LandscapeQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetLandscapeQuality));
	// LandscapeQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetLandscapeQuality));
	// LandscapeQuality->SetShouldApplySettingsImmediately(true);
	// LandscapeQuality->AddEditDependencyData(OverallQuality);
	// OverallQuality->AddEditDependencyData(LandscapeQuality); // Two-way dependency.
	
	// TODO: Copy UListDataObjectStringInteger patterns to cover remaining graphics
	// quality settings in [ScalabilityGroups] of GameUserSettings.ini.
	
	/////////////////////////
	// Advanced Graphics category.
	///////
	UListDataObjectCollection* AdvancedGraphicsCollection = NewObject<UListDataObjectCollection>();
	AdvancedGraphicsCollection->SetDataID(FName("AdvancedGraphicsCollection"));
	AdvancedGraphicsCollection->SetDataDisplayName(LOCTEXT("Graphics", "Graphics"));
	
	// Edit condition for enabling VSync setting.
	FOptionsDataEditConditionDescriptor FullscreenOnlyCondition;
	FullscreenOnlyCondition.SetEditConditionFunc([CreatedWindowMode]() -> bool
	{
		return CreatedWindowMode->GetCurrentValueAsEnum<EWindowMode::Type>() == EWindowMode::Fullscreen;
	});
	FullscreenOnlyCondition.SetDisabledRichReason(
		TEXT("\n\n<Disabled>This feature is enabled only when 'Window Mode' is set to 'Full Screen'. </>"));
	FullscreenOnlyCondition.SetDisabledForcedStringValue(TEXT("false"));
	
	UListDataObjectStringBool* VSync = NewObject<UListDataObjectStringBool>();
	VSync->SetDataID(FName("VSync"));
	VSync->SetDataDisplayName(LOCTEXT("VerticalSync", "Vertical Sync"));
	VSync->SetDescriptionRichText(GET_DESCRIPTION("VSyncDescKey"));
	VSync->SetStringBoolDefaultValue(false);
	VSync->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(IsVSyncEnabled));
	VSync->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetVSyncEnabled));
	VSync->SetShouldApplySettingsImmediately(true);
	VSync->AddEditCondition(PackageBuildOnlyCondition);
	VSync->AddEditCondition(FullscreenOnlyCondition); // Fullscreen is only allowed in packaged build.
	
	UListDataObjectString* FrameRateLimit = NewObject<UListDataObjectString>();
	FrameRateLimit->SetDataID(FName("FrameRateLimit"));
	FrameRateLimit->SetDataDisplayName(LOCTEXT("FrameRateLimit", "Frame Rate Limit"));
	FrameRateLimit->SetDescriptionRichText(GET_DESCRIPTION("FrameRateLimitDescKey"));
	// Specified as float type since the getter/setter expects it.
	FrameRateLimit->AddDynamicOption(LexToString(0.0f), FText::FromString(TEXT("Unlimited")));
	FrameRateLimit->AddDynamicOption(LexToString(30.0f), FText::FromString(TEXT("30 FPS")));
	FrameRateLimit->AddDynamicOption(LexToString(60.0f), FText::FromString(TEXT("60 FPS")));
	FrameRateLimit->AddDynamicOption(LexToString(960.0f), FText::FromString(TEXT("90 FPS")));
	FrameRateLimit->AddDynamicOption(LexToString(120.0f), FText::FromString(TEXT("120 FPS")));
	FrameRateLimit->SetDefaultValueFromString(LexToString(0.0f));
	FrameRateLimit->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetFrameRateLimit));
	FrameRateLimit->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetFrameRateLimit));
	FrameRateLimit->SetShouldApplySettingsImmediately(true);
	
	/////////////////////////
	// Construct list entries.
	///////
	TabCollection->AddChildListData(DisplayCollection); // Nested collection becomes a category heading.
	TabCollection->AddChildListData(WindowMode);
	TabCollection->AddChildListData(Resolution);
	TabCollection->AddChildListData(GraphicsCollection); // Nested collection becomes a category heading.
	TabCollection->AddChildListData(DisplayGamma);
	TabCollection->AddChildListData(OverallQuality);
	TabCollection->AddChildListData(ResolutionScale);
	TabCollection->AddChildListData(GlobalIlluminationQuality);
	TabCollection->AddChildListData(ShadowQuality);
	TabCollection->AddChildListData(AntiAliasingQuality);
	TabCollection->AddChildListData(ViewDistanceQuality);
	TabCollection->AddChildListData(TextureQuality);
	TabCollection->AddChildListData(EffectsQuality);
	TabCollection->AddChildListData(FoliageQuality);
	TabCollection->AddChildListData(ShadingQuality);
	TabCollection->AddChildListData(PostProcessQuality);
	TabCollection->AddChildListData(ReflectionQuality);
	// TabCollection->AddChildListData(LandscapeQuality); TODO.
	TabCollection->AddChildListData(AdvancedGraphicsCollection); // Nested collection becomes a category heading.
	TabCollection->AddChildListData(VSync);
	TabCollection->AddChildListData(FrameRateLimit);
		
	RegisteredOptionsTabCollections.Add(TabCollection);
}

void UOptionsDataRegistry::InitControlsCollectionTab(const ULocalPlayer* InOwningLocalPlayer)
{
	// Construct the tab object.
	UListDataObjectCollection* TabCollection = NewObject<UListDataObjectCollection>();
	TabCollection->SetDataID(FName("ControlsTabCollection"));
	TabCollection->SetDataDisplayName(LOCTEXT("Controls", "Controls"));
	
	const UEnhancedInputLocalPlayerSubsystem* EISubsystem =
		InOwningLocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	
	check(EISubsystem);
	
	UEnhancedInputUserSettings* EIUserSettings = EISubsystem->GetUserSettings();
	
	check(EIUserSettings);
	
	/////////////////////////
	// Keyboard and Mouse category.
	///////
	UListDataObjectCollection* KeyboardMouseCollection = NewObject<UListDataObjectCollection>();
	KeyboardMouseCollection->SetDataID(FName("KeyboardMouseCollection"));
	KeyboardMouseCollection->SetDataDisplayName(LOCTEXT("KeyboardMouse", "Keyboard and Mouse"));
	
	// Create key filter options for keyboard/mouse only.
	FPlayerMappableKeyQueryOptions KeyboardMouseOnly;
	KeyboardMouseOnly.KeyToMatch = EKeys::S; // Arbitrary keyboard type reference.
	KeyboardMouseOnly.bMatchBasicKeyTypes = true;
	
	// Constructed before loop to display above conditional KeyRemapDataObject entries.
	TabCollection->AddChildListData(KeyboardMouseCollection); // Nested collection becomes a category heading.
	
	for (const TPair<FGameplayTag, TObjectPtr<UEnhancedPlayerMappableKeyProfile>>& KeyProfilePair :  EIUserSettings->GetAllSavedKeyProfiles())
	{
		TObjectPtr<UEnhancedPlayerMappableKeyProfile> MappableKeyProfile = KeyProfilePair.Value;
		
		check(MappableKeyProfile);
		
		// FName = InputAction name, FKeyMappingRow = all keys mapped to the InputAction (e.g. via InputAction assets).
		for (const TPair<FName, FKeyMappingRow>& MappingRowPair : MappableKeyProfile->GetPlayerMappingRows())
		{
			for (const FPlayerKeyMapping& PlayerMapping : MappingRowPair.Value.Mappings)
			{
				if (MappableKeyProfile->DoesMappingPassQueryOptions(PlayerMapping, KeyboardMouseOnly))
				{
					UListDataObjectKeyRemap* KeyRemapDataObject =
						NewObject<UListDataObjectKeyRemap>();
					KeyRemapDataObject->SetDataID(PlayerMapping.GetMappingName());
					KeyRemapDataObject->SetDataDisplayName(PlayerMapping.GetDisplayName());
					KeyRemapDataObject->InitKeyRemapData(EIUserSettings, MappableKeyProfile,
						ECommonInputType::MouseAndKeyboard, PlayerMapping);
					
					TabCollection->AddChildListData(KeyRemapDataObject); // Nested collection becomes a category heading.
				}
			}
		}
	}
	
	/////////////////////////
	// Gamepad category.
	///////
	UListDataObjectCollection* GamepadCollection = NewObject<UListDataObjectCollection>();
	GamepadCollection->SetDataID(FName("GamepadCollection"));
	GamepadCollection->SetDataDisplayName(LOCTEXT("Gamepad", "Gamepad"));
	
	// Create key filter options for gamepad only.
	FPlayerMappableKeyQueryOptions GamepadOnly;
	GamepadOnly.KeyToMatch = EKeys::Gamepad_FaceButton_Bottom; // Arbitrary gamepad type reference.
	GamepadOnly.bMatchBasicKeyTypes = true;
	
	// Constructed before loop to display above conditional KeyRemapDataObject entries.
	TabCollection->AddChildListData(GamepadCollection); // Nested collection becomes a category heading.
	
	for (const TPair<FGameplayTag, TObjectPtr<UEnhancedPlayerMappableKeyProfile>>& KeyProfilePair :  EIUserSettings->GetAllSavedKeyProfiles())
	{
		TObjectPtr<UEnhancedPlayerMappableKeyProfile> MappableKeyProfile = KeyProfilePair.Value;
		
		check(MappableKeyProfile);
		
		// FName = InputAction name, FKeyMappingRow = all keys mapped to the InputAction (e.g. via InputAction assets).
		for (const TPair<FName, FKeyMappingRow>& MappingRowPair : MappableKeyProfile->GetPlayerMappingRows())
		{
			for (const FPlayerKeyMapping& PlayerMapping : MappingRowPair.Value.Mappings)
			{
				if (MappableKeyProfile->DoesMappingPassQueryOptions(PlayerMapping, GamepadOnly))
				{
					UListDataObjectKeyRemap* KeyRemapDataObject =
						NewObject<UListDataObjectKeyRemap>();
					KeyRemapDataObject->SetDataID(PlayerMapping.GetMappingName());
					KeyRemapDataObject->SetDataDisplayName(PlayerMapping.GetDisplayName());
					KeyRemapDataObject->InitKeyRemapData(EIUserSettings, MappableKeyProfile,
						ECommonInputType::Gamepad, PlayerMapping);
					
					TabCollection->AddChildListData(KeyRemapDataObject); // Nested collection becomes a category heading.
				}
			}
		}
	}
	
	/////////////////////////
	// Construct list entries.
	///////
	// TODO: Add more category/entries.
	
	RegisteredOptionsTabCollections.Add(TabCollection);
}

void UOptionsDataRegistry::InitPrivacyCollectionTab()
{
	// Construct the tab object.
	UListDataObjectCollection* TabCollection = NewObject<UListDataObjectCollection>();
	TabCollection->SetDataID(FName("PrivacyTabCollection"));
	TabCollection->SetDataDisplayName(LOCTEXT("Privacy", "Privacy"));
	
	UListDataObjectString* DataCollection = NewObject<UListDataObjectString>();
	DataCollection->SetDataID(FName("DataCollection"));
	DataCollection->SetDataDisplayName(LOCTEXT("CollectUserData", "Collect User Data"));
	DataCollection->AddDynamicOption(TEXT("Yes"), LOCTEXT("Yes", "Yes"));
	DataCollection->AddDynamicOption(TEXT("No"), LOCTEXT("No", "No"));
	DataCollection->SetDescriptionRichText(GET_DESCRIPTION("DataCollectionDescKey"));
	DataCollection->SetDefaultValueFromString(TEXT("Yes"));
	DataCollection->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetDataCollection));
	DataCollection->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetDataCollection));
	DataCollection->SetShouldApplySettingsImmediately(true);
	
	TabCollection->AddChildListData(DataCollection);
	
	RegisteredOptionsTabCollections.Add(TabCollection);
}

TArray<UListDataObjectBase*> UOptionsDataRegistry::GetListSourceItemsWithID(const FName& InSelectedTabID) const
{
	UListDataObjectCollection* const* FoundTabCollectionPtr = RegisteredOptionsTabCollections.FindByPredicate([InSelectedTabID](const UListDataObjectCollection* AvailableTabCollection)
	{
		return AvailableTabCollection->GetDataID() == InSelectedTabID;
	});
	
	checkf(FoundTabCollectionPtr, TEXT("No valid tab found with ID=%s"), *InSelectedTabID.ToString());
	
	const UListDataObjectCollection* FoundTabCollection = *FoundTabCollectionPtr;
	
	/////////////
	// Recursive loop for constructing child list items. This is not required as the instructor incorrectly uses
	// curly braces for code organization within tab category construction.
	// TArray<UListDataObjectBase*> AllChildListItems;
	//
	// for (UListDataObjectBase* ChildListData : FoundTabCollection->GetAllChildListData())
	// {
	// 	if (!ChildListData)
	// 	{
	// 		continue;
	// 	}
	// 	
	// 	AllChildListItems.Add(ChildListData);
	// 	
	// 	if (ChildListData->HasAnyChildListData())
	// 	{
	// 		FindChildListDataRecursively(ChildListData, AllChildListItems);
	// 	}
	// }
	//
	// return AllChildListItems;
	/////////////
	
	return FoundTabCollection->GetAllChildListData(); // Working non-recursive version.
}

void UOptionsDataRegistry::FindChildListDataRecursively(
	const UListDataObjectBase* InParentData,
	TArray<UListDataObjectBase*>& OutFoundChildListData) const
{
	if (!InParentData || InParentData->HasAnyChildListData())
	{
		return;
	}
	
	for (UListDataObjectBase* SubChildListData : InParentData->GetAllChildListData())
	{
		if (!SubChildListData)
		{
			continue;
		}
		
		OutFoundChildListData.Add(SubChildListData);
		
		if (SubChildListData->HasAnyChildListData())
		{
			// Recursively traverse the full child tree.
			FindChildListDataRecursively(SubChildListData, OutFoundChildListData);
		}
	}
}

#undef LOCTEXT_NAMESPACE