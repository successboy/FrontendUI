// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/DataAssetListEntryMapping.h"
#include "Widgets/Options/DataObjects/ListDataObjectBase.h"

TSubclassOf<UWidgetListEntryBase> UDataAssetListEntryMapping::GetEntryWidgetClassFromDataObject(
	const UListDataObjectBase* InDataObject) const
{
	// The data object must be valid before proceeding.
	check(InDataObject);
	
	// Retrieve the individual data object class. When valid, trace back to parent class.
	// Repeat the loop until the list entry widget class matches the parent of the data object.
	for (UClass* DataObjectClass = InDataObject->GetClass();
		DataObjectClass;
		DataObjectClass = DataObjectClass->GetSuperClass())
	{
		if (TSubclassOf<UListDataObjectBase> ConvertedDataObjectClass = TSubclassOf<UListDataObjectBase>(DataObjectClass))
		{
			if (DataObjectListEntriesMap.Contains(ConvertedDataObjectClass))
			{
				// Return the value of the found key.
				return DataObjectListEntriesMap.FindRef(ConvertedDataObjectClass);
			}
		} 
	}
	
	return TSubclassOf<UWidgetListEntryBase>();
}