// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "ToroEditor.h"
#include "ToroSlateStyle.h"

class FToroEditorStyle final : public FToroSlateStyle
{
public:

	static inline const FName StyleName = TEXT("ToroEditorStyle");

	FToroEditorStyle()
		: FToroSlateStyle(StyleName)
	{}

private:

	virtual void AddResources() override
	{
		SetContentRoot(FToroEditorModule::GetPluginDir() / TEXT("Resources"));

		AddSVG(TEXT("ClassIcon.ToroDataAsset"), TEXT("Icons/Class_ToroDataAsset"), Icon24x24);
		AddSVG(TEXT("ClassThumbnail.ToroDataAsset"), TEXT("Icons/Class_ToroDataAsset"), Icon64x64);

		AddSVG(TEXT("ClassIcon.ToroDatabase"), TEXT("Icons/Class_ToroDatabase"), Icon24x24);
		AddSVG(TEXT("ClassThumbnail.ToroDatabase"), TEXT("Icons/Class_ToroDatabase"), Icon64x64);

		AddSVG(TEXT("ClassIcon.ItemDefinition"), TEXT("Icons/Class_ItemDefinition"), Icon24x24);
		AddSVG(TEXT("ClassThumbnail.ItemDefinition"), TEXT("Icons/Class_ItemDefinition"), Icon64x64);

		AddSVG(TEXT("ClassIcon.SceneProfile"), TEXT("Icons/Class_SceneProfile"), Icon24x24);
		AddSVG(TEXT("ClassThumbnail.SceneProfile"), TEXT("Icons/Class_SceneProfile"), Icon64x64);
	}
};
