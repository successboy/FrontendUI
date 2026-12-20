// Copyright MODogma. All Rights Reserved.

#include "Subsystems/FrontendLoadingScreenSubsystem.h"
#include "PreLoadScreenManager.h"
#include "FrontendSettings/FrontendLoadingScreenSettings.h"
#include "Blueprint/UserWidget.h"
#include "Interfaces/FrontendLoadingScreenInterface.h"

#define LOCTEXT_NAMESPACE "FrontendLoadingScreenSubsystem"

bool UFrontendLoadingScreenSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	if (!CastChecked<UGameInstance>(Outer)->IsDedicatedServerInstance())
	{
		TArray<UClass*> FoundClasses;
		GetDerivedClasses(GetClass(), FoundClasses);
		
		// Create the new subsystem only if there are no found classes from an existing subsystem.
		return FoundClasses.IsEmpty();
	}
	
	return false;
}

void UFrontendLoadingScreenSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	FCoreUObjectDelegates::PreLoadMapWithContext.AddUObject(this, &ThisClass::OnMapPreloaded);
	FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &ThisClass::OnMapPostLoaded);
}

void UFrontendLoadingScreenSubsystem::Deinitialize()
{
	FCoreUObjectDelegates::PreLoadMapWithContext.RemoveAll(this);
	FCoreUObjectDelegates::PostLoadMapWithWorld.RemoveAll(this);
}

void UFrontendLoadingScreenSubsystem::OnMapPreloaded(const FWorldContext& WorldContext, const FString& MapName)
{
	// Exit early if there are multiple game instances.
	if (WorldContext.OwningGameInstance != GetGameInstance())
	{
		return;
	}
	
	// Start ticking only if the UFrontendLoadingScreenSubsystem::IsTickable override returns true.
	SetTickableTickType(ETickableTickType::Conditional);
	
	bIsCurrentlyLoadingMap = true;
	
	TryUpdateLoadingScreen();
}

void UFrontendLoadingScreenSubsystem::OnMapPostLoaded(UWorld* LoadedWorld)
{
	if (LoadedWorld && LoadedWorld->GetGameInstance() == GetGameInstance() /*owning game instance*/)
	{
		bIsCurrentlyLoadingMap = false;
	}
}

UWorld* UFrontendLoadingScreenSubsystem::GetTickableGameObjectWorld() const
{
	if (const UGameInstance* OwningGameInstance = GetGameInstance())
	{
		return OwningGameInstance->GetWorld();
	}
	
	return nullptr;
}

void UFrontendLoadingScreenSubsystem::Tick(float DeltaTime)
{
	TryUpdateLoadingScreen();
}

ETickableTickType UFrontendLoadingScreenSubsystem::GetTickableTickType() const
{
	// Disable ticking if the owning class of the child subsystem is only a template.
	if (IsTemplate())
	{
		return ETickableTickType::Never;
	}
	
	return ETickableTickType::Conditional;
}

bool UFrontendLoadingScreenSubsystem::IsTickable() const
{
	// Allow ticking in the loading screen only if there is a valid viewport client attached to a valid game instance.
	return GetGameInstance() && GetGameInstance()->GetGameViewportClient();
}

TStatId UFrontendLoadingScreenSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UFrontendLoadingScreenSubsystem, STATGROUP_Tickables);
}

void UFrontendLoadingScreenSubsystem::TryUpdateLoadingScreen()
{
	// Exit early if there is a currently-active loading screen.
	if (IsPreloadScreenActive())
	{
		return;
	}
	
	if (ShouldShowLoadingScreen())
	{
		TryDisplayLoadingScreenIfNone();
		
		// Notify blueprints of the current loading reason.
		OnLoadingReasonUpdated.Broadcast(CurrentLoadingReason);
	}
	else
	{
		TryRemoveLoadingScreen();
		HoldLoadingScreenStartupTime = -1.0f; // Reset timer.
		NotifyLoadingScreenVisibilityChanged(false); // Notify that loading has completed.
		SetTickableTickType(ETickableTickType::Never);
	}
}

bool UFrontendLoadingScreenSubsystem::IsPreloadScreenActive() const
{
	if (const FPreLoadScreenManager* PreLoadScreenManager = FPreLoadScreenManager::Get())
	{
		return PreLoadScreenManager->HasValidActivePreLoadScreen();
	}
	
	return false;
}

bool UFrontendLoadingScreenSubsystem::ShouldShowLoadingScreen()
{
	// Will assert if nullptr, no need for additional "check" macro call.
	const UFrontendLoadingScreenSettings* LoadingScreenSettings = GetDefault<UFrontendLoadingScreenSettings>();
	
	// In-editor early exit if the loading screen settings have disabled showing in editor.
	if (GIsEditor && !LoadingScreenSettings->bShouldShowLoadingScreenInEditor)
	{
		return false;
	}
	
	if (CheckTheNeedToShowLoadingScreen())
	{
		// Disable the viewport rendering for optimization.
		GetGameInstance()->GetGameViewportClient()->bDisableWorldRendering = true;
		
		return true;
	}
	
	// The world is now fully initialized after passing previous checks. Continue showing the loading screen
	// for finishing texture streaming via the developer-defined wait duration.
	CurrentLoadingReason = LOCTEXT("InitializingTextureStreaming", "Initializing texture streaming");
	
	// Render the viewport when the loading screen is hidden.
	GetGameInstance()->GetGameViewportClient()->bDisableWorldRendering = false;
	
	const float CurrentTime = FPlatformTime::Seconds();
	
	// Set the starting value of HoldLoadingScreenStartupTime when at its unset default.
	if (HoldLoadingScreenStartupTime < 0.0f)
	{
		HoldLoadingScreenStartupTime = CurrentTime;
	}
	
	const float ElapsedTime = CurrentTime - HoldLoadingScreenStartupTime;
	
	// Continue displaying loading screen until hold time has been surpassed.
	if (ElapsedTime < LoadingScreenSettings->HoldLoadingScreenExtraSeconds)
	{
		return true;
	}
	
	return false;
}

