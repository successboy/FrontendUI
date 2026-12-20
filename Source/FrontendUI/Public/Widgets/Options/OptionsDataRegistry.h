// Copyright MODogma. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

#include "OptionsDataRegistry.generated.h"

class ULocalPlayer;
class UListDataObjectCollection;
class UListDataObjectBase;

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UOptionsDataRegistry : public UObject
{
	GENERATED_BODY()
	
public:
	/** Gets called by options screen post-init of UOptionsDataRegistry. */
	void InitOptionsDataRegistry(const ULocalPlayer* InOwningLocalPlayer);
	
	/** TODO: Would this const reference return also be better as a smart pointer? */
	const TArray<UListDataObjectCollection*>& GetRegisteredOptionsTabCollections() const { return RegisteredOptionsTabCollections; }
	
	/** Returns a pointer array to list data by selected UCommonTabListWidgetBase from its tab ID. */
	TArray<UListDataObjectBase*> GetListSourceItemsWithID(const FName& InSelectedTabID) const;
	
protected:
	
private:
	/** TODO: Instead of marking as a transient UPROPERTY, would it be better to use a smart pointer type? */
	UPROPERTY(Transient)
	TArray<UListDataObjectCollection*> RegisteredOptionsTabCollections;
	
	void InitGameplayCollectionTab();
	void InitAudioCollectionTab();
	void InitGraphicsCollectionTab();
	void InitControlsCollectionTab(const ULocalPlayer* InOwningLocalPlayer);
	void InitPrivacyCollectionTab();
	void FindChildListDataRecursively(
		const UListDataObjectBase* InParentData,
		TArray<UListDataObjectBase*>& OutFoundChildListData) const;
};