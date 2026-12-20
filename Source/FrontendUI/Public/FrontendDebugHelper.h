// Copyright MODogma. All Rights Reserved.

#pragma once

#include "FrontendUILog.h"

namespace FrontendDebug
{
	static void PrintMessage(
		const FString& InMessage,
		const float InDuration = 10.0f,
		const int32 InKey = -1,
		const FColor& InColor = FColor::MakeRandomColor()/*Magenta*/)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(InKey, InDuration, InColor, InMessage);
			UE_LOG(LogFrontendUI, Warning, TEXT("%s"), *InMessage);
		}
	}
}