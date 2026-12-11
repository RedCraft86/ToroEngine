// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "UserInterface/Bases/ToroAutoWidget.h"
#include "GameplayTagContainer.h"
#include "Layout/Margin.h"
#include "Templates/SubclassOf.h"
#include "ToroCaptionWidget.generated.h"

class UCommonTextStyle;
class UCommonBorderStyle;
class UAnimatedWidgetList;

/** Controls how a caption line is formatted. */
UENUM(BlueprintType)
enum class EToroCaptionType : uint8
{
	/** Dialogue shown as ordinary text. */
	Spoken,

	/** An internal thought shown in parentheses. */
	Thought
};

/**
 * A short spoken or thought caption with optional speaker attribution.
 */
USTRUCT(BlueprintType)
struct TOROSYSTEMS_API FToroCaptionData
{
	GENERATED_BODY()

	/** Whether the caption is spoken or thought. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Caption)
	EToroCaptionType Type = EToroCaptionType::Spoken;

	/** Optional character tag. Leave unset to omit the speaker label. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Caption, meta = (Categories = "Character"))
	FGameplayTag Speaker = FGameplayTag::EmptyTag;

	/** Caption text, with optional Toro rich-text markup. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Caption, meta = (AllowMultiline = true))
	FText Content = FText::GetEmpty();

	/** Returns whether the caption contains any non-whitespace text. */
	[[nodiscard]] bool IsValid() const;

	/** Formats the caption and resolves the speaker name or uses the tag's final segment as a name when supplied. */
	[[nodiscard]] FText CreateLine(const UObject* Context) const;
};

/**
 * Displays short gameplay captions on the HUD and removes them after their reading time expires.
 * Configure a concrete Widget Blueprint as an auto widget and bind its CaptionList.
 */
UCLASS(MinimalAPI, Abstract, Blueprintable, BlueprintType)
class UToroCaptionWidget final : public UToroAutoWidget
{
	GENERATED_BODY()

	struct FEntry final
	{
		float Lifetime = 0.0f;
		FGuid EntryId = FGuid();
		FText CaptionText = FText::GetEmpty();
	};

public:

	TOROSYSTEMS_API UToroCaptionWidget();

	/**
	 * Posts a caption to the HUD.
	 * @param ExtraTime Additional reading time in seconds.
	 * @param bExtendTime Adds half the remaining lifetime of each current caption to the new caption's lifetime.
	 * @return Whether the caption was added. Blank captions or an unavailable caption widget return false.
	 */
	UFUNCTION(BlueprintCallable, Category = Caption, meta = (WorldContext = ContextObject, AutoCreateRefTerm = "Data"))
	static TOROSYSTEMS_API bool AddCaption(const UObject* ContextObject,
		const FToroCaptionData& Data, float ExtraTime = 0.0f, bool bExtendTime = true);

	/**
	 * Clears all captions currently posted to the HUD's caption widget.
	 */
	UFUNCTION(BlueprintCallable, Category = Caption, meta = (WorldContext = ContextObject))
	static TOROSYSTEMS_API void ClearCaptions(const UObject* ContextObject);

private:

	/** Style applied to the caption text. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	TSubclassOf<UCommonTextStyle> TextStyle;

	/** Style applied to the backdrop behind each caption. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	TSubclassOf<UCommonBorderStyle> BorderStyle;

	/** Padding inside the backdrop around the caption text. */
	UPROPERTY(EditAnywhere, Category = Appearance)
	FMargin TextBorderPadding;

	UPROPERTY(Transient, meta = (BindWidget))
	TObjectPtr<UAnimatedWidgetList> CaptionList;

	TArray<FEntry> Entries;

	FGuid CreateTextEntry(const FText& Text) const;
	bool AddInternal(const FToroCaptionData& Data, float ExtraTime, bool bExtendTime);
	void ClearAllInternal();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
