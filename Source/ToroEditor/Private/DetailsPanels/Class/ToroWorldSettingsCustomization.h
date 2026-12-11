// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DetailsPanels/ToroClassCustomization.h"
#include "GameWorld/ToroWorldSettings.h"
#include "Widgets/Text/STextBlock.h"
#include "InstancedStructDetails.h"
#include "DetailCategoryBuilder.h"
#include "DetailWidgetRow.h"

#define CLASS_NAME AToroWorldSettings
#define LOCTEXT_NAMESPACE "ToroEditor"
class FToroWorldSettingsCustomization : public FToroClassCustomization
{
	struct FConfigRow
	{
		TSharedRef<IPropertyHandle> Handle;
		FText DisplayName;
		FText TooltipText;
		int32 Priority;
		uint32 Index;
	};

	class FConfigEntryBuilder final : public FInstancedStructDataDetails
	{
	public:

		FConfigEntryBuilder(const FConfigRow& Entry)
			: FInstancedStructDataDetails(Entry.Handle)
			, RowName(*FString::Printf(TEXT("ToroWorldConfig_%u"), Entry.Index))
			, DisplayName(Entry.DisplayName)
			, TooltipText(Entry.TooltipText)
		{}

	private:

		FName RowName;
		FText DisplayName;
		FText TooltipText;

		virtual FName GetName() const override
		{
			return RowName;
		}

		virtual void GenerateHeaderRowContent(FDetailWidgetRow& Row) override
		{
			Row.NameContent()
			[
				SNew(STextBlock)
				.Text(DisplayName)
				.ToolTipText(TooltipText)
				.Font(IDetailLayoutBuilder::GetDetailFontBold())
			];
		}
	};

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override
	{
		GET_CLASS_PROPERTY_VAR_NS(Configs, Configs);
		const TSharedPtr<IPropertyHandleArray> ConfigArray = Configs->AsArray();
		if (!ConfigArray.IsValid())
		{
			return;
		}

		IDetailCategoryBuilder& Category = DetailBuilder.EditCategory(TEXT("WorldConfigs"),
			LOCTEXT("WorldConfigs", "World Configs"), ECategoryPriority::Important);

		GET_CLASS_PROPERTY_VAR_NS(RefreshConfigsButton, RefreshConfigs);
		if (RefreshConfigs->IsValidHandle())
		{
			Category.AddProperty(RefreshConfigs);
		}

		uint32 NumConfigs = 0;
		ConfigArray->GetNumElements(NumConfigs);

		TArray<FConfigRow> Rows;
		Rows.Reserve(NumConfigs);
		for (uint32 i = 0; i < NumConfigs; i++)
		{
			const TSharedRef<IPropertyHandle> Entry = ConfigArray->GetElement(i);

			TArray<void*> Values;
			Entry->AccessRawData(Values);
			const TInstancedStruct<FToroWorldConfig>* Instance = Values.IsEmpty()
				? nullptr : static_cast<const TInstancedStruct<FToroWorldConfig>*>(Values[0]);

			const FToroWorldConfig* Config = Instance ? Instance->GetPtr<FToroWorldConfig>() : nullptr;
			const UScriptStruct* Struct = Instance ? Instance->GetScriptStruct() : nullptr;
			Rows.Add({
				Entry,
				Struct ? Struct->GetDisplayNameText() : LOCTEXT("WorldConfigEntry", "World Config"),
				Struct ? Struct->GetToolTipText() : LOCTEXT("WorldConfigEntry", "World Config"),
				Config ? Config->DisplayPriority : 0,
				i
			});
		}

		Rows.StableSort([](const FConfigRow& A, const FConfigRow& B)
		{
			if (A.Priority != B.Priority)
			{
				return A.Priority < B.Priority;
			}
			return A.DisplayName.CompareTo(B.DisplayName) < 0;
		});

		for (const FConfigRow& Row : Rows)
		{
			Category.AddCustomBuilder(MakeShared<FConfigEntryBuilder>(Row));
		}

		DetailBuilder.SortCategories([](const TMap<FName, IDetailCategoryBuilder*>& Categories)
		{
			const TArray<FName> Ordered = {
				TEXT("WorldConfigs"),
				TEXT("World"),
				TEXT("PostProcess")
			};

			for (int32 i = 0; i < Ordered.Num(); i++)
			{
				if (IDetailCategoryBuilder* const* CategoryBuilder = Categories.Find(Ordered[i]))
				{
					(*CategoryBuilder)->SetSortOrder(1900 + i);
				}
			}
		});
	}
};
#undef LOCTEXT_NAMESPACE
#undef CLASS_NAME
