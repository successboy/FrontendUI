// Copyright MODogma. All Rights Reserved.

#include "AsyncActions/AsyncPushConfirmScreen.h"
#include "Subsystems/FrontendUISubsystem.h"

UAsyncPushConfirmScreen* UAsyncPushConfirmScreen::PushConfirmScreen(
	const UObject* WorldContextObject,
	const EConfirmScreenType InScreenType,
	const FText InScreenTitle,
	const FText InScreenMsg)
{
	if (GEngine)
	{
		if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject,
			EGetWorldErrorMode::LogAndReturnNull))
		{
			UAsyncPushConfirmScreen* Node = NewObject<UAsyncPushConfirmScreen>(World);
			Node->CachedOwningWorld = World;
			Node->CachedScreenType = InScreenType;
			Node->CachedScreenTitle = InScreenTitle;
			Node->CachedScreenMsg = InScreenMsg;
			
			Node->RegisterWithGameInstance(World);
			
			return Node;
		}
	}
	
	return nullptr;
}

void UAsyncPushConfirmScreen::Activate()
{
	UFrontendUISubsystem* FrontendUISubsystem = UFrontendUISubsystem::Get(CachedOwningWorld.Get());
	
	FrontendUISubsystem->PushConfirmScreenToModalStackAsync(
		CachedScreenType,
		CachedScreenTitle,
		CachedScreenMsg,
		[this](const EConfirmScreenButtonType ClickedButtonType)
		{
			OnButtonClicked.Broadcast(ClickedButtonType);
			SetReadyToDestroy();
		});
}