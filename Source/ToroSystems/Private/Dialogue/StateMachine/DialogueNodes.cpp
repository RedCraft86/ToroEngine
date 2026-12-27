// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "Dialogue/StateMachine/DialogueNodes.h"
#include "Dialogue/StateMachine/DialogueGraph.h"
#include "Dialogue/DialogueSubsystem.h"
#include "DataAssets/ToroDatabaseSubsystem.h"
#include "Character/ToroCharacterDatabase.h"
#include "Character/ToroCharacterTags.h"
#include "SMTransitionInstance.h"
#if WITH_EDITOR
#include "UserInterface/Styles/ToroRichTextDecorator.h"
#include "UserInterface/Styles/ToroTextStyles.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/DataTable.h"
#endif

UDialogueNodeBase::UDialogueNodeBase()
{
#if WITH_EDITOR
	Line.RichTextInfo.RichTextDecoratorClasses = { UToroRichTextDecorator::StaticClass() };

	static const ConstructorHelpers::FObjectFinder<UDataTable> RichTextStyles(
		TEXT("/ToroEngine/Widgets/Styles/DT_ToroRichTextStyles.DT_ToroRichTextStyles"));
	Line.RichTextInfo.RichTextStyleSet = RichTextStyles.Object;

	if (const UToroTextStyleBody* TextStyle = GetDefault<UToroTextStyleBody>())
	{
		TextStyle->ToTextBlockStyle(Line.WidgetInfo.DefaultTextStyle);
	}
#endif

#if WITH_EDITORONLY_DATA
	bHideFromDropDownIfRulesFail = true;
	bHideFromContextMenuIfRulesFail = true;
	ConnectionRules.AllowedInStateMachines.Emplace_GetRef(UDialogueRoot::StaticClass()).bIncludeChildren = false;
	ConnectionRules.AllowedInboundStates.Emplace_GetRef(USMEntryStateInstance::StaticClass()).bIncludeChildren = false;
	ConnectionRules.AllowedInboundStates.Emplace_GetRef(StaticClass()).bIncludeChildren = true;
	ConnectionRules.AllowedOutboundStates.Emplace_GetRef(StaticClass()).bIncludeChildren = true;
#endif
}

FText UDialogueNodeBase::GetSpeakerName() const
{
	if (!ToroCharacterTags::IsValid(Speaker))
	{
		return INVTEXT("<Missing Speaker>");
	}

	if (UToroDatabaseSubsystem* Database = UToroDatabaseSubsystem::Get(GetContext()))
	{
		if (const FToroCharacterEntry* CharInfo = Database->GetData<FToroCharacterEntry>(Speaker))
		{
			return CharInfo->DisplayName;
		}
	}

	return FText::FromString(FName::NameToDisplayString(Speaker.GetTagLeafName().ToString(), false));
}

FText UDialogueNodeBase::GetLineText() const
{
	return Line.Result.IsEmptyOrWhitespace() ? INVTEXT("<Missing Line>") : Line.Result;
}

void UDialogueNodeBase::OnStateBegin_Implementation()
{
	Super::OnStateBegin_Implementation();
	Actions.Trigger(GetContext());

	if (UDialogueSubsystem* Dialogue = Cast<UDialogueSubsystem>(GetContext()))
	{
		Dialogue->PresentNode(this);
	}
}

void UDialogueNodeBase::OnStateUpdate_Implementation(float DeltaSeconds)
{
	Super::OnStateUpdate_Implementation(DeltaSeconds);
	Actions.Tick(DeltaSeconds);
}

void UDialogueNodeBase::OnStateInitialized_Implementation()
{
	Super::OnStateInitialized_Implementation();

	UWorld* World = GetWorld();
	checkf(IsValid(World), TEXT("A world is required to initialize state actions."))
	Actions.Initialize(*World);
}

#if WITH_EDITOR
void UDialogueNodeBase::OnPreCompileValidate_Implementation(USMCompilerLog* CompilerLog) const
{
	Super::OnPreCompileValidate_Implementation(CompilerLog);

	TArray<USMTransitionInstance*> Outgoing;
	GetOutgoingTransitions(Outgoing, false);

	int32 LineCount = 0;
	int32 ChoiceCount = 0;
	for (const USMTransitionInstance* Transition : Outgoing)
	{
		const USMStateInstance_Base* Destination = Transition->GetNextStateInstance();
		if (Destination && Destination->IsA<UDialogueLineNode>())
		{
			LineCount++;
		}
		else if (Destination && Destination->IsA<UDialogueChoiceNode>())
		{
			ChoiceCount++;
		}
		else
		{
			CompilerLog->Log(ESMCompilerLogType::Error,
				TEXT("Dialogue transitions must lead to a Dialogue Line or Dialogue Choice node.")
			);
			return;
		}
	}

	if (LineCount > 1 || (LineCount == 1 && ChoiceCount > 0))
	{
		CompilerLog->Log(ESMCompilerLogType::Error,
			TEXT("A dialogue node can have one outgoing Dialogue Line or any number of outgoing Dialogue Choices. ")
			TEXT("Remove the extra Line or mixed connections.")
		);
	}
}
#endif

UDialogueLineNode::UDialogueLineNode()
{
#if WITH_EDITORONLY_DATA
	bUseCustomColors = true;
	NodeColor = FLinearColor(0.12f, 0.55f, 0.22f);
	NodeEndStateColor = NodeColor;
#endif
}

UDialogueChoiceNode::UDialogueChoiceNode()
{
	Speaker = ToroCharacterTags::Player.GetTag();

#if WITH_EDITORONLY_DATA
	bUseCustomColors = true;
	NodeColor = FLinearColor(0.12f, 0.38f, 0.78f);
	NodeEndStateColor = NodeColor;
#endif
}

#if WITH_EDITOR
void UDialogueChoiceNode::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	if (AutoShortText != 0)
	{
		const FString LineStr = GetLineText().ToString().TrimStartAndEnd();
		if (LineStr.IsEmpty())
		{
			ShortText = INVTEXT("<Missing Line>");
			return;
		}

		FString ShortStr = LineStr.Mid(0, FMath::Min(LineStr.Len(), static_cast<int32>(AutoShortText)));
		if (LineStr.Len() > AutoShortText)
		{
			while (ShortStr.RemoveFromEnd(TEXT("."))) {}
			ShortStr.Append(TEXT("..."));
		}

		ShortText = FText::FromString(ShortStr);
	}
}
#endif
