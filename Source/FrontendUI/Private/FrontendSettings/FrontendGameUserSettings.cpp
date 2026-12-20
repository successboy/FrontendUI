// Copyright MODogoma. All Rights Reserved.

#include "FrontendSettings/FrontendGameUserSettings.h"

UFrontendGameUserSettings::UFrontendGameUserSettings()
	: GameDifficulty(TEXT("None")),
	OverallVolume(50.0f),
	MusicVolume(50.0f),
	EffectsVolume(50.0f),
	bBackgroundAudioEnabled(true),
	bHDRAudioEnabled(false)
{
}

UFrontendGameUserSettings* UFrontendGameUserSettings::Get()
{
	if (GEngine)
	{
		return CastChecked<UFrontendGameUserSettings>(GEngine->GetGameUserSettings());
	}
	
	return nullptr;
}

void UFrontendGameUserSettings::SetOverallVolume(const float& InNewOverallVolume)
{
	OverallVolume = InNewOverallVolume;
	
	// TODO: The logic for controlling the volume (not covered in the UI course).
	// See lecture 118 for more info, but not required for functional UI.
}

float UFrontendGameUserSettings::GetCurrentDisplayGamma() const
{
	if (GEngine)
	{
		return GEngine->GetDisplayGamma();
	}
	
	return 0.0f;
}
	
void UFrontendGameUserSettings::SetCurrentDisplayGamma(const float& InNewGamma)
{
	if (GEngine)
	{
		GEngine->DisplayGamma = InNewGamma;
	}
}