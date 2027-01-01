#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatRange;
class CombatTargetPtrProxy;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T> class CombatHandlePtrProxy;
template <int T, int U> class BSUntypedPointerHandle;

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

template <class T>
class CombatFlagsT {
public:
    typedef T Type;
    CombatFlagsT(T aFlags);
    operator T();
    bool Check(T aFlags) const;
    bool CheckAll(T aFlags) const;
    T GetMasked(T aMask) const;
    T GetValue(unsigned int auiOffset, T aMask) const;
    T QFlags() const;
    void Set(T aFlags, bool abValue);
    void SetValue(unsigned int auiOffset, T aMask, T aValue);
    void Clear();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    T Flags;
};

class CombatRange {
public:
    CombatRange(const CombatRange & afMinRange, float afMaxRange);
    CombatRange(float afMinRange, const CombatRange & afMaxRange);
    CombatRange(const CombatRange & arRange, float afMinRangeOffset, float afMaxRangeOffset);
    CombatRange(float afMinRange, float afMaxRange);
    float QMinRange() const;
    float QMaxRange() const;
    float QMidRange() const;
    float QSize() const;
    void SetMinRange(float afMinRange);
    void SetMaxRange(float afMaxRange);
    void SetRanges(float afMinRange, float afMaxRange);
    void LimitRange(float afRange);
    void ExtendMinRange(float afRange);
    void ExtendMaxRange(float afRange);
    bool CheckDistance(float) const;
    bool CheckDistanceSquared(float afDistanceSquared) const;
    bool CheckInside(const CombatRange & arRange) const;
    bool CheckContains(const CombatRange & arRange) const;
    float ClampDistance(float afDistance) const;
    float CalculateRange(float afRangePercent) const;
    float CalculateRangePercent(float) const;
    float CalculateDistanceFromRange(float) const;
    float CalculateDistanceFromRangeSquared(float afDistanceSquared) const;
    float CalculateDistanceDirection(float) const;
    float CalculateDistanceSquaredDirection(float) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static CombatRange ZERO;
    static CombatRange INFINITE_RANGE;
protected:
    float fMinRange;  // 0x0
    float fMaxRange;  // 0x4
};

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T * apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject);
    CombatHandlePtrProxy(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject);
    CombatHandlePtrProxy(T * ahObject);
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    T * operator->() const;
    T & operator*() const;
    T * pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T> & arProxy);
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > arProxy);
    CombatHandlePtr();
    T * operator=(T * apObject);
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    T * operator->() const;
    T & operator*() const;
    T * QObject() const;
protected:
    NiPointer<T> spObject;
    T * pObject;
};

class CombatTargetPtrProxy : public CombatHandlePtrProxy<Actor>, public CombatHandlePtrProxy<TESObjectREFR> {
public:
    CombatTargetPtrProxy(const CombatHandlePtrProxy<Actor> & arActorProxy);
    CombatTargetPtrProxy(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arActorProxy);
    CombatTargetPtrProxy();
};

class CombatTargetPtr : public CombatHandlePtr<TESObjectREFR> {
public:
    CombatTargetPtr(const CombatTargetPtrProxy & arProxy);
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    Actor * QActor() const;
protected:
    Actor * pActor;  // 0x10
};
