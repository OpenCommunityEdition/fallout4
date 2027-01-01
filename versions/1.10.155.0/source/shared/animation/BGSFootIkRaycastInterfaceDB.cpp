#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "shared/animation/bgsfootikraycastinterfacedb.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

void *CachedRaycastData::operator new(unsigned __int64 aiValue, void *apBuffer) {
    return apBuffer;
}

CachedRaycastData::CachedRaycastData() : hRefr(BSUntypedPointerHandle<21, 5>::hNull), pWorld(0), uiGroup(0), bUseWorldRaycast(true), bFree(true), bGraphSynced(false), bGraphCastResults(false), bGraphFootIKEnable(false) {}

void CachedRaycastData::SetGraphCastResults(bool abResults) {
    bGraphCastResults = abResults;
}

namespace {

RegisterFootIKDataFunctor::RegisterFootIKDataFunctor(BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> &arCharacterCastM, TESObjectREFR &arRefr) : rCharacterCastM(arCharacterCastM), rRefr(arRefr) {}

ReleaseFootIKDataFunctor::ReleaseFootIKDataFunctor(BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> &arCharacterCastM, BSTArray<CachedRaycastData, BSTArrayHeapAllocator> &arCachedRaycastA) : rCharacterCastM(arCharacterCastM), rCachedRaycastA(arCachedRaycastA) {}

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

namespace {

ExtractFootIKGraphVarFunctor::ExtractFootIKGraphVarFunctor(BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> &arCharacterCastM, BSTArray<CachedRaycastData, BSTArrayHeapAllocator> &arCachedRaycastA, TESObjectREFR &arRefr) : rCharacterCastM(arCharacterCastM), rCachedRaycastA(arCachedRaycastA), rRefr(arRefr) {}

QueryFootIKGraphVarFunctor::QueryFootIKGraphVarFunctor(BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> &arCharacterCastM, BSTArray<CachedRaycastData, BSTArrayHeapAllocator> &arCachedRaycastA, bool &arbSync, bool &arbCastResults, bool &arbFootIKEnable) : rCharacterCastM(arCharacterCastM), rCachedRaycastA(arCachedRaycastA), rbSync(arbSync), rbCastResults(arbCastResults), rbFootIKEnable(arbFootIKEnable) {}

}  // namespace
