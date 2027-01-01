#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "havok/behavior/behavior/modifier/footik/bsifootikraycastinterfacedb.h"

class BGSFootIkRaycastInterfaceDB;
class BSAnimationGraphManager;
class BSTArrayHeapAllocator;
class CachedRaycastData;
class TESObjectREFR;
class hkbCharacter;
class hkbSpatialQueryInterface;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class BGSFootIkRaycastInterfaceDB : public BSIFootIkRaycastInterfaceDB, public BSTSingletonSDM<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer> {
public:
    BGSFootIkRaycastInterfaceDB();
    void RegisterFootIKData(TESObjectREFR & arRefr);
    void ReleaseFootIKData(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspAnimGraphMgr);
    static void InitSDM();
    static void KillSDM();
    void ExtractFootIKGraphVar(TESObjectREFR & arRefr);
    void QueryFootIKGraphVar(TESObjectREFR & arRefr, bool & arbSync, bool & arbCastResults, bool & arbFootIKEnable);
    void ResetFootIKCastResults();
    bool GetCastResults(TESObjectREFR & arRefr, bool & arbHit) const;
private:
    virtual hkbSpatialQueryInterface * RequestImpl(const hkbCharacter * apCharacterC);
    virtual float GetPhysicsToAnimConversionImpl() const;
    BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> CharacterCastM;  // 0x10
    BSTArray<CachedRaycastData, BSTArrayHeapAllocator> CachedRaycastA;  // 0x40
};
