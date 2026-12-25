// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

namespace ToroDetailsCustomizationUtils
{
	[[nodiscard]] TOROEDITOR_API TSharedRef<SWidget> CreateArrayEntryButtons(
		TWeakPtr<IPropertyUtilities> Utilities, TSharedPtr<IPropertyHandleArray> Array, uint32 Index);
}