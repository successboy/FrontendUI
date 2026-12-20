// Copyright MODogma. All Rights Reserved.

#include "Widgets/Components/FrontendCommonListView.h"
#include "Editor/WidgetCompilerLog.h"
#include "Widgets/Options/DataAssetListEntryMapping.h"
#include "Widgets/Options/DataObjects/ListDataObjectBase.h"
#include "Widgets/Options/ListEntries/WidgetListEntryBase.h"

#define LOCTEXT_NAMESPACE "FrontendCommonListView"

#if WITH_EDITOR
void UFrontendCommonListView::ValidateCompiledDefaults(class IWidgetCompilerLog& CompileLog) const
{
	Super::ValidateCompiledDefaults(CompileLog);
	
	if (!DataListEntryMapping)
	{
		CompileLog.Error(FText::Format(LOCTEXT(
			"InvalidDataListEntryMapping",
			"DataListEntryMapping of class={0} has no valid data asset!"),
			FText::FromString(GetClass()->GetName())));
	}
}
#endif

UUserWidget& UFrontendCommonListView::OnGenerateEntryWidgetInternal(
	UObject* Item,
	TSubclassOf<UUserWidget> DesiredEntryClass,
	const TSharedRef<STableViewBase>& OwnerTable)
{
	// Editor valid check. Fallthrough to parent function as entries require runtime data.
	if (IsDesignTime())
	{
		return Super::OnGenerateEntryWidgetInternal(Item, DesiredEntryClass, OwnerTable);
	}
	
	// Generate the proper list entry widget, if the data object is valid.
	const UListDataObjectBase* ListDataObject = CastChecked<UListDataObjectBase>(Item);
	if (const TSubclassOf<UWidgetListEntryBase> ListEntriesWidget =
		DataListEntryMapping->GetEntryWidgetClassFromDataObject(ListDataObject))
	{
		return GenerateTypedEntry<UWidgetListEntryBase>(ListEntriesWidget, OwnerTable);
	}
	
	// Fallthrough to parent function if widget entry could not be constructed.
	return Super::OnGenerateEntryWidgetInternal(Item, DesiredEntryClass, OwnerTable);
}

#undef LOCTEXT_NAMESPACE