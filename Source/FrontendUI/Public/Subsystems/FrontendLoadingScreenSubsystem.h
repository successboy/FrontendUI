// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Tickable.h"

#include "FrontendLoadingScreenSubsystem.generated.h"

struct FWorldContext;

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UFrontendLoadingScreenSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()
	
public:
	/** Multicasted delegate since the widget loading screen blueprint will be a subscriber. */
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLoadingReasonUpdatedDelegate, const FText&, CurrentLoadingReason);
	
	UPROPERTY(BlueprintAssignable)
	FOnLoadingReasonUpdatedDelegate OnLoadingReasonUpdated;
	
	//~ Begin USubsystem interface.
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	//~ End USubsystem interface.
	
	//~ Begin FTickableGameObject interface.
	virtual UWorld* GetTickableGameObjectWorld() const override;
	virtual void Tick(float DeltaTime) override;
	virtual ETickableTickType GetTickableTickType() const override;
	virtual bool IsTickable() const override;
	virtual TStatId GetStatId() const override;
	//~ End FTickableGameObject interface.
	
protected:
	
private:
	bool bIsCurrentlyLoadingMap = false;
	float HoldLoadingScreenStartupTime = -1.0f;
	FText CurrentLoadingReason;
	TSharedPtr<SWidget> CachedCreatedLoadingScreenWidget;
	
	/** Callback function matching the signature of the FCoreUObjectDelegates::PreLoadMapWithContext delegate. */
	void OnMapPreloaded(const FWorldContext& WorldContext, const FString& MapName);
	
	/** Callback function matching the signature of the FCoreUObjectDelegates::PostLoadMapWithContext delegate. */
	void OnMapPostLoaded(UWorld* LoadedWorld);
	
	void TryUpdateLoadingScreen();
	bool IsPreloadScreenActive() const;
	
	/** Check if the loading screen should be displayed. */
	bool ShouldShowLoadingScreen();
	
	/** Checks if any level objects still need the loading screen. */
	bool CheckTheNeedToShowLoadingScreen();
	
	/** Get the loading screen widget asset from the loading screen settings and display if not already drawing. */
	void TryDisplayLoadingScreenIfNone();
	
	/** Attempt to remove the currently displayed loading screen. */
	void TryRemoveLoadingScreen();
	
	void NotifyLoadingScreenVisibilityChanged(const bool bIsVisible);
};