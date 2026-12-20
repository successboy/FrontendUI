// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/WidgetKeyRemapScreen.h"
#include "Framework/Application/IInputProcessor.h"
#include "CommonRichTextBlock.h"
#include "CommonInputSubsystem.h"
#include "ICommonInputModule.h"
#include "CommonUITypes.h"

class FKeyRemapScreenInputPreprocessor : public IInputProcessor
{
public:
	FKeyRemapScreenInputPreprocessor(const ECommonInputType InInputTypeToListenTo, ULocalPlayer* InOwningLocalPlayer)
		: CachedInputTypeToListenTo(InInputTypeToListenTo)
		, CachedWeakOwningLocalPlayer(InOwningLocalPlayer)
	{}
	
	DECLARE_DELEGATE_OneParam(FOnInputPreprocessorKeyPressedDelegate, const FKey& /*PressedKey*/)
	FOnInputPreprocessorKeyPressedDelegate OnInputPreprocessorKeyPressed;
	
	DECLARE_DELEGATE_OneParam(FOnInputPreprocessorKeySelectCanceledDelegate, const FString& /*CanceledReason*/)
	FOnInputPreprocessorKeySelectCanceledDelegate OnInputPreprocessorKeySelectCanceled;
	
protected:
	//~ Begin IInputProcessor interface.
	virtual void Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor) override {}
	
	virtual bool HandleKeyDownEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent) override
	{
		ProcessPressedKey(InKeyEvent.GetKey());
		
		return true;
	}
	
	virtual bool HandleMouseButtonDownEvent( FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override
	{
		ProcessPressedKey(MouseEvent.GetEffectingButton());
		
		return true;
	}
	//~ End IInputProcessor interface.
	
	void ProcessPressedKey(const FKey& InPressedKey)
	{
		// User wants to cancel the key remapping, broadcast canceled delegate with message.
		if (InPressedKey == EKeys::Escape)
		{
			// Broadcast CanceledReason.
			OnInputPreprocessorKeySelectCanceled.ExecuteIfBound(TEXT("Key remap canceled."));
			
			return;
		}
		
		const UCommonInputSubsystem* InputSubsystem = UCommonInputSubsystem::Get(CachedWeakOwningLocalPlayer.Get());
		
		check (InputSubsystem);
		
		const ECommonInputType CurrentInputType = InputSubsystem->GetCurrentInputType();
		
		// Cancel the remapping if using a different input from the query options.
		switch (CachedInputTypeToListenTo)
		{
		case ECommonInputType::MouseAndKeyboard:
			if (InPressedKey.IsGamepadKey() || CurrentInputType == ECommonInputType::Gamepad || InPressedKey.IsTouch())
			{
				// Broadcast CanceledReason.
				OnInputPreprocessorKeySelectCanceled.ExecuteIfBound(
					TEXT("Detected non-mouse-and-keyboard input. Key remap canceled."));
				
				return;
			}
			
			break;
		case ECommonInputType::Gamepad:
			// The reserved confirm button on the gamepad has been pressed.
			if (CurrentInputType == ECommonInputType::Gamepad && InPressedKey == EKeys::LeftMouseButton)
			{
				// The ContextString of GetRow doesn't matter, so we could pass an empty string or reminder placeholder.
				const FCommonInputActionDataBase* InputActionData =
					ICommonInputModule::GetSettings().GetDefaultClickAction().
					GetRow<FCommonInputActionDataBase>(TEXT(""));
				
				check(InputActionData);
				
				// Broadcast the mapped player key for the default click action.
				OnInputPreprocessorKeyPressed.ExecuteIfBound(InputActionData->GetDefaultGamepadInputTypeInfo().GetKey());
				
				return;
			}
			
			if (!InPressedKey.IsGamepadKey())
			{
				// Broadcast CanceledReason.
				OnInputPreprocessorKeySelectCanceled.ExecuteIfBound(
					TEXT("Detected non-gamepad input. Key remap canceled."));
				
				return;
			}
			
			break;
		case ECommonInputType::Touch:
			break;
		default:
			break;
		}
		
		// Broadcast the successful key remapping result.
		OnInputPreprocessorKeyPressed.ExecuteIfBound(InPressedKey);
	}
	
private:
	ECommonInputType CachedInputTypeToListenTo;
	TWeakObjectPtr<ULocalPlayer> CachedWeakOwningLocalPlayer;
};

void UWidgetKeyRemapScreen::NativeOnActivated()
{
	Super::NativeOnActivated();
	
	CachedInputPreprocessor = MakeShared<FKeyRemapScreenInputPreprocessor>(CachedDesiredInputType, GetOwningLocalPlayer());
	CachedInputPreprocessor->OnInputPreprocessorKeyPressed.BindUObject(this, &ThisClass::OnValidKeyPressDetected);
	CachedInputPreprocessor->OnInputPreprocessorKeySelectCanceled.BindUObject(this, &ThisClass::OnKeySelectCanceled);
	FSlateApplication::Get().RegisterInputPreProcessor(CachedInputPreprocessor, -1);
	
	// Set the content of the rich text message.
	FString InputDeviceName;
	
	switch (CachedDesiredInputType)
	{
	case ECommonInputType::MouseAndKeyboard:
		InputDeviceName = TEXT("Mouse and Keyboard");
		break;
	case ECommonInputType::Gamepad:
		InputDeviceName = TEXT("Gamepad");
		break;
	case ECommonInputType::Touch:
		InputDeviceName = TEXT("Touch");
		break;
	default:
		break;
	}
	
	// Rich text tags match the style data table asset row names.
	const FString DisplayRichMessage = FString::Printf(TEXT("<KeyRemapDefault>Press any</> <KeyRemapHighlight>%s</> <KeyRemapDefault>key.</>"), *InputDeviceName);
	CommonRichTextRemapMessage->SetText(FText::FromString(DisplayRichMessage));
}

void UWidgetKeyRemapScreen::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();
	
	if (CachedInputPreprocessor)
	{
		FSlateApplication::Get().UnregisterInputPreProcessor(CachedInputPreprocessor);
		
		// Reset the pointer back to nullptr to free memory.
		CachedInputPreprocessor.Reset();
	}
}

void UWidgetKeyRemapScreen::OnValidKeyPressDetected(const FKey& PressedKey)
{
	RequestDeactivateWidget([this, PressedKey]()
	{
		OnKeyRemapScreenKeyPressed.ExecuteIfBound(PressedKey);
	});
}

void UWidgetKeyRemapScreen::OnKeySelectCanceled(const FString& CanceledReason)
{
	RequestDeactivateWidget([this, CanceledReason]()
	{
		OnKeyRemapScreenKeySelectCanceled.ExecuteIfBound(CanceledReason);
	});
}

void UWidgetKeyRemapScreen::RequestDeactivateWidget(TFunction<void()> PreDeactivateCallback)
{
	// Delay a tick for proper input capture.
	FTSTicker::GetCoreTicker().AddTicker(
		FTickerDelegate::CreateLambda([this, PreDeactivateCallback](float DeltaTime) -> bool
		{
			PreDeactivateCallback();
			DeactivateWidget();
			
			return false;
		}));
}