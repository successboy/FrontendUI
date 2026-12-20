// Copyright MODogma. All Rights Reserved.

#include "AsyncActions/AsyncPushSoftWidget.h"
#include "Subsystems/FrontendUISubsystem.h"
#include "Widgets/WidgetActivatableBase.h"

UAsyncPushSoftWidget* UAsyncPushSoftWidget::PushSoftWidget(
	const UObject* WorldContextObject,
	APlayerController* OwningPlayerController,
	const TSoftClassPtr<UWidgetActivatableBase> InSoftWidgetClass,
	const FGameplayTag InWidgetStackTag,
	const bool bFocusOnNewlyPushedWidget)
{
	checkf(!InSoftWidgetClass.IsNull(), TEXT("%hs: a null soft widget class was passed."), __FUNCTION__);
	
	if (GEngine)
	{
		if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject,
			EGetWorldErrorMode::LogAndReturnNull))
		{
			// Create a new async action object.
			UAsyncPushSoftWidget* Node = NewObject<UAsyncPushSoftWidget>();
			
			// Cache async values.
			Node->CachedOwningWorld = World;
			Node->CachedOwningPlayer = OwningPlayerController;
			Node->CachedSoftWidgetClass = InSoftWidgetClass.ToSoftObjectPath();
			Node->CachedWidgetStackTag = InWidgetStackTag;
			Node->bCachedFocusOnNewlyPushedWidget = bFocusOnNewlyPushedWidget;
			
			Node->RegisterWithGameInstance(World);
			
			return Node;
		}
	}
	
	return nullptr;
}

// ENGINE_API virtual void Activate();
void UAsyncPushSoftWidget::Activate()
{
	Super::Activate();
	
	// This pattern is likely better than the Get() one.
	// UFrontendUISubsystem* FrontendUISubsystem = GEngine->GetEngineSubsystem<UFrontendUISubsystem>();
	
	// Dereference the CachedOwningWorld object pointer with .Get().
	UFrontendUISubsystem* FrontendUISubsystem = UFrontendUISubsystem::Get(CachedOwningWorld.Get());
	
	FrontendUISubsystem->PushSoftWidgetToStackAsync_Internal(
		CachedWidgetStackTag,
		CachedSoftWidgetClass,
		// Lambda will be called when the async pushed state changes.
		[this](const EAsyncPushWidgetState InPushWidgetState, UWidgetActivatableBase* InPushedWidget)
		{
			switch (InPushWidgetState)
			{
			case EAsyncPushWidgetState::OnCreatedBeforePush:
				InPushedWidget->SetOwningPlayer(CachedOwningPlayer.Get());
				OnWidgetCreatedBeforePush.Broadcast(InPushedWidget);
				break;
			case EAsyncPushWidgetState::AfterPush:
				OnWidgetCreatedAfterPush.Broadcast(InPushedWidget);
				
				if (bCachedFocusOnNewlyPushedWidget)
				{
					// GetDesiredFocusTarget() needs to be overridden in the widget blueprint pass validation. 
					if (UWidget* WidgetToFocus = InPushedWidget->GetDesiredFocusTarget())
					{
						WidgetToFocus->SetFocus();
					}
				}
				
				// Inherited from parent UBlueprintAsyncActionBase.
				SetReadyToDestroy();
				
				break;
			default:
				break;
			}
		});
}