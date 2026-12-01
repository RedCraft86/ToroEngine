// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Styling/SlateStyle.h"
#include "Styling/SlateStyleMacros.h"
#include "Styling/SlateStyleRegistry.h"
#include "Brushes/SlateImageBrush.h"
#include "Utilities/ToroLogging.h"

/**
 * Registers and owns named Slate styles for editor UI.
 * Give each concrete style a unique name and set its content root in AddResources before adding brushes.
 * Pass paths relative to that root without the extension. Duplicate brush names keep the first definition.
 * Release widgets that use the styles before unregistering them.
 */
class TOROEDITOR_API FToroSlateStyle : protected FSlateStyleSet, public TSharedFromThis<FToroSlateStyle>
{
	static inline TMap<FName, TSharedPtr<FToroSlateStyle>> RegisteredEntries = {};

public:

	/**
	 * Builds and registers a default-constructible style.
	 * Returns NAME_None if its name is empty or already registered.
	 */
	template<typename StyleSet>
	static FName Register()
	{
		static_assert(TIsDerivedFrom<StyleSet, FToroSlateStyle>::Value, "StyleSet must derive from FToroSlateStyle");

		TSharedPtr<FToroSlateStyle> Style = MakeShared<StyleSet>();
		if (Style->GetFName().IsNone())
		{
			TORO_LOG(Warning, TEXT("Attempting to register a style with no name."));
			Style.Reset();
			return NAME_None;
		}

		if (RegisteredEntries.Contains(Style->GetFName())
			|| FSlateStyleRegistry::FindSlateStyle(Style->GetFName()))
		{
			TORO_LOG(Warning, TEXT("Slate style with name '%s' already exists."), *Style->GetName());
			Style.Reset();
			return NAME_None;
		}

		Style->AddResources();
		FSlateStyleRegistry::RegisterSlateStyle(*Style);
		RegisteredEntries.Add(Style->GetFName(), Style);

		TORO_LOG(Info, TEXT("Registered slate style: %s"), *Style->GetName());
		return Style->GetFName();
	}

	/** Removes and releases every style registered through this helper. */
	static void UnregisterAll()
	{
		for (TPair<FName, TSharedPtr<FToroSlateStyle>>& Entry : RegisteredEntries)
		{
			if (Entry.Value.IsValid())
			{
				FSlateStyleRegistry::UnRegisterSlateStyle(Entry.Key);
				Entry.Value.Reset();

				TORO_LOG(Info, TEXT("Unregistered slate style: %s"), *Entry.Key.ToString());
			}
		}
		RegisteredEntries.Empty();
	}

	/** Returns the name used to look up this style in the Slate registry. */
	FORCEINLINE FName GetFName() const
	{
		return GetStyleSetName();
	}

	/** Returns the style's registry name as text. */
	FORCEINLINE FString GetName() const
	{
		return GetStyleSetName().ToString();
	}

protected:

	static inline const FVector2D Icon16x16{ 16.0f, 16.0f };
	static inline const FVector2D Icon20x20{ 20.0f, 20.0f };
	static inline const FVector2D Icon24x24{ 24.0f, 24.0f };
	static inline const FVector2D Icon32x32{ 32.0f, 32.0f };
	static inline const FVector2D Icon48x48{ 48.0f, 48.0f };
	static inline const FVector2D Icon64x64{ 64.0f, 64.0f };

	FToroSlateStyle()
		: FSlateStyleSet(NAME_None)
	{}

	FToroSlateStyle(const FName& InName)
		: FSlateStyleSet(InName)
	{}

	/** Returns whether this style has room for the brush name. Logs a warning if the name is already used. */
	bool CanAddBrush(const FName& Name) const
	{
		// Replacing a brush in the style's resource map would leak the previous brush.
		if (BrushResources.Contains(Name))
		{
			TORO_LOG(Warning, TEXT("Slate style '%s' already contains brush '%s'."), *GetName(), *Name.ToString());
			return false;
		}
		return true;
	}

	/** Adds a PNG brush with the given draw size in Slate units. */
	void AddPNG(const FName& Name, const FString& Path, const FVector2D& Size)
	{
		if (CanAddBrush(Name))
		{
			Set(Name, new IMAGE_BRUSH(Path, Size));
		}
	}

	/** Adds an SVG brush with the given draw size in Slate units. */
	void AddSVG(const FName& Name, const FString& Path, const FVector2D& Size)
	{
		if (CanAddBrush(Name))
		{
			Set(Name, new IMAGE_BRUSH_SVG(Path, Size));
		}
	}

	/** Sets up the content root and resources before the style is registered with Slate. */
	virtual void AddResources() = 0;
};
