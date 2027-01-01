#pragma once
#include <float.h>
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

// The keys of an animated value: the items, then the time of each as a half float. The lowest bit of the pointer is set when the value
// starts at time 0 from nothing, so that the first key need not be there.
template <class T>
class BSTInterpolatorData {
    BSTInterpolatorData(const BSTInterpolatorData<T> &);

public:
    template <class Allocator>
    BSTInterpolatorData(const BSTArray<BSTTuple<float, T>, Allocator> &arDataA, const bool abZeroBased)
        : InterpolatorDataA(nullptr), uiSize(arDataA.QSize()) {
        if (uiSize) {
            InterpolatorDataA = new char[uiSize * (sizeof(T) + sizeof(unsigned short))];
            T *pItemA = GetItemDataRW();
            unsigned short *pTimeA = GetTimeDataRW();
            for (unsigned int i = 0; i < uiSize; ++i) {
                pTimeA[i] = BSUtilities::ConvertFloatToHalf(arDataA[i].First);
                pItemA[i] = arDataA[i].Second;
            }
        }
        if (abZeroBased)
            SetZeroBased();
    }

    ~BSTInterpolatorData() { delete[] QPtr(); }

    float StartTime() const { return uiSize ? BSUtilities::ConvertHalfToFloat(GetTimeData()[0]) : 0.0f; }
    float EndTime() const { return uiSize ? BSUtilities::ConvertHalfToFloat(GetTimeData()[uiSize - 1]) : 0.0f; }
    unsigned int QSize() const { return uiSize; }
    bool IsValid() const { return uiSize > (IsZeroBased() ? 0u : 1u); }
    bool IsZeroBased() const { return (reinterpret_cast<unsigned __int64>(InterpolatorDataA) & uiZeroBasedMaskSC) != 0; }
    const T &GetStart() const { return IsValid() ? GetItemData()[0] : GetZeroItem(); }
    const T &GetEnd() const { return IsValid() ? GetItemData()[uiSize - 1] : GetZeroItem(); }
    const unsigned short *GetTimeData() const { return GetTimeDataRW(); }
    const T *GetItemData() const { return GetItemDataRW(); }
    const T &GetZeroItem() const;

private:
    char *QPtr() const { return reinterpret_cast<char *>(reinterpret_cast<unsigned __int64>(InterpolatorDataA) & uiPtrMaskC); }
    unsigned short *GetTimeDataRW() const { return reinterpret_cast<unsigned short *>(GetItemDataRW() + uiSize); }
    T *GetItemDataRW() const { return reinterpret_cast<T *>(QPtr()); }

    void SetZeroBased() {
        if (!IsZeroBased())
            ++InterpolatorDataA;
    }

    BSTInterpolatorData<T> &operator=(const BSTInterpolatorData<T> &);

    static const unsigned __int64 uiZeroBasedMaskSC = 1;
    static const unsigned __int64 uiPtrMaskC = ~1ull;

    char *InterpolatorDataA;
    unsigned int uiSize;
};

template <>
inline const NiPoint3 &BSTInterpolatorData<NiPoint3>::GetZeroItem() const { return NiPoint3::ZERO; }

template <>
inline const NiQuaternion &BSTInterpolatorData<NiQuaternion>::GetZeroItem() const { return NiQuaternion::IDENTITY; }

template <class T>
class DefaultPlusAndMultiplyCalculationPolicy {
public:
    DefaultPlusAndMultiplyCalculationPolicy() {}
    ~DefaultPlusAndMultiplyCalculationPolicy() {}

    void operator()(const T &arStart, const T &arEnd, float afPercent, T &arOut) const {
        arOut = arStart;
        arOut *= 1.0f - afPercent;
        arOut += arEnd * afPercent;
    }

private:
    DefaultPlusAndMultiplyCalculationPolicy(const DefaultPlusAndMultiplyCalculationPolicy<T> &);
    DefaultPlusAndMultiplyCalculationPolicy<T> &operator=(const DefaultPlusAndMultiplyCalculationPolicy<T> &);
};

// The value at a time. It stays what it was when there is nothing to interpolate.
template <class T, class CalculationPolicy>
void BSLinearInterpolate(const BSTInterpolatorData<T> &arData, float afTime, T &arOut, const CalculationPolicy &arPolicy) {
    if (!arData.IsValid())
        return;

    const unsigned short *pTimeA = arData.GetTimeData();
    const bool bZeroBased = arData.IsZeroBased();
    const float fStart = bZeroBased ? 0.0f : arData.StartTime();
    const float fEnd = arData.EndTime();
    if (afTime > fEnd)
        afTime = fEnd;
    else if (afTime < fStart)
        afTime = fStart;

    bool bFound = false;
    float fNext = 0.0f;
    unsigned int i = 0;
    while (!bFound && i < arData.QSize()) {
        fNext = BSUtilities::ConvertHalfToFloat(pTimeA[i]);
        bFound = fNext >= afTime;
        ++i;
    }

    if (bFound) {
        --i;
        if (i == 0 && !bZeroBased) {
            arOut = arData.GetStart();
        } else {
            const float fPrevious = i ? BSUtilities::ConvertHalfToFloat(pTimeA[i - 1]) : 0.0f;
            const float fLength = fNext - fPrevious;
            const float fPercent = fLength > FLT_EPSILON ? (afTime - fPrevious) / fLength : 1.0f;
            const T *pItemA = arData.GetItemData();
            arPolicy(i ? pItemA[i - 1] : arData.GetZeroItem(), pItemA[i], fPercent, arOut);
        }
    } else {
        arOut = arData.GetEnd();
    }
}

#ifdef BETAVERSION
template <class T>
struct InterpolatorComparisonFunctor {
    int operator()(const BSTTuple<float, T> &aP0, const BSTTuple<float, T> &aP1) const;
};
#endif
