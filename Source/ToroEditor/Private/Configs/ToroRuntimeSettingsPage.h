// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DetailsViewArgs.h"
#include "Fonts/SlateFontInfo.h"
#include "IDetailsView.h"
#include "ISettingsModule.h"
#include "ISettingsSection.h"
#include "Styling/AppStyle.h"
#include "UObject/UObjectHash.h"
#include "PropertyEditorModule.h"
#include "Modules/ModuleManager.h"
#include "Utilities/ToroRuntimeSettings.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SBoxPanel.h"

#define LOCTEXT_NAMESPACE "ToroEditor"

/**
 * Hosts all loaded concrete ToroRuntimeSettings classes on a single Project Settings page.
 * Edits are saved to each class's default config file.
 */
class FToroRuntimeSettingsPage final
{
	inline static const FName ContainerName{TEXT("Project")};
	inline static const FName CategoryName{TEXT("Project")};
	inline static const FName SectionName{TEXT("ToroEngine")};

	// The settings registry only keeps a weak reference to custom widgets.
	inline static TSharedPtr<SScrollBox> Page;

	static void Populate(SVerticalBox& Content)
	{
		Content.ClearChildren();

		TArray<UClass*> Classes;
		GetDerivedClasses(UToroRuntimeSettings::StaticClass(), Classes);
		Classes.RemoveAll([](const UClass* Class)
		{
			return Class->HasAnyClassFlags(CLASS_Abstract | CLASS_Deprecated | CLASS_NewerVersionExists);
		});
		Classes.Sort([](const UClass& A, const UClass& B)
		{
			return A.GetPathName() < B.GetPathName();
		});

		if (Classes.IsEmpty())
		{
			Content.AddSlot()
			.AutoHeight()
			[
				SNew(STextBlock)
				.Text(LOCTEXT("CfgPageNoSettings", "No ToroEngine runtime settings are available."))
			];
			return;
		}

		FPropertyEditorModule& Module = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

		FDetailsViewArgs DetailsArgs;
		DetailsArgs.NameAreaSettings = FDetailsViewArgs::HideNameArea;
		DetailsArgs.bShowScrollBar = false;
		DetailsArgs.bAllowSearch = false;
		DetailsArgs.bShowOptions = false;

		FSlateFontInfo HeadingFont = FAppStyle::GetFontStyle("PropertyWindow.NormalFont");
		HeadingFont.Size = 16.0f;

		for (const UClass* Class : Classes)
		{
			UToroRuntimeSettings* Settings = Class->GetDefaultObject<UToroRuntimeSettings>();
			TSharedRef<IDetailsView> Details = Module.CreateDetailView(DetailsArgs);
			Details->SetObject(Settings);
			Details->OnFinishedChangingProperties().AddLambda(
				[Settings = TWeakObjectPtr(Settings)](const FPropertyChangedEvent&)
				{
					if (UToroRuntimeSettings* Defaults = Settings.Get())
					{
						Defaults->TryUpdateDefaultConfigFile();
					}
				});

			Content.AddSlot()
			.AutoHeight()
			[
				SNew(SExpandableArea)
				.AreaTitleFont(HeadingFont)
				.AreaTitle(Settings->GetSectionText())
				.BorderImage(FStyleDefaults::GetNoBrush())
				.AllowAnimatedTransition(false)
				.HeaderPadding(FMargin(8.0f))
				.BodyContent()
				[
					Details
				]
			];
		}
	}

public:

	static void Register()
	{
		static const FSlateColorBrush InsetBrush(FStyleColors::Recessed);

		const TSharedRef<SVerticalBox> Content = SNew(SVerticalBox);
		Page = SNew(SScrollBox)
			+SScrollBox::Slot()
			.Padding(1.0f)
			.FillSize(1.0f)
			[
				SNew(SBorder)
				.VAlign(VAlign_Fill)
				.Padding(FMargin(0.0f))
				.BorderImage(&InsetBrush)
				[
					Content
				]
			];

		ISettingsModule& Module = FModuleManager::LoadModuleChecked<ISettingsModule>("Settings");
		const TSharedPtr<ISettingsSection> Section = Module.RegisterSettings(
			ContainerName, CategoryName, SectionName,
			LOCTEXT("CfgPageTitle", "ToroEngine (Runtime)"),
			LOCTEXT("CfgPageDescription", "Configure ToroEngine runtime settings."),
			Page.ToSharedRef()
		);

		if (Section)
		{
			Section->OnSelect().BindLambda([WeakContent = TWeakPtr<SVerticalBox>(Content)]
			{
				if (const TSharedPtr<SVerticalBox> Panel = WeakContent.Pin())
				{
					Populate(*Panel);
				}
			});
		}
	}

	static void Unregister()
	{
		if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
		{
			SettingsModule->UnregisterSettings(ContainerName, CategoryName, SectionName);
		}
		Page.Reset();
	}
};

#undef LOCTEXT_NAMESPACE