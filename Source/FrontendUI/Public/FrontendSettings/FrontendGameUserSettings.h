// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"

#include "FrontendGameUserSettings.generated.h"

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UFrontendGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()
	
public:
	UFrontendGameUserSettings();
	
	/** Gets a pointer to the current GameUserSettings object. Asserts on nullptr. */
	static UFrontendGameUserSettings* Get();
	
	//////////////////////////
	/// Gameplay Collection Tab.
	///////
	UFUNCTION()
	FString GetGameDifficulty() const { return GameDifficulty; }
	
	UFUNCTION()
	void SetGameDifficulty(const FString& InDifficultyString) { GameDifficulty = InDifficultyString; }
	
	//////////////////////////
	/// Audio Collection Tab.
	///////
	UFUNCTION()
	float GetOverallVolume() const { return OverallVolume; }
	
	UFUNCTION()
	void SetOverallVolume(const float& InOverallVolume);
	
	UFUNCTION()
	float GetMusicVolume() const { return MusicVolume; }
	
	UFUNCTION()
	void SetMusicVolume(const float& InMusicVolume) { MusicVolume = InMusicVolume; }
	
	UFUNCTION()
	float GetEffectsVolume() const { return EffectsVolume; }
	
	UFUNCTION()
	void SetEffectsVolume(const float& InEffectsVolume) { EffectsVolume = InEffectsVolume; }
	
	UFUNCTION()
	bool GetBackgroundAudioEnabled() const { return bBackgroundAudioEnabled; }
	
	UFUNCTION()
	void SetBackgroundAudioEnabled(const bool& bInBackgroundAudioEnabled)
	{
		bBackgroundAudioEnabled = bInBackgroundAudioEnabled;
	}
	
	UFUNCTION()
	bool GetHDRAudioEnabled() const { return bHDRAudioEnabled; }
	
	UFUNCTION()
	void SetHDRAudioEnabled(const bool& bInHDRAudioEnabled) { bHDRAudioEnabled = bInHDRAudioEnabled; }
	
	//////////////////////////
	/// Graphics Collection Tab.
	///////
	UFUNCTION()
	float GetCurrentDisplayGamma() const;
	
	UFUNCTION()
	void SetCurrentDisplayGamma(const float& InNewGamma);

	//////////////////////////
	/// Privacy Collection Tab.
	///////
	UFUNCTION()
	FString GetDataCollection() const { return DataCollection; }
	
	UFUNCTION()
	void SetDataCollection(const FString& InDataCollection) { DataCollection = InDataCollection; }
	
protected:
	
private:
	//////////////////////////
	/// Gameplay Collection Tab.
	///////
	UPROPERTY(config)
	FString GameDifficulty;
	
	//////////////////////////
	/// Audio Collection Tab.
	///////
	UPROPERTY(config)
	float OverallVolume;
	
	UPROPERTY(config)
	float MusicVolume;
	
	UPROPERTY(config)
	float EffectsVolume;
	
	UPROPERTY(config)
	bool bBackgroundAudioEnabled;
	
	UPROPERTY(config)
	bool bHDRAudioEnabled;
	
	//////////////////////////
	/// Graphics Collection Tab.
	///////
	
	//////////////////////////
	/// Privacy Collection Tab.
	///////
	UPROPERTY(config)
	FString DataCollection;
};