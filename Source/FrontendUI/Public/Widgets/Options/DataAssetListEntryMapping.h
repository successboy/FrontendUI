// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"

#include "DataAssetListEntryMapping.generated.h"

class UListDataObjectBase;
class UWidgetListEntryBase;

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UDataAssetListEntryMapping : public UDataAsset
{
	GENERATED_BODY()
	
public:
	/** Get the widget class for the list entry to generate. */
	TSubclassOf<UWidgetListEntryBase> GetEntryWidgetClassFromDataObject(const UListDataObjectBase* InDataObject) const;

protected:

private:
	/** Stores the mapping between the object and widget class. */
	UPROPERTY(EditDefaultsOnly)
	TMap<TSubclassOf<UListDataObjectBase>, TSubclassOf<UWidgetListEntryBase>> DataObjectListEntriesMap;
};