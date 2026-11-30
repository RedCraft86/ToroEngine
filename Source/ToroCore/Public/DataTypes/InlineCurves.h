// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#pragma once

#include "Curves/RichCurve.h"
#include "Curves/CurveFloat.h"
#include "Curves/CurveVector.h"
#include "Curves/CurveLinearColor.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "InlineCurves.generated.h"

/**
 * Stores a scalar curve inline or reads it from a shared curve asset.
 * The key editing helpers act only on inline data.
 */
USTRUCT(BlueprintType)
struct TOROCORE_API FInlineFloatCurve final
{
	GENERATED_BODY()

	/** Embedded curve data and optional external asset. The asset takes precedence when assigned. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = InlineCurve)
	FRuntimeFloatCurve Curve;

	FORCEINLINE operator FRuntimeFloatCurve&()
	{
		return Curve;
	}

	FORCEINLINE operator const FRuntimeFloatCurve&() const
	{
		return Curve;
	}

	/** Returns the assigned asset, or nullptr when the curve uses inline data. */
	[[nodiscard]] FORCEINLINE const UCurveFloat* GetCurveAsset() const
	{
		return Curve.ExternalCurve;
	}

	/** Returns the active rich curve. */
	[[nodiscard]] const FRichCurve* GetRichCurve() const;

	/** Returns mutable curve data. Writing through this pointer can modify a shared asset. */
	[[nodiscard]] FRichCurve* GetRichCurve();

	/** Returns whether the curve has keys or an explicit default value. */
	[[nodiscard]] bool HasAnyData() const;

	/** Evaluates at Time and uses Default when the curve has neither keys nor an explicit default value. */
	[[nodiscard]] float GetValue(float Time, float Default = 0.0f) const;

	/** Returns the earliest and latest key times, or zero for both when there are no keys. */
	void GetTimeRange(float& Min, float& Max) const;

	/** Returns the value range. */
	void GetValueRange(float& Min, float& Max) const;

	/** Removes all inline keys. */
	void ResetCurve();

	/** Removes the inline key at Time if present. */
	void RemovePoint(float Time);

	/** Adds or updates the inline key at Time. Tangent mode applies to cubic interpolation. */
	void AddOrUpdatePoint(float Time, float Value,
		ERichCurveInterpMode Interp = RCIM_Linear,
		ERichCurveTangentMode Tangent = RCTM_Auto);
};

/**
 * Stores an XYZ curve inline or reads it from a shared curve asset.
 * The key editing helpers act only on inline data.
 */
USTRUCT(BlueprintType)
struct TOROCORE_API FInlineVectorCurve final
{
	GENERATED_BODY()

	/** Embedded curve data and optional external asset. The asset takes precedence when assigned. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = InlineCurve)
	FRuntimeVectorCurve Curve;

	FORCEINLINE operator FRuntimeVectorCurve&()
	{
		return Curve;
	}

	FORCEINLINE operator const FRuntimeVectorCurve&() const
	{
		return Curve;
	}

	/** Returns the assigned asset, or nullptr when the curve uses inline data. */
	[[nodiscard]] FORCEINLINE const UCurveVector* GetCurveAsset() const
	{
		return Curve.ExternalCurve;
	}

	/** Returns the active rich curve, indexed in X, Y, and Z order from zero. */
	[[nodiscard]] const FRichCurve* GetRichCurve(uint8 Idx) const;

	/**
	 * Returns mutable curve data in X, Y, and Z order from zero.
	 * Writing through this pointer can modify a shared asset.
	 */
	[[nodiscard]] FRichCurve* GetRichCurve(uint8 Idx);

	/** Returns whether any channel has keys or an explicit default value. */
	[[nodiscard]] bool HasAnyData() const;

	/** Evaluates at Time and uses Default for channels without keys or an explicit default value. */
	[[nodiscard]] FVector GetValue(float Time, const FVector& Default = FVector::ZeroVector) const;

	/** Returns the earliest and latest key times, or zero for both when there are no keys. */
	void GetTimeRange(float& Min, float& Max) const;

	/** Returns the value range for each channel. */
	void GetValueRange(FVector& Min, FVector& Max) const;

	/** Removes all inline keys across all channels. */
	void ResetCurve();

	/** Removes the inline key from each channel at Time if present. */
	void RemovePoint(float Time);

	/** Adds or updates the inline key in each channel at Time. Tangent mode applies to cubic interpolation. */
	void AddOrUpdatePoint(float Time, const FVector& Value,
		ERichCurveInterpMode Interp = RCIM_Linear,
		ERichCurveTangentMode Tangent = RCTM_Auto);
};

/**
 * Stores an RGBA curve inline or reads it from a shared curve asset.
 * The key editing helpers act only on inline data.
 */
USTRUCT(BlueprintType)
struct TOROCORE_API FInlineColorCurve final
{
	GENERATED_BODY()

	/** Embedded curve data and optional external asset. The asset takes precedence when assigned. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = InlineCurve)
	FRuntimeCurveLinearColor Curve;

	FORCEINLINE operator FRuntimeCurveLinearColor&()
	{
		return Curve;
	}

	FORCEINLINE operator const FRuntimeCurveLinearColor&() const
	{
		return Curve;
	}

	/** Returns the assigned asset, or nullptr when the curve uses inline data. */
	[[nodiscard]] FORCEINLINE const UCurveLinearColor* GetCurveAsset() const
	{
		return Curve.ExternalCurve;
	}

	/** Returns the active rich curve, indexed in R, G, B, and A order from zero. */
	[[nodiscard]] const FRichCurve* GetRichCurve(uint8 Idx) const;

	/**
	 * Returns mutable curve data in R, G, B, and A order from zero.
	 * Writing through this pointer can modify a shared asset.
	 */
	[[nodiscard]] FRichCurve* GetRichCurve(uint8 Idx);

	/** Returns whether any channel has keys or an explicit default value. */
	[[nodiscard]] bool HasAnyData() const;

	/** Evaluates at Time and uses Default for channels without keys or an explicit default value. */
	[[nodiscard]] FLinearColor GetValue(float Time, const FLinearColor& Default = FLinearColor::Black) const;

	/** Returns the earliest and latest key times, or zero for both when there are no keys. */
	void GetTimeRange(float& Min, float& Max) const;

	/** Returns the value range for each channel. */
	void GetValueRange(FLinearColor& Min, FLinearColor& Max) const;

	/** Removes all inline keys across all channels. */
	void ResetCurve();

	/** Removes the inline key from each channel at Time if present. */
	void RemovePoint(float Time);

	/** Adds or updates the inline key in each channel at Time. Tangent mode applies to cubic interpolation. */
	void AddOrUpdatePoint(float Time, const FLinearColor& Value,
		ERichCurveInterpMode Interp = RCIM_Linear,
		ERichCurveTangentMode Tangent = RCTM_Auto);
};

/**
 * Blueprint utilities for evaluating and editing float, vector, and color curves.
 * Edit nodes mutate the supplied inline curve and skip asset-backed curves.
 */
UCLASS(MinimalAPI, NotBlueprintable, NotBlueprintType)
class UInlineCurvesLibrary final : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/** Returns the assigned curve asset, or null when the curve uses inline data. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Float")
	static const UCurveFloat* GetFloatCurveAsset(const FInlineFloatCurve& Curve);

	/** Returns whether the curve contains any keys or explicit defaults. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Float")
	static bool FloatCurveHasAnyData(const FInlineFloatCurve& Curve);

	/** Evaluates the curve at Time with a fallback for missing data. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Float")
	static float EvaluateFloatCurve(const FInlineFloatCurve& Curve, float Time, float Default = 0.0f);

	/** Returns the earliest and latest key times, or zero for both when there are no keys. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Float")
	static void GetFloatCurveTimeRange(const FInlineFloatCurve& Curve, float& Min, float& Max);

	/** Returns the curve's value range. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Float")
	static void GetFloatCurveValueRange(const FInlineFloatCurve& Curve, float& Min, float& Max);

	/** Removes all inline keys. */
	UFUNCTION(BlueprintCallable, Category = "Inline Curve|Float")
	static void ResetFloatCurve(UPARAM(ref) FInlineFloatCurve& Curve);

	/** Removes the inline point at Time if present. */
	UFUNCTION(BlueprintCallable, Category = "Inline Curve|Float")
	static void RemoveFloatCurvePoint(UPARAM(ref) FInlineFloatCurve& Curve, float Time);

	/** Adds or updates an inline point. Tangent mode applies to cubic interpolation. */
	UFUNCTION(BlueprintCallable, Category = "Inline Curve|Float")
	static void AddOrUpdateFloatCurvePoint(UPARAM(ref) FInlineFloatCurve& Curve, float Time, float Value,
		TEnumAsByte<ERichCurveInterpMode> Interp = RCIM_Linear, TEnumAsByte<ERichCurveTangentMode> Tangent = RCTM_Auto);

	/** Returns the assigned curve asset, or null when the curve uses inline data. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Vector")
	static const UCurveVector* GetVectorCurveAsset(const FInlineVectorCurve& Curve);

	/** Returns whether the curve contains any keys or explicit defaults. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Vector")
	static bool VectorCurveHasAnyData(const FInlineVectorCurve& Curve);

	/** Evaluates the curve at Time with a fallback for missing data. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Vector")
	static FVector EvaluateVectorCurve(const FInlineVectorCurve& Curve, float Time,
		const FVector& Default = FVector::ZeroVector);

	/** Returns the earliest and latest key times, or zero for both when there are no keys. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Vector")
	static void GetVectorCurveTimeRange(const FInlineVectorCurve& Curve, float& Min, float& Max);

	/** Returns the curve's value range. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Vector")
	static void GetVectorCurveValueRange(const FInlineVectorCurve& Curve, FVector& Min, FVector& Max);

	/** Removes all inline keys. */
	UFUNCTION(BlueprintCallable, Category = "Inline Curve|Vector")
	static void ResetVectorCurve(UPARAM(ref) FInlineVectorCurve& Curve);

	/** Removes the inline point at Time if present. */
	UFUNCTION(BlueprintCallable, Category = "Inline Curve|Vector")
	static void RemoveVectorCurvePoint(UPARAM(ref) FInlineVectorCurve& Curve, float Time);

	/** Adds or updates an inline point. Tangent mode applies to cubic interpolation. */
	UFUNCTION(BlueprintCallable, Category = "Inline Curve|Vector")
	static void AddOrUpdateVectorCurvePoint(UPARAM(ref) FInlineVectorCurve& Curve, float Time, const FVector& Value,
		TEnumAsByte<ERichCurveInterpMode> Interp = RCIM_Linear, TEnumAsByte<ERichCurveTangentMode> Tangent = RCTM_Auto);

	/** Returns the assigned curve asset, or null when the curve uses inline data. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Color")
	static const UCurveLinearColor* GetColorCurveAsset(const FInlineColorCurve& Curve);

	/** Returns whether the curve contains any keys or explicit defaults. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Color")
	static bool ColorCurveHasAnyData(const FInlineColorCurve& Curve);

	/** Evaluates the curve at Time with a fallback for missing data. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Color")
	static FLinearColor EvaluateColorCurve(const FInlineColorCurve& Curve, float Time,
		const FLinearColor& Default = FLinearColor::Black);

	/** Returns the earliest and latest key times, or zero for both when there are no keys. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Color")
	static void GetColorCurveTimeRange(const FInlineColorCurve& Curve, float& Min, float& Max);

	/** Returns the curve's value range. */
	UFUNCTION(BlueprintPure, Category = "Inline Curve|Color")
	static void GetColorCurveValueRange(const FInlineColorCurve& Curve, FLinearColor& Min, FLinearColor& Max);

	/** Removes all inline keys. */
	UFUNCTION(BlueprintCallable, Category = "Inline Curve|Color")
	static void ResetColorCurve(UPARAM(ref) FInlineColorCurve& Curve);

	/** Removes the inline point at Time if present. */
	UFUNCTION(BlueprintCallable, Category = "Inline Curve|Color")
	static void RemoveColorCurvePoint(UPARAM(ref) FInlineColorCurve& Curve, float Time);

	/** Adds or updates an inline point. Tangent mode applies to cubic interpolation. */
	UFUNCTION(BlueprintCallable, Category = "Inline Curve|Color")
	static void AddOrUpdateColorCurvePoint(UPARAM(ref) FInlineColorCurve& Curve, float Time, const FLinearColor& Value,
		TEnumAsByte<ERichCurveInterpMode> Interp = RCIM_Linear, TEnumAsByte<ERichCurveTangentMode> Tangent = RCTM_Auto);
};
