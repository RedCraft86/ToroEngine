// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

#include "DataTypes/InlineCurves.h"

namespace
{
	constexpr uint8 NumCurves_Vector = 3;
	constexpr uint8 NumCurves_Color = 4;
}

const FRichCurve* FInlineFloatCurve::GetRichCurve() const
{
	return Curve.GetRichCurveConst();
}

FRichCurve* FInlineFloatCurve::GetRichCurve()
{
	return Curve.GetRichCurve();
}

bool FInlineFloatCurve::HasAnyData() const
{
	return GetRichCurve()->HasAnyData();
}

float FInlineFloatCurve::GetValue(float Time, float Default) const
{
	return GetRichCurve()->Eval(Time, Default);
}

void FInlineFloatCurve::GetTimeRange(float& Min, float& Max) const
{
	GetRichCurve()->GetTimeRange(Min, Max);
}

void FInlineFloatCurve::GetValueRange(float& Min, float& Max) const
{
	GetRichCurve()->GetValueRange(Min, Max);
}

void FInlineFloatCurve::ResetCurve()
{
	if (!GetCurveAsset())
	{
		GetRichCurve()->Reset();
	}
}

void FInlineFloatCurve::RemovePoint(float Time)
{
	if (!GetCurveAsset())
	{
		FRichCurve* CurvePtr = GetRichCurve();
		if (const FKeyHandle Point = CurvePtr->FindKey(Time))
		{
			CurvePtr->DeleteKey(Point);
		}
	}
}

void FInlineFloatCurve::AddOrUpdatePoint(float Time, float Value,
	ERichCurveInterpMode Interp, ERichCurveTangentMode Tangent)
{
	if (!GetCurveAsset())
	{
		FRichCurve* CurvePtr = GetRichCurve();
		if (const FKeyHandle Point = CurvePtr->UpdateOrAddKey(Time, Value))
		{
			CurvePtr->SetKeyInterpMode(Point, Interp);
			CurvePtr->SetKeyTangentMode(Point, Tangent);
		}
	}
}

#define CHECK_VECTOR_INDEX(Value) \
	checkf(Value < NumCurves_Vector, TEXT("Vector curves only accepts indices [0..2]. %d is invalid."), Value)

const FRichCurve* FInlineVectorCurve::GetRichCurve(uint8 Idx) const
{
	CHECK_VECTOR_INDEX(Idx);
	return Curve.GetRichCurveConst(Idx);
}

FRichCurve* FInlineVectorCurve::GetRichCurve(uint8 Idx)
{
	CHECK_VECTOR_INDEX(Idx);
	return Curve.GetRichCurve(Idx);
}

bool FInlineVectorCurve::HasAnyData() const
{
	for (uint8 i = 0; i < NumCurves_Vector; i++)
	{
		if (GetRichCurve(i)->HasAnyData())
		{
			return true;
		}
	}

	return false;
}

FVector FInlineVectorCurve::GetValue(float Time, const FVector& Default) const
{
	FVector Result = Default;
	for (uint8 i = 0; i < NumCurves_Vector; i++)
	{
		Result.Component(i) = GetRichCurve(i)->Eval(Time, Default.Component(i));
	}

	return Result;
}

void FInlineVectorCurve::GetTimeRange(float& Min, float& Max) const
{
	Min = Max = 0.0f;
	bool bHasKeys = false;
	for (uint8 i = 0; i < NumCurves_Vector; i++)
	{
		const FRichCurve* CurvePtr = GetRichCurve(i);
		if (CurvePtr->GetNumKeys() > 0)
		{
			float CurveMin, CurveMax;
			CurvePtr->GetTimeRange(CurveMin, CurveMax);

			if (bHasKeys)
			{
				Min = FMath::Min(Min, CurveMin);
				Max = FMath::Max(Max, CurveMax);
			}
			else
			{
				Min = CurveMin;
				Max = CurveMax;
			}

			bHasKeys = true;
		}
	}
}

void FInlineVectorCurve::GetValueRange(FVector& Min, FVector& Max) const
{
	for (uint8 i = 0; i < NumCurves_Vector; i++)
	{
		float CurveMin, CurveMax;
		GetRichCurve(i)->GetValueRange(CurveMin, CurveMax);
		Min.Component(i) = CurveMin;
		Max.Component(i) = CurveMax;
	}
}

void FInlineVectorCurve::ResetCurve()
{
	if (!GetCurveAsset())
	{
		for (uint8 i = 0; i < NumCurves_Vector; i++)
		{
			GetRichCurve(i)->Reset();
		}
	}
}

void FInlineVectorCurve::RemovePoint(float Time)
{
	if (!GetCurveAsset())
	{
		for (uint8 i = 0; i < NumCurves_Vector; i++)
		{
			FRichCurve* CurvePtr = GetRichCurve(i);
			if (const FKeyHandle Point = CurvePtr->FindKey(Time))
			{
				CurvePtr->DeleteKey(Point);
			}
		}
	}
}

void FInlineVectorCurve::AddOrUpdatePoint(float Time, const FVector& Value,
	ERichCurveInterpMode Interp, ERichCurveTangentMode Tangent)
{
	if (!GetCurveAsset())
	{
		for (uint8 i = 0; i < NumCurves_Vector; i++)
		{
			FRichCurve* CurvePtr = GetRichCurve(i);
			if (const FKeyHandle Point = CurvePtr->UpdateOrAddKey(Time, Value.Component(i)))
			{
				CurvePtr->SetKeyInterpMode(Point, Interp);
				CurvePtr->SetKeyTangentMode(Point, Tangent);
			}
		}
	}
}

#undef CHECK_VECTOR_INDEX

#define CHECK_COLOR_INDEX(Value) \
	checkf(Value < NumCurves_Color, TEXT("Color curves only accepts indices [0..3]. %d is invalid."), Value)

const FRichCurve* FInlineColorCurve::GetRichCurve(uint8 Idx) const
{
	CHECK_COLOR_INDEX(Idx);
	return Curve.ExternalCurve ? &Curve.ExternalCurve->FloatCurves[Idx] : &Curve.ColorCurves[Idx];
}

FRichCurve* FInlineColorCurve::GetRichCurve(uint8 Idx)
{
	CHECK_COLOR_INDEX(Idx);
	return Curve.ExternalCurve ? &Curve.ExternalCurve->FloatCurves[Idx] : &Curve.ColorCurves[Idx];
}

bool FInlineColorCurve::HasAnyData() const
{
	for (uint8 i = 0; i < NumCurves_Color; i++)
	{
		if (GetRichCurve(i)->HasAnyData())
		{
			return true;
		}
	}

	return false;
}

FLinearColor FInlineColorCurve::GetValue(float Time, const FLinearColor& Default) const
{
	FLinearColor Result = Default;
	for (uint8 i = 0; i < NumCurves_Color; i++)
	{
		Result.Component(i) = GetRichCurve(i)->Eval(Time, Default.Component(i));
	}

	return Result;
}

void FInlineColorCurve::GetTimeRange(float& Min, float& Max) const
{
	Min = Max = 0.0f;
	bool bHasKeys = false;
	for (uint8 i = 0; i < NumCurves_Color; i++)
	{
		const FRichCurve* CurvePtr = GetRichCurve(i);
		if (CurvePtr->GetNumKeys() > 0)
		{
			float CurveMin, CurveMax;
			CurvePtr->GetTimeRange(CurveMin, CurveMax);

			if (bHasKeys)
			{
				Min = FMath::Min(Min, CurveMin);
				Max = FMath::Max(Max, CurveMax);
			}
			else
			{
				Min = CurveMin;
				Max = CurveMax;
			}

			bHasKeys = true;
		}
	}
}

void FInlineColorCurve::GetValueRange(FLinearColor& Min, FLinearColor& Max) const
{
	for (uint8 i = 0; i < NumCurves_Color; i++)
	{
		float CurveMin, CurveMax;
		GetRichCurve(i)->GetValueRange(CurveMin, CurveMax);
		Min.Component(i) = CurveMin;
		Max.Component(i) = CurveMax;
	}
}

void FInlineColorCurve::ResetCurve()
{
	if (!GetCurveAsset())
	{
		for (uint8 i = 0; i < NumCurves_Color; i++)
		{
			GetRichCurve(i)->Reset();
		}
	}
}

void FInlineColorCurve::RemovePoint(float Time)
{
	if (!GetCurveAsset())
	{
		for (uint8 i = 0; i < NumCurves_Color; i++)
		{
			FRichCurve* CurvePtr = GetRichCurve(i);
			if (const FKeyHandle Point = CurvePtr->FindKey(Time))
			{
				CurvePtr->DeleteKey(Point);
			}
		}
	}
}

void FInlineColorCurve::AddOrUpdatePoint(float Time, const FLinearColor& Value,
	ERichCurveInterpMode Interp, ERichCurveTangentMode Tangent)
{
	if (!GetCurveAsset())
	{
		for (uint8 i = 0; i < NumCurves_Color; i++)
		{
			FRichCurve* CurvePtr = GetRichCurve(i);
			if (const FKeyHandle Point = CurvePtr->UpdateOrAddKey(Time, Value.Component(i)))
			{
				CurvePtr->SetKeyInterpMode(Point, Interp);
				CurvePtr->SetKeyTangentMode(Point, Tangent);
			}
		}
	}
}

#undef CHECK_COLOR_INDEX

const UCurveFloat* UInlineCurvesLibrary::GetFloatCurveAsset(const FInlineFloatCurve& Curve)
{
	return Curve.GetCurveAsset();
}

bool UInlineCurvesLibrary::FloatCurveHasAnyData(const FInlineFloatCurve& Curve)
{
	return Curve.HasAnyData();
}

float UInlineCurvesLibrary::EvaluateFloatCurve(const FInlineFloatCurve& Curve, float Time, float Default)
{
	return Curve.GetValue(Time, Default);
}

void UInlineCurvesLibrary::GetFloatCurveTimeRange(const FInlineFloatCurve& Curve, float& Min, float& Max)
{
	Curve.GetTimeRange(Min, Max);
}

void UInlineCurvesLibrary::GetFloatCurveValueRange(const FInlineFloatCurve& Curve, float& Min, float& Max)
{
	Curve.GetValueRange(Min, Max);
}

void UInlineCurvesLibrary::ResetFloatCurve(FInlineFloatCurve& Curve)
{
	Curve.ResetCurve();
}

void UInlineCurvesLibrary::RemoveFloatCurvePoint(FInlineFloatCurve& Curve, float Time)
{
	Curve.RemovePoint(Time);
}

void UInlineCurvesLibrary::AddOrUpdateFloatCurvePoint(FInlineFloatCurve& Curve, float Time, float Value,
	TEnumAsByte<ERichCurveInterpMode> Interp, TEnumAsByte<ERichCurveTangentMode> Tangent)
{
	Curve.AddOrUpdatePoint(Time, Value, Interp, Tangent);
}

const UCurveVector* UInlineCurvesLibrary::GetVectorCurveAsset(const FInlineVectorCurve& Curve)
{
	return Curve.GetCurveAsset();
}

bool UInlineCurvesLibrary::VectorCurveHasAnyData(const FInlineVectorCurve& Curve)
{
	return Curve.HasAnyData();
}

FVector UInlineCurvesLibrary::EvaluateVectorCurve(const FInlineVectorCurve& Curve,
	float Time, const FVector& Default)
{
	return Curve.GetValue(Time, Default);
}

void UInlineCurvesLibrary::GetVectorCurveTimeRange(const FInlineVectorCurve& Curve, float& Min, float& Max)
{
	Curve.GetTimeRange(Min, Max);
}

void UInlineCurvesLibrary::GetVectorCurveValueRange(const FInlineVectorCurve& Curve, FVector& Min, FVector& Max)
{
	Curve.GetValueRange(Min, Max);
}

void UInlineCurvesLibrary::ResetVectorCurve(FInlineVectorCurve& Curve)
{
	Curve.ResetCurve();
}

void UInlineCurvesLibrary::RemoveVectorCurvePoint(FInlineVectorCurve& Curve, float Time)
{
	Curve.RemovePoint(Time);
}

void UInlineCurvesLibrary::AddOrUpdateVectorCurvePoint(FInlineVectorCurve& Curve, float Time, const FVector& Value,
	TEnumAsByte<ERichCurveInterpMode> Interp, TEnumAsByte<ERichCurveTangentMode> Tangent)
{
	Curve.AddOrUpdatePoint(Time, Value, Interp, Tangent);
}

const UCurveLinearColor* UInlineCurvesLibrary::GetColorCurveAsset(const FInlineColorCurve& Curve)
{
	return Curve.GetCurveAsset();
}

bool UInlineCurvesLibrary::ColorCurveHasAnyData(const FInlineColorCurve& Curve)
{
	return Curve.HasAnyData();
}

FLinearColor UInlineCurvesLibrary::EvaluateColorCurve(const FInlineColorCurve& Curve,
	float Time, const FLinearColor& Default)
{
	return Curve.GetValue(Time, Default);
}

void UInlineCurvesLibrary::GetColorCurveTimeRange(const FInlineColorCurve& Curve, float& Min, float& Max)
{
	Curve.GetTimeRange(Min, Max);
}

void UInlineCurvesLibrary::GetColorCurveValueRange(const FInlineColorCurve& Curve, FLinearColor& Min, FLinearColor& Max)
{
	Curve.GetValueRange(Min, Max);
}

void UInlineCurvesLibrary::ResetColorCurve(FInlineColorCurve& Curve)
{
	Curve.ResetCurve();
}

void UInlineCurvesLibrary::RemoveColorCurvePoint(FInlineColorCurve& Curve, float Time)
{
	Curve.RemovePoint(Time);
}

void UInlineCurvesLibrary::AddOrUpdateColorCurvePoint(FInlineColorCurve& Curve, float Time, const FLinearColor& Value,
	TEnumAsByte<ERichCurveInterpMode> Interp, TEnumAsByte<ERichCurveTangentMode> Tangent)
{
	Curve.AddOrUpdatePoint(Time, Value, Interp, Tangent);
}
