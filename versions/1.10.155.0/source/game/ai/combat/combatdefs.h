#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremath.h"
#include "bsmain/bspointerhandle.h"
#include "shared/misc/handlemanager.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\CombatDefs.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatRange;
class CombatTargetPtrProxy;
class TESObjectREFR;
template <class T> class CombatHandlePtrProxy;

namespace CheckLocation {

enum CHECK_LOCATION {
    THREATS = 1,
    LOF,
    ALLY_LOF = 4,
    AIM = 8,
    RANGE = 16,
    CLUSTER = 32,
};

}  // namespace CheckLocation

namespace CheckStraightPath {

enum CHECK_STRAIGHT_PATH {
    REVERSE = -2147483648,
};

}  // namespace CheckStraightPath

// A set of flags of type T.
template <class T>
class CombatFlagsT {
public:
    typedef T Type;

    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() { return Flags; }

    bool Check(T aFlags) const { return (Flags & aFlags) != 0; }
    bool CheckAll(T aFlags) const { return (Flags & aFlags) == aFlags; }
    T GetMasked(T aMask) const { return Flags & aMask; }
    T GetValue(unsigned int auiOffset, T aMask) const { return (Flags >> auiOffset) & aMask; }
    T QFlags() const { return Flags; }
    void Set(T aFlags, bool abValue) {
        if (abValue)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }

    void SetValue(unsigned int auiOffset, T aMask, T aValue) {
        BSASSERT(45, (aMask & aValue) == aValue, "Invalid value being set on CombatFlags");
        Flags = (Flags & ~(aMask << auiOffset)) | (aValue << auiOffset);
    }
    void Clear() { Flags = 0; }

    // The flag of another set that stands for a flag of this one, when that is set.
    template <class U> U ConvertFlag(T aFlags, U aConvertedFlags) const { return CheckAll(aFlags) ? aConvertedFlags : static_cast<U>(0); }

    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

protected:
    T Flags;
};

class CombatRange {
public:
    CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {
        BSASSERT(96, fMinRange <= fMaxRange, "Creating invalid CombatRange: %.2f / %.2f", fMinRange, fMaxRange);
    }
    CombatRange(const CombatRange &arRange, float afMinRangeOffset, float afMaxRangeOffset)
        : fMinRange(arRange.fMinRange + afMinRangeOffset), fMaxRange(arRange.fMaxRange + afMaxRangeOffset) {
        BSASSERT(97, fMinRange <= fMaxRange, "Creating invalid CombatRange: %.2f / %.2f", fMinRange, fMaxRange);
    }
    CombatRange(float afMinRange, const CombatRange &arRange)
        : fMinRange(BSMAX(arRange.QMinRange(), afMinRange)), fMaxRange(BSMAX(arRange.QMaxRange(), afMinRange)) {
        BSASSERT(98, fMinRange <= fMaxRange, "Creating invalid CombatRange: %.2f / %.2f", fMinRange, fMaxRange);
    }
    CombatRange(const CombatRange &arRange, float afMaxRange);

    float QMinRange() const { return fMinRange; }
    float QMaxRange() const { return fMaxRange; }
    float QMidRange() const { return (fMinRange + fMaxRange) * 0.5f; }
    float QSize() const { return fMaxRange - fMinRange; }

    void SetMinRange(float afMinRange) {
        BSASSERT(106, afMinRange <= fMaxRange, "Setting invalid min CombatRange to %.2f when the max is %.2f", afMinRange, fMaxRange);
        fMinRange = afMinRange;
    }
    void SetMaxRange(float afMaxRange) {
        BSASSERT(107, fMinRange <= afMaxRange, "Setting invalid max CombatRange to %.2f when the min is %.2f", afMaxRange, fMinRange);
        fMaxRange = afMaxRange;
    }
    void SetRanges(float afMinRange, float afMaxRange) {
        BSASSERT(108, afMinRange <= afMaxRange, "Setting invalid CombatRange: %.2f / %.2f", afMinRange, afMaxRange);
        fMinRange = afMinRange;
        fMaxRange = afMaxRange;
    }

    void LimitRange(float afRange) {
        fMaxRange = BSMIN(fMaxRange, afRange);
        fMinRange = BSMIN(fMinRange, fMaxRange);
    }

    void ExtendMinRange(float afRange) { fMinRange = BSMIN(fMinRange, afRange); }
    void ExtendMaxRange(float afRange) { fMaxRange = BSMAX(fMaxRange, afRange); }

    bool CheckDistance(float afDistance) const;
    bool CheckDistanceSquared(float afDistanceSquared) const {
        return afDistanceSquared >= fMinRange * fMinRange && afDistanceSquared <= fMaxRange * fMaxRange;
    }

    bool CheckInside(const CombatRange &arRange) const { return fMinRange >= arRange.fMinRange && fMaxRange <= arRange.fMaxRange; }
    bool CheckContains(const CombatRange &arRange) const { return fMinRange <= arRange.fMinRange && fMaxRange >= arRange.fMaxRange; }
    float ClampDistance(float afDistance) const { return BSLimit(afDistance, fMinRange, fMaxRange); }
    float CalculateRange(float afRangePercent) const { return QSize() * afRangePercent + fMinRange; }
    float CalculateRangePercent(float afRange) const;
    float CalculateDistanceFromRange(float afDistance) const;
    float CalculateDistanceFromRangeSquared(float afDistanceSquared) const {
        if (afDistanceSquared < fMinRange * fMinRange)
            return fMinRange - BSSqrt(afDistanceSquared);
        if (afDistanceSquared > fMaxRange * fMaxRange)
            return BSSqrt(afDistanceSquared) - fMaxRange;
        return 0.0f;
    }

    float CalculateDistanceDirection(float afDistance) const;
    float CalculateDistanceSquaredDirection(float afDistanceSquared) const;

    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

    static CombatRange ZERO;
    static CombatRange INFINITE_RANGE;

protected:
    float fMinRange;
    float fMaxRange;
};

// How a function takes or returns an object that the caller may have as a pointer or as a handle.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T *apObject) : pObject(apObject) {}
    CombatHandlePtrProxy(BSPointerHandle<T> ahObject) : pObject(0), hObject(ahObject) {}
    CombatHandlePtrProxy(T *apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle<>::hNull : ahObject) {}

    operator T *() const;
    operator T &() const;
    T *operator->() const;
    T &operator*() const;

    T *pObject;
    BSPointerHandle<T> hObject;
};

// Holds the object of a proxy. It has a reference only if the object came from a handle.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr() : pObject(0) {}
    CombatHandlePtr(BSPointerHandle<T> ahObject);
    CombatHandlePtr(const CombatHandlePtrProxy<T> &arProxy);

    T *operator=(T *apObject) {
        pObject = apObject;
        spObject = apObject;
        return pObject;
    }

    operator T *() const { return pObject; }
    operator T &() const { return *pObject; }
    T *operator->() const { return pObject; }
    T &operator*() const { return *pObject; }
    T *QObject() const { return pObject; }

protected:
    NiPointer<T> spObject;
    T *pObject;
};

template <class T>
inline CombatHandlePtr<T>::CombatHandlePtr(BSPointerHandle<T> ahObject) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, spObject);
    pObject = spObject;
}

template <class T>
inline CombatHandlePtr<T>::CombatHandlePtr(const CombatHandlePtrProxy<T> &arProxy) {
    if (arProxy.hObject) {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
        pObject = spObject;
    } else {
        pObject = arProxy.pObject;
    }
}

template <class T>
inline CombatHandlePtrProxy<T>::operator T *() const {
    return CombatHandlePtr<T>(*this);
}

template <class T>
inline CombatHandlePtrProxy<T>::operator T &() const {
    return CombatHandlePtr<T>(*this);
}

template <class T>
inline T *CombatHandlePtrProxy<T>::operator->() const {
    return CombatHandlePtr<T>(*this);
}

template <class T>
inline T &CombatHandlePtrProxy<T>::operator*() const {
    return CombatHandlePtr<T>(*this);
}

class CombatTargetPtrProxy : public CombatHandlePtrProxy<Actor>, public CombatHandlePtrProxy<TESObjectREFR> {
public:
    CombatTargetPtrProxy() : CombatHandlePtrProxy<Actor>(static_cast<Actor *>(0)), CombatHandlePtrProxy<TESObjectREFR>(static_cast<TESObjectREFR *>(0)) {}
    CombatTargetPtrProxy(BSPointerHandle<TESObjectREFR> ahObject)
        : CombatHandlePtrProxy<Actor>(static_cast<Actor *>(0)), CombatHandlePtrProxy<TESObjectREFR>(ahObject) {}
    CombatTargetPtrProxy(const CombatHandlePtrProxy<Actor> &arActorProxy)
        : CombatHandlePtrProxy<Actor>(arActorProxy), CombatHandlePtrProxy<TESObjectREFR>(static_cast<TESObjectREFR *>(0)) {}
};

// A target, which is a reference and may be an actor.
class CombatTargetPtr : public CombatHandlePtr<TESObjectREFR> {
public:
    CombatTargetPtr(const CombatTargetPtrProxy &arProxy);

    operator Actor *() const { return pActor; }
    operator Actor &() const { return *pActor; }
    operator bool() const { return pObject != 0; }
    Actor *QActor() const { return pActor; }

protected:
    Actor *pActor;
};
