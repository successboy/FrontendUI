// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonListView.h"

#include "FrontendCommonListView.generated.h"

class UDataAssetListEntryMapping;

// Prevents PCH dependencies by forward-declaring all parameter types.
class STableViewBase;
class IWidgetCompilerLog;

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UFrontendCommonListView : public UCommonListView
{
	GENERATED_BODY()
	
public:

protected:
	//~ Begin UCommonListView interface.
	virtual UUserWidget& OnGenerateEntryWidgetInternal(
		UObject* Item,
		TSubclassOf<UUserWidget> DesiredEntryClass,
		const TSharedRef<STableViewBase>& OwnerTable) override;
	//~ Begin UCommonListView interface.

private:
	//~ Begin UWidget interface.
#if WITH_EDITOR
	virtual void ValidateCompiledDefaults(class IWidgetCompilerLog& CompileLog) const override;
#endif
	//~ End UWidget interface.
	
	/** Source data object list map used to generate list view entries. */
	UPROPERTY(EditAnywhere, Category = "Frontend UI")
	UDataAssetListEntryMapping* DataListEntryMapping;
};