// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "UserInterface/Elements/AnimatedWidgetList.h"
#include "Components/SizeBoxSlot.h"
#include "Components/VerticalBox.h"
#include "Components/SizeBox.h"
#include "Components/Widget.h"
#include "Widgets/SWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Types/WidgetActiveTimerDelegate.h"
#include "Types/SlateEnums.h"

UAnimatedWidgetList::UAnimatedWidgetList(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, EntryPadding(0.0f, 2.0f)
	, EntryTime(0.2f)
	, bFadeEntry(true)
{
}

FGuid UAnimatedWidgetList::AddEntry(UWidget* InWidget, bool bAddAtTop)
{
	if (!IsValid(InWidget) || InWidget == this || InWidget->GetParent())
	{
		return FGuid();
	}

	if (!GetRootWidget() || !WidgetTree)
	{
		Initialize();
	}

	FEntry& Entry = Entries.Emplace_GetRef();
	Entry.SizeBox = WidgetTree->ConstructWidget<USizeBox>();
	Entry.SizeBox->SetClipping(EWidgetClipping::ClipToBounds);
	Entry.SizeBox->SetHeightOverride(0.0f);

	USizeBoxSlot* SizeSlot = CastChecked<USizeBoxSlot>(Entry.SizeBox->AddChild(InWidget));
	SizeSlot->SetHorizontalAlignment(HAlign_Fill);
	SizeSlot->SetVerticalAlignment(VAlign_Fill);
	SizeSlot->SetPadding(EntryPadding);

	const FGuid EntryId = Entry.EntryId;
	StartTickTimer();
	UVerticalBox* RootBox = CastChecked<UVerticalBox>(GetRootWidget());
	if (bAddAtTop)
	{
		const TArray<UWidget*> ExistingRows = RootBox->GetAllChildren();
		RootBox->AddChild(Entry.SizeBox.Get());
		for (UWidget* Row : ExistingRows)
		{
			RootBox->AddChild(Row);
		}
	}
	else
	{
		RootBox->AddChild(Entry.SizeBox.Get());
	}

	return EntryId;
}

void UAnimatedWidgetList::RemoveEntry(const FGuid& InGuid)
{
	if (!InGuid.IsValid())
	{
		return;
	}

	if (FEntry* Entry = Entries.FindByPredicate([InGuid](const FEntry& Candidate)
		{
			return Candidate.EntryId == InGuid;
		}))
	{
		if (USizeBox* SizeBox = Entry->SizeBox.Get())
		{
			Entry->StartHeight = SizeBox->GetHeightOverride();
			if (!SizeBox->IsHeightOverride() && SizeBox->GetCachedWidget().IsValid())
			{
				SizeBox->ForceLayoutPrepass();
				Entry->StartHeight = SizeBox->GetDesiredSize().Y;
				SizeBox->SetHeightOverride(Entry->StartHeight);
			}
		}

		Entry->TargetHeight = 0.0f;
		Entry->ElapsedTime = 0.0f;
		Entry->bAnimating = true;
		Entry->EntryId.Invalidate();
		StartTickTimer();
	}
}

void UAnimatedWidgetList::GetAllEntries(TArray<FGuid>& OutEntries)
{
	OutEntries.Reset(Entries.Num());
	for (const FEntry& Entry : Entries)
	{
		if (Entry.EntryId.IsValid())
		{
			OutEntries.Add(Entry.EntryId);
		}
	}
}

bool UAnimatedWidgetList::HasEntry(const FGuid& InGuid) const
{
	if (!InGuid.IsValid())
	{
		return false;
	}

	return Entries.ContainsByPredicate([InGuid](const FEntry& Entry)
	{
		return Entry.EntryId == InGuid;
	});
}

bool UAnimatedWidgetList::HasAnyEntries() const
{
	return Entries.ContainsByPredicate([](const FEntry& Entry)
	{
		return Entry.EntryId.IsValid();
	});
}

void UAnimatedWidgetList::StopTickTimer()
{
	if (const TSharedPtr<FActiveTimerHandle> Handle = TickTimer.Pin())
	{
		if (const TSharedPtr<SWidget> ListWidget = GetRootWidget()->GetCachedWidget())
		{
			ListWidget->UnRegisterActiveTimer(Handle.ToSharedRef());
		}
	}
	TickTimer.Reset();
}

void UAnimatedWidgetList::StartTickTimer()
{
	if (!TickTimer.IsValid())
	{
		if (const TSharedPtr<SWidget> ListWidget = GetRootWidget()->GetCachedWidget())
		{
			TickTimer = ListWidget->RegisterActiveTimer(
				0.0f, FWidgetActiveTimerDelegate::CreateUObject(this, &UAnimatedWidgetList::OnTick)
			);
		}
	}
}

EActiveTimerReturnType UAnimatedWidgetList::OnTick(double, float DeltaTime)
{
	bool bHasActiveEntries = false;
	for (auto It = Entries.CreateIterator(); It; ++It)
	{
		FEntry& Entry = *It;
		if (!Entry.bAnimating)
		{
			continue;
		}

		USizeBox* SizeBox = Entry.SizeBox.Get();
		UWidget* Content = SizeBox ? SizeBox->GetContent() : nullptr;
		if (!Content)
		{
			if (SizeBox)
			{
				SizeBox->RemoveFromParent();
			}

			It.RemoveCurrent();
			continue;
		}

		if (!Entry.bMeasured && Entry.EntryId.IsValid())
		{
			if (!Content->GetCachedWidget().IsValid())
			{
				bHasActiveEntries = true;
				continue;
			}

			Content->ForceLayoutPrepass();
			Entry.TargetHeight = Content->GetDesiredSize().Y
				+ CastChecked<USizeBoxSlot>(Content->Slot)
					->GetPadding().GetTotalSpaceAlong<Orient_Vertical>();

			Entry.bMeasured = true;
		}

		Entry.ElapsedTime += DeltaTime;
		const float Alpha = FMath::Clamp(Entry.ElapsedTime / FMath::Max(EntryTime, 0.05f), 0.0f, 1.0f);
		SizeBox->SetHeightOverride(FMath::Lerp(Entry.StartHeight, Entry.TargetHeight, Alpha));
		if (bFadeEntry)
		{
			SizeBox->SetRenderOpacity(Entry.EntryId.IsValid() ? Alpha : (1.0f - Alpha));
		}

		Entry.bAnimating = Alpha < 1.0f && Entry.StartHeight != Entry.TargetHeight;

		if (Entry.bAnimating)
		{
			bHasActiveEntries = true;
		}
		else if (!Entry.EntryId.IsValid())
		{
			SizeBox->RemoveFromParent();
			SizeBox->RemoveChild(Content);
			It.RemoveCurrent();
		}
		else
		{
			SizeBox->ClearHeightOverride();
		}
	}

	if (bHasActiveEntries)
	{
		return EActiveTimerReturnType::Continue;
	}

	TickTimer.Reset();
	return EActiveTimerReturnType::Stop;
}

bool UAnimatedWidgetList::Initialize()
{
	const bool bInitializedThisFrame = Super::Initialize();
	if (bInitializedThisFrame && WidgetTree)
	{
		WidgetTree->RootWidget = WidgetTree->ConstructWidget<UVerticalBox>(
			UVerticalBox::StaticClass(), TEXT("EntryList"));
	}

	return bInitializedThisFrame;
}

TSharedRef<SWidget> UAnimatedWidgetList::RebuildWidget()
{
	StopTickTimer();
	TSharedRef<SWidget> Widget = Super::RebuildWidget();
	for (const FEntry& Entry : Entries)
	{
		if (Entry.bAnimating)
		{
			StartTickTimer();
			break;
		}
	}

	return Widget;
}

void UAnimatedWidgetList::ReleaseSlateResources(bool bReleaseChildren)
{
	StopTickTimer();
	Super::ReleaseSlateResources(bReleaseChildren);
}