bool UFrontendLoadingScreenSubsystem::CheckTheNeedToShowLoadingScreen()
{
	if (bIsCurrentlyLoadingMap)
	{
		// Display the loading reason (defined in the loading screen widget asset) to the player.
		CurrentLoadingReason = LOCTEXT("LoadingLevel", "Loading level");
		
		return true;
	}
	
	const UWorld* OwningWorld = GetGameInstance()->GetWorld();
	
	if (!OwningWorld)
	{
		CurrentLoadingReason = LOCTEXT("InitializingWorld", "Initializing world");
		
		return true;
	}
	
	if (!OwningWorld->HasBegunPlay())
	{
		CurrentLoadingReason = LOCTEXT("InitializingGameplay", "Initializing gameplay");
		
		return true;
	}
	
	if (!OwningWorld->GetFirstPlayerController())
	{
		CurrentLoadingReason = LOCTEXT("InitializingPlayer", "Initializing player");
		
		return true;
	}
	
	// TODO: Check if the game state, player state, player character, or actor components are ready.
	
	return false;
}

void UFrontendLoadingScreenSubsystem::TryDisplayLoadingScreenIfNone()
{
	// Exit early during active loading screen.
	if (CachedCreatedLoadingScreenWidget.IsValid())
	{
		return;
	}
	
	const UFrontendLoadingScreenSettings* LoadingScreenSettings = GetDefault<UFrontendLoadingScreenSettings>();
	
	const TSubclassOf<UUserWidget> LoadedWidgetClass = LoadingScreenSettings->GetLoadingScreenWidgetClassChecked();
	
	// WidgetName is unnecessary so we'll pass NAME_NONE to satisfy function signature.
	UUserWidget* CreatedWidget =
		UUserWidget::CreateWidgetInstance(*GetGameInstance(), LoadedWidgetClass, NAME_None);
	
	check(CreatedWidget);
	
	CachedCreatedLoadingScreenWidget = CreatedWidget->TakeWidget();
	
	if (CachedCreatedLoadingScreenWidget.IsValid())
	{
		// Draw the widget from the game instance; we cannot rely on the player controller or world.
		GetGameInstance()->GetGameViewportClient()->AddViewportWidgetContent(
			CachedCreatedLoadingScreenWidget.ToSharedRef(),
			1000); // High ZOrder for always-on top.
		NotifyLoadingScreenVisibilityChanged(true);
	}
}

void UFrontendLoadingScreenSubsystem::TryRemoveLoadingScreen()
{
	// Exit early if there is no loading screen to remove.
	if (!CachedCreatedLoadingScreenWidget.IsValid())
	{
		return;
	}
	
	GetGameInstance()->GetGameViewportClient()->RemoveViewportWidgetContent(CachedCreatedLoadingScreenWidget.ToSharedRef());
	CachedCreatedLoadingScreenWidget.Reset();
}

void UFrontendLoadingScreenSubsystem::NotifyLoadingScreenVisibilityChanged(const bool bIsVisible)
{
	for (const ULocalPlayer* ExistingLocalPlayer : GetGameInstance()->GetLocalPlayers())
	{
		if (!ExistingLocalPlayer)
		{
			continue;
		}
		
		if (APlayerController* PC =
			ExistingLocalPlayer->GetPlayerController(GetGameInstance()->GetWorld()))
		{
			// Query if the player controller implements the interface.
			// Call the function through the interface to notify the loading status if yes.
			if (PC->Implements<UFrontendLoadingScreenInterface>())
			{
				if (bIsVisible)
				{
					IFrontendLoadingScreenInterface::Execute_OnLoadingScreenActivated(PC);
				}
				else
				{
					IFrontendLoadingScreenInterface::Execute_OnLoadingScreenDeactivated(PC);
				}
			}
			
			// Notify the player controller's pawn as well.
			if (APawn* OwningPawn = PC->GetPawn())
			{
				if (OwningPawn->Implements<UFrontendLoadingScreenInterface>())
				{
					if (bIsVisible)
					{
						IFrontendLoadingScreenInterface::Execute_OnLoadingScreenActivated(OwningPawn);
					}
					else
					{
						IFrontendLoadingScreenInterface::Execute_OnLoadingScreenDeactivated(OwningPawn);
					}
				}
			}
		}
		
		// Optionally add notifications for other world objects here.
	}
}

#undef LOCTEXT_NAMESPACE