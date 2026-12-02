// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "DetailsPanels/ToroStructCustomization.h"

class SBox;

/**
 * Shows one member's editor in the struct's Details header and exposes the remaining members below it.
 * Use HeaderProperty metadata on the struct type to name that member. The first child is the fallback.
 */
class TOROEDITOR_API FToroInlineStructCustomization final : public FToroStructCustomization
{
	TSharedPtr<SBox> HeaderValueWidget;
	TSharedPtr<IPropertyHandle> HeaderProperty;

	TSharedPtr<IPropertyHandle> GetHeaderProperty();

	virtual bool ShouldInlineKey() const override { return true; }

	virtual void CustomizeHeader(TSharedRef<IPropertyHandle> StructHandle, FDetailWidgetRow& HeaderRow,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override;

	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> StructHandle, IDetailChildrenBuilder& ChildBuilder,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override;
};
