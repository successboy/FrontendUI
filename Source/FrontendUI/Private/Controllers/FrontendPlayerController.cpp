// Copyright MODogma. All Rights Reserved.

#include "Controllers/FrontendplayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/CameraActor.h"
#include "FrontendSettings/FrontendGameUserSettings.h"

void AFrontendPlayerController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);
	
	TArray<AActor*> CameraActors;
	UGameplayStatics::GetAllActorsOfClassWithTag(
		this,
		ACameraActor::StaticClass(),
		FName("Default"),
		CameraActors);
	
	if (!CameraActors.IsEmpty())
	{
		// Set the first camera actor as the view target.
		SetViewTarget(CameraActors[0]);
	}
	
	UFrontendGameUserSettings* GameUserSettings = UFrontendGameUserSettings::Get();
	
	// Store hardware benchmark result if it hasn't been cached.
	if (GameUserSettings->GetLastCPUBenchmarkResult() == -1.0f || GameUserSettings->GetLastGPUBenchmarkResult() == -1.0f)
	{
		GameUserSettings->RunHardwareBenchmark();
		GameUserSettings->ApplyHardwareBenchmarkResults();
	}
}