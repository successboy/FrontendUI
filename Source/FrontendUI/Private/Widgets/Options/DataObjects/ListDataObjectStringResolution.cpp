// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/DataObjects/ListDataObjectStringResolution.h"
#include "Kismet/KismetSystemLibrary.h"
#include "FrontendSettings/FrontendGameUserSettings.h"

#define LOCTEXT_NAMESPACE "ListDataObjectStringResolution"

void UListDataObjectStringResolution::InitResolutionValues()
{
	TArray<FIntPoint> AvailableResolutions;
	UKismetSystemLibrary::GetSupportedFullscreenResolutions(AvailableResolutions); // Max = 2715 x 1697.
	// UKismetSystemLibrary::GetConvenientWindowedResolutions(AvailableResolutions); // Max = 1600 x 1000.
	AvailableResolutions.Sort([](const FIntPoint& A, const FIntPoint& B) -> bool
	{
		// Place A before B if smaller, creating an ascending sort.
		return A.SizeSquared() < B.SizeSquared();
	});
	
	// TODO: The last resolution on test monitor is above the supported maximum,
	// perhaps there is an alternative to GetSupportedFullscreenResolutions which gets the recommended maximum,
	// or extra gating logic to add?
	NativeResolution = ResToValueString(AvailableResolutions.Last());
	
	for (const FIntPoint& Resolution : AvailableResolutions)
	{
		// Treat native resolution as unique and not a duplicate option.
		if (Resolution == AvailableResolutions.Last())
		{
			AddDynamicOption(
				NativeResolution,
				FText::Format(LOCTEXT("Native", "Native ({0})"), ResToDisplayText(Resolution)));
		}
		
		AddDynamicOption(ResToValueString(Resolution), ResToDisplayText(Resolution));
	}
	
	// The monitor will likely be using the maximum resolution natively,
	// but user could have changed (and AvailableResolutions appears to be inaccurate for the current monitor). 
	SetDefaultValueFromString(NativeResolution);
}

void UListDataObjectStringResolution::OnDataObjectInitialized()
{
	Super::OnDataObjectInitialized();
	
	// No display text exists for current screen resolution (e.g. unpredictable PIE window sizes).
	if (!TrySetDisplayTextFromStringValue(CurrentStringValue))
	{
		CurrentDisplayText = ResToDisplayText(UFrontendGameUserSettings::Get()->GetScreenResolution());
	}
}

FString UListDataObjectStringResolution::ResToValueString(const FIntPoint& InResolution) const
{
	return FString::Printf(TEXT("(X=%i, Y=%i)"), InResolution.X, InResolution.Y);
}

FText UListDataObjectStringResolution::ResToDisplayText(const FIntPoint& InResolution) const
{
	const FString DisplayText = FString::Printf(TEXT("%i x %i"), InResolution.X, InResolution.Y);
	return FText::FromString(DisplayText);
}

#undef LOCTEXT_NAMESPACE