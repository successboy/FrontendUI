// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ListDataObjectBase.h"

#include "ListDataObjectCollection.generated.h"

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UListDataObjectCollection : public UListDataObjectBase
{
	GENERATED_BODY()
	
public:
	void AddChildListData(UListDataObjectBase* InChildListData);
	
	//~ Begin UListDataObjectBase interface.
	virtual TArray<UListDataObjectBase*> GetAllChildListData() const override { return ChildListObjects; }
	virtual bool HasAnyChildListData() const override;
	//~ End UListDataObjectBase interface.
	
protected:
	
private:
	// TODO: Wouldn't a smart pointer be better (replace all pointer types in the project)?
	/** Marked as UPROPERTY with transient specifier to optimize the pointers. */
	UPROPERTY(Transient)
	TArray<UListDataObjectBase*> ChildListObjects;
};