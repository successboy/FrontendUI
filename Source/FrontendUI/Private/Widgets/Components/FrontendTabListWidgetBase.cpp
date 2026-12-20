// Copyright MODogma. All Rights Reserved.

#include "Widgets/Components/FrontendTabListWidgetBase.h"
#include "Editor/WidgetCompilerLog.h"
#include "Widgets/Components/FrontendCommonButtonBase.h"

#define LOCTEXT_NAMESPACE "FrontendTabListWidgetBase"

#if WITH_EDITOR
void UFrontendTabListWidgetBase::ValidateCompiledDefaults(class IWidgetCompilerLog& CompileLog) const
{
	Super::ValidateCompiledDefaults(CompileLog);
	
	if (!TabButtonEntryWidgetClass)
	{
		CompileLog.Error(FText::Format(
			LOCTEXT("IncorrectClass",
				"TabButtonEntryWidgetClass has no valid UFrontendCommonButtonBase entries in class={0}!"),
			FText::FromString(GetClass()->GetName())));
	}
}
#endif

void UFrontendTabListWidgetBase::RequestRegisterTab(const FName& InTabID, const FText& InTabDisplayName)
{
	// Register the tab with an empty ContentWidget (we'll attach to widget asset later).
	RegisterTab(InTabID, TabButtonEntryWidgetClass, nullptr);
	
	if (UFrontendCommonButtonBase* TabButton = Cast<UFrontendCommonButtonBase>(GetTabButtonBaseByID(InTabID)))
	{
		TabButton->SetButtonText(InTabDisplayName);
	}
}

#undef LOCTEXT_NAMESPACE