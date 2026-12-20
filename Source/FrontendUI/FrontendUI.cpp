// Copyright Epic Games, Inc. All Rights Reserved.

#include "FrontendUI.h"
#include "Modules/ModuleManager.h"
#include "FrontendUILog.h"

// Define in only one source file for the plugin, or produces redefinition linker errors.
DEFINE_LOG_CATEGORY(LogFrontendUI);

IMPLEMENT_PRIMARY_GAME_MODULE( FDefaultGameModuleImpl, FrontendUI, "FrontendUI" );
