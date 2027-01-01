#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bipedanimdef.h"

class BGSObjectInstance;
class BSExtraData;
class BSGeometry;
class BSTArrayHeapAllocator;
class BuildObjectArrayFunctor;
class DoAdjustSkinComplexion;
class NiAVObject;
class TESObjectREFR;
struct BIPOBJECT;
template <class T, class U> class BSTArray;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

class RemoveDecalsFunctor {
public:
    RemoveDecalsFunctor();
    BSVisit::BSVisitControl operator()(BSGeometry *);
private:
    `anonymous-namespace'::RemoveDecalsFunctor & operator=(const `anonymous-namespace'::RemoveDecalsFunctor &);
};

}  // namespace `anonymous-namespace'

class FindEquippedExtraDataFunctor {
public:
    FindEquippedExtraDataFunctor(unsigned char acExtraType);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack & arStack);
    const BSExtraData * QExtraData() const;
    unsigned int QStackIndex() const;
private:
    const BSExtraData * pExtraData;  // 0x0
    unsigned int uiStackIndex;  // 0x8
    unsigned char cExtraType;  // 0xc
};

class DoAdjustSkinComplexion {
public:
    DoAdjustSkinComplexion(BIPED_OBJECT aeBipObj, BIPOBJECT * apBipObj, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActorRef);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    DoAdjustSkinComplexion & operator=(const DoAdjustSkinComplexion &);
    BIPED_OBJECT eBipObj;  // 0x0
    BIPOBJECT * pBipObj;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;  // 0x10
};

class BuildObjectArrayFunctor {
    BuildObjectArrayFunctor(const BuildObjectArrayFunctor & arObjectA);
public:
    BuildObjectArrayFunctor(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> & arObjectA);
    bool operator()(const BIPED_OBJECT &, const BIPOBJECT &) const;
private:
    BuildObjectArrayFunctor & operator=(const BuildObjectArrayFunctor &);
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> & rObjectA;  // 0x0
};

namespace `anonymous-namespace' {

class Unculler {
public:
    Unculler(NiAVObject *);
    void operator()(NiAVObject *) const;
private:
    NiAVObject * pSkeleton;  // 0x0
};

}  // namespace `anonymous-namespace'
