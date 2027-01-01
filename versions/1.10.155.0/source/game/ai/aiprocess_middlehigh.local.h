#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actorequipmanager.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"

class ActiveEffect;
class Actor;
class BGSBodyPart;
class BGSInventoryItem;
class BGSLoadFormBuffer;
class BGSPerkEntry;
class BGSSaveFormBuffer;
class BSClothExtraData;
class BSFixedString;
class BSTArrayHeapAllocator;
class NiNode;
class QueuedFile;
class QueuedItem;
class SetAmmoItemInfoFunctor;
class TESBoundObject;
class TESObjectREFR;
struct CommandedActorData;
struct DeferredHideLimb;
struct MiddleHighProcessData;
template <int T, int U> class BSUntypedPointerHandle;

struct AIPerkData {
    BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> PerkEntryArrays[158];  // 0x0
};

struct CommandedActorData {
    CommandedActorData(const CommandedActorData & arCopy);
    CommandedActorData(Actor * apCommandedActor, ActiveEffect * apActiveEffect);
    bool operator==(const CommandedActorData & arCompare) const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCommandedActor;  // 0x0
    ActiveEffect * pActiveEffect;  // 0x8
};

struct DeferredHideLimb {
    float fDismemberTimer;  // 0x0
    BGSBodyPartDefs::LIMB_ENUM eLimbIndex;  // 0x4
    NiPointer<NiNode> spDismemberedLimbRoot;  // 0x8
    NiPointer<NiNode> spReplacementLimb;  // 0x10
    DeferredHideLimb * pNext;  // 0x18
    bool bExplosion;  // 0x20
};

namespace `anonymous-namespace' {

class SearchCommandedActorsFunctor {
public:
    SearchCommandedActorsFunctor(CommandedActorData *);
    void Reset();
    bool QExists() const;
    CommandedActorData * QOldest() const;
    BSContainer::ForEachResult operator()(CommandedActorData &);
private:
    CommandedActorData * pOldest;  // 0x0
    CommandedActorData * pNewCommandedActorData;  // 0x8
    bool bExists;  // 0x10
};

}  // namespace `anonymous-namespace'

class QueuedItem {
public:
    QueuedItem();
    bool QueueFiles(Actor * apActor);
    void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    QueuedItem * pNext;  // 0x0
    TESBoundObject * pObject;  // 0x8
    ObjectEquipParams EquipParams;  // 0x10
    NiPointer<QueuedFile> spQueuedFiles;  // 0x30
    bool bEquip;  // 0x38
};

class SetAmmoItemInfoFunctor {
    SetAmmoItemInfoFunctor(const SetAmmoItemInfoFunctor & apAmmoObj);
public:
    SetAmmoItemInfoFunctor(TESBoundObject * apAmmoObj);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
private:
    SetAmmoItemInfoFunctor & operator=(const SetAmmoItemInfoFunctor &);
    TESBoundObject * pAmmoObj;  // 0x0
};

namespace `anonymous-namespace' {

class InvalidateActiveEffectFunctor {
public:
    InvalidateActiveEffectFunctor(ActiveEffect *);
    BSContainer::ForEachResult operator()(CommandedActorData &);
private:
    ActiveEffect * pTargetEffect;  // 0x0
};

class DamageRootNodeSetter {
    DamageRootNodeSetter(const `anonymous-namespace'::DamageRootNodeSetter &);
public:
    DamageRootNodeSetter(MiddleHighProcessData &, NiNode *);
    bool operator()(const BGSBodyPart &) const;
private:
    `anonymous-namespace'::DamageRootNodeSetter & operator=(const `anonymous-namespace'::DamageRootNodeSetter &);
    MiddleHighProcessData & rMiddleHighData;  // 0x0
    NiNode * pRootNode;  // 0x8
};

struct SitSleepUtilData {
    Actor * pActor;  // 0x0
    BSScrapArray<TESObjectREFR *> ResultsA;  // 0x8
    bool bSitFlag;  // 0x28
};

class EditorDeadClothCacheExtraData : public NiExtraData {
public:
    EditorDeadClothCacheExtraData();
    BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> * QClothExtraDataCache();
    static const BSFixedString & QExtraDataStr();
private:
    static const BSFixedString ExtraDataStr;
    BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> ClothCache;  // 0x18
};

}  // namespace `anonymous-namespace'
