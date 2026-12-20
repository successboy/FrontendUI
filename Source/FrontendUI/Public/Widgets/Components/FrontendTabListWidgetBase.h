// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonTabListWidgetBase.h"

#include "FrontendTabListWidgetBase.generated.h"

class UFrontendCommonButtonBase;

/**
 * Abstract macro specifier = Should always be subclassed by a widget blueprint class asset.
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class FRONTENDUI_API UFrontendTabListWidgetBase : public UCommonTabListWidgetBase
{
	GENERATED_BODY()
	
public:
	void RequestRegisterTab(const FName& InTabID, const FText& InTabDisplayName);
	
protected:
	
private:
	/** Creates editor-only tabs, requiring marking as UPROPERTY. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Frontend UI",
		meta = (AllowPrivateAccess = "true", ClampMin = "1", ClampMax = "10"))
	int32 DebugEditorPreviewTabCount = 3;
	
	/** Frontend Common Button class to use for the tab list. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Frontend UI", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UFrontendCommonButtonBase> TabButtonEntryWidgetClass;
	
	//~ Begin UWidget interface
#if WITH_EDITOR	
	virtual void ValidateCompiledDefaults(class IWidgetCompilerLog& CompileLog) const override;
#endif
	//~ End UWidget interface
};