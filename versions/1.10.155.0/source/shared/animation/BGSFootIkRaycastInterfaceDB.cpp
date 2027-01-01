#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "shared/animation/bgsfootikraycastinterfacedb.h"
#include "shared/animation/bgsfootikraycastinterfacedb.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bsmain/xinisetting.h"
#endif

namespace {

BSFixedString IsSyncedNameSC("bIsSynced");
BSFixedString FootIKEnabledNameSC("FootIKEnable");
BSFixedString LegCastResultsSC("bLegCastResults");
BSSpinLock CachedCharacterMapLockS;

#ifdef BETAVERSION
SettingT<INISettingCollection> bDisplayFootIKDebug("bDisplayFootIKDebug:Animation", false);
#endif

}  // namespace

void *CachedRaycastData::operator new(unsigned __int64 aiValue, void *apBuffer) {
    return apBuffer;
}

#ifdef BETAVERSION
void CachedRaycastData::operator delete(void *apBuffer, void *apBuffer2) {}
#endif

CachedRaycastData::CachedRaycastData() : hRefr(BSUntypedPointerHandle<21, 5>::hNull), pWorld(0), uiGroup(0), bUseWorldRaycast(true),
                                     bFree(true), bGraphSynced(false), bGraphCastResults(false), bGraphFootIKEnable(false) {}

bool CachedRaycastData::QFree() const {
    return bFree;
}

bool CachedRaycastData::QGraphCastResults() const {
    return bGraphCastResults;
}

void CachedRaycastData::SetGraphCastResults(bool abResults) {
    bGraphCastResults = abResults;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CachedRaycastData::QRefr() const {
    return hRefr;
}

void CachedRaycastData::getNearbyRigidBodies(const hkVector4f &arVector4f, float afValue, unsigned int auiValue,
                                             hkArray<hkReferencedObject *, hkContainerHeapAllocator> &arArray) const {}

void CachedRaycastData::lock() {}

void CachedRaycastData::unlock() {}

namespace {

RegisterFootIKDataFunctor::RegisterFootIKDataFunctor(BSTHashMap<const hkbCharacter *,
                                                     BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>,
                                                     BSTDefaultScatterTable> &arCharacterCastM, TESObjectREFR &arRefr) :
                                                     rCharacterCastM(arCharacterCastM), rRefr(arRefr) {}

ReleaseFootIKDataFunctor::ReleaseFootIKDataFunctor(BSTHashMap<const hkbCharacter *,
                                                   BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>,
                                                   BSTDefaultScatterTable> &arCharacterCastM,
                                                   BSTArray<CachedRaycastData, BSTArrayHeapAllocator> &arCachedRaycastA) :
                                                   rCharacterCastM(arCharacterCastM), rCachedRaycastA(arCachedRaycastA) {}

}  // namespace

void CachedRaycastData::MarkFree(bool abFree) {
    bFree = abFree;
    bUseWorldRaycast = true;
    hRefr = BSUntypedPointerHandle<21, 5>::hNull;
    pWorld = 0;
    uiGroup = 0;
}

void CachedRaycastData::Clear() {
    bUseWorldRaycast = true;
    hRefr = BSUntypedPointerHandle<21, 5>::hNull;
    pWorld = 0;
    uiGroup = 0;
}

hkBool CachedRaycastData::castRay(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, unsigned int auiValue, float &arValue,
                                  hkVector4f &arVector4f3) {
    return castRay(arVector4f, arVector4f2, arValue, arVector4f3);
}

bool CachedRaycastData::ShouldUseWorldCast() {
    return bUseWorldRaycast;
}

void CachedRaycastData::SetGraphData(bool abSynced, bool abCastResults, bool abFootIKEnable) {
    bGraphSynced = abSynced;
    bGraphCastResults = abCastResults;
    bGraphFootIKEnable = abFootIKEnable;
}

void CachedRaycastData::GetGraphData(bool &arbSync, bool &arbCastResults, bool &arbFootIKEnable) const {
    arbSync = bGraphSynced;
    arbCastResults = bGraphCastResults;
    arbFootIKEnable = bGraphFootIKEnable;
}

float BGSFootIkRaycastInterfaceDB::GetPhysicsToAnimConversionImpl() const {
    return 1.0f;
}

namespace {

ExtractFootIKGraphVarFunctor::ExtractFootIKGraphVarFunctor(BSTHashMap<const hkbCharacter *,
                                                           BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>,
                                                           BSTDefaultScatterTable> &arCharacterCastM,
                                                           BSTArray<CachedRaycastData, BSTArrayHeapAllocator> &arCachedRaycastA,
                                                           TESObjectREFR &arRefr) : rCharacterCastM(arCharacterCastM),
                                                           rCachedRaycastA(arCachedRaycastA), rRefr(arRefr) {}

QueryFootIKGraphVarFunctor::QueryFootIKGraphVarFunctor(BSTHashMap<const hkbCharacter *,
                                                       BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>,
                                                       BSTDefaultScatterTable> &arCharacterCastM,
                                                       BSTArray<CachedRaycastData, BSTArrayHeapAllocator> &arCachedRaycastA, bool &arbSync,
                                                       bool &arbCastResults, bool &arbFootIKEnable) : rCharacterCastM(arCharacterCastM),
                                                       rCachedRaycastA(arCachedRaycastA), rbSync(arbSync), rbCastResults(arbCastResults),
                                                       rbFootIKEnable(arbFootIKEnable) {}

}  // namespace
