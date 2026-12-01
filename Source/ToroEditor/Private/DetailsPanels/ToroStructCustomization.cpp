// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "DetailsPanels/ToroStructCustomization.h"
#include "UObject/UnrealType.h"

void FToroStructCustomization::ForwardMetadata(const TSharedPtr<IPropertyHandle>& Property) const
{
	const TSharedPtr<IPropertyHandle> StructHandle = WeakStructHandle.Pin();
	if (!StructHandle.IsValid() || !StructHandle->IsValidHandle()
		|| !Property.IsValid() || !Property->IsValidHandle())
	{
		return;
	}

	if (const FProperty* StructProp = StructHandle->GetProperty())
	{
		if (const TMap<FName, FString>* MetadataMap = StructProp->GetMetaDataMap())
		{
			for (const TPair<FName, FString>& Metadata : *MetadataMap)
			{
				Property->SetInstanceMetaData(Metadata.Key, Metadata.Value);
			}
		}
	}

	if (const TMap<FName, FString>* InstanceMetadata = StructHandle->GetInstanceMetaDataMap())
	{
		for (const TPair<FName, FString>& Metadata : *InstanceMetadata)
		{
			Property->SetInstanceMetaData(Metadata.Key, Metadata.Value);
		}
	}
}

void FToroStructCustomization::CustomizeHeader(TSharedRef<IPropertyHandle> StructHandle,
	FDetailWidgetRow&, IPropertyTypeCustomizationUtils&)
{
	WeakStructHandle = StructHandle;
}

void FToroStructCustomization::CustomizeChildren(TSharedRef<IPropertyHandle> StructHandle,
	IDetailChildrenBuilder&, IPropertyTypeCustomizationUtils&)
{
	WeakStructHandle = StructHandle;
}
