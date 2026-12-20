// Copyright MODogma. All Rights Reserved.

#include "Subsystems/FrontendUISubsystem.h"
#include "Engine/AssetManager.h"
#include "Widgets/WidgetPrimaryLayout.h"
#include "Widgets/WidgetActivatableBase.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "Widgets/WidgetConfirmScreen.h"
#include "FrontendGameplayTags.h"
#include "FrontendFunctionLibrary.h"

UFrontendUISubsystem* UFrontendUISubsystem::Get(const UObject* WorldContextObject)
{
	if (GEngine)
	{
		// Assert due to the null pointer world. Game cannot continue.
		const UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
		
		return UGameInstance::GetSubsystem<UFrontendUISubsystem>(World->GetGameInstance());
	}
	
	return nullptr;
}

bool UFrontendUISubsystem::ShouldCreateSubsystem(UObject* Outer) const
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

void UFrontendUISubsystem::RegisterCreatedPrimaryLayout(UWidgetPrimaryLayout* InCreatedWidget)
{
	// The function input should always be valid, assert otherwise.
	check(InCreatedWidget);
	
	CreatedPrimaryLayout = InCreatedWidget;
}

void UFrontendUISubsystem::PushSoftWidgetToStackAsync_Internal(
	const FGameplayTag& InWidgetStackTag,
	TSoftClassPtr<UWidgetActivatableBase> InSoftWidgetClass,
	TFunction<void(EAsyncPushWidgetState, UWidgetActivatableBase*)> InAsyncPushStateCallback)
{
	// Assert if the soft widget class is non-null.
	check(!InSoftWidgetClass.IsNull());
	
	// Get the streamable manager and request an async load.
	// The delegate (second argument) is the function to call when async loading completes.
	UAssetManager::Get().GetStreamableManager().RequestAsyncLoad(
		InSoftWidgetClass.ToSoftObjectPath(),
		FStreamableDelegate::CreateLambda(
			[this, InSoftWidgetClass, InWidgetStackTag, InAsyncPushStateCallback]()
		{
			// .Get() retrieves the local class.
			UClass* LoadedWidgetClass = InSoftWidgetClass.Get();
			
			// These two variables must be valid to continue.
			check(LoadedWidgetClass && CreatedPrimaryLayout);
			
			UCommonActivatableWidgetContainerBase* FoundWidgetStackElement =
				CreatedPrimaryLayout->GetWidgetStackByTag(InWidgetStackTag);
			
			UWidgetActivatableBase* CreatedWidget = FoundWidgetStackElement->AddWidget<UWidgetActivatableBase>(
				LoadedWidgetClass,
				[InAsyncPushStateCallback](UWidgetActivatableBase& CreatedWidgetInstance)
				{
					// Provide an enum to the user to decide the widget class.
					// Notify the caller of the async push state for conditional caller action.
					InAsyncPushStateCallback(EAsyncPushWidgetState::OnCreatedBeforePush, &CreatedWidgetInstance);
				});
				
				InAsyncPushStateCallback(EAsyncPushWidgetState::AfterPush, CreatedWidget);
		}));
}

void UFrontendUISubsystem::PushConfirmScreenToModalStackAsync(
	const EConfirmScreenType InConfirmScreenType,
	const FText& InScreenTitle,
	const FText& InScreenMsg,
	TFunction<void(EConfirmScreenButtonType)> ButtonClickedCallback)
{
	UConfirmedScreenInfoObject* CreatedInfoObject = nullptr;
	
	switch (InConfirmScreenType)
	{
	case EConfirmScreenType::Ok:
		CreatedInfoObject = UConfirmedScreenInfoObject::CreateOkScreen(InScreenTitle, InScreenMsg);
		break;
	case EConfirmScreenType::YesNo:
		CreatedInfoObject = UConfirmedScreenInfoObject::CreateYesNoScreen(InScreenTitle, InScreenMsg);
		break;
	case EConfirmScreenType::OkCancel:
		CreatedInfoObject = UConfirmedScreenInfoObject::CreateOkCancelScreen(InScreenTitle, InScreenMsg);
		break;
	case EConfirmScreenType::Unknown:
		break;
	default:
		break;
	}
	
	check (CreatedInfoObject);
	
	PushSoftWidgetToStackAsync_Internal(
		FrontendGameplayTags::Frontend_WidgetStack_Modal,
		UFrontendFunctionLibrary::GetFrontendSoftWidgetClassByTag(FrontendGameplayTags::Frontend_Widget_ConfirmScreen),
		[CreatedInfoObject, ButtonClickedCallback](const EAsyncPushWidgetState InPushState, UWidgetActivatableBase* InPushedWidget)
		{
			// Initialize the push to confirm screen.
			if (InPushState == EAsyncPushWidgetState::OnCreatedBeforePush)
			{
				// Cast and check that InPushedWidget is a UWidgetConfirmScreen type.
				UWidgetConfirmScreen* CreatedConfirmScreen = CastChecked<UWidgetConfirmScreen>(InPushedWidget);
				
				CreatedConfirmScreen->InitConfirmScreen(CreatedInfoObject, ButtonClickedCallback);
			}
		});
}