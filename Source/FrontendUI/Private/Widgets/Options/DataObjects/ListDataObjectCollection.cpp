// Copyright MODogma. All Rights Reserved.

#include "Widgets/Options/DataObjects/ListDataObjectCollection.h"

void UListDataObjectCollection::AddChildListData(UListDataObjectBase* InChildListData)
{
	// Notify child list data to init itself.
	InChildListData->InitDataObject();
	
	// Set child list data's parent to self.
	InChildListData->SetParentData(this);
	
	ChildListObjects.Add(InChildListData);
}

bool UListDataObjectCollection::HasAnyChildListData() const
{
	return !ChildListObjects.IsEmpty();
}