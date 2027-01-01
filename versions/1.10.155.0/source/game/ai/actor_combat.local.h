#pragma once
#include "bscore/bscoretypes.h"
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgsequipindex.h"

class Actor;
class BGSAttackData;
class BGSEquipSlot;
class TESBoundObject;
class hknpBSWorld;
struct hknpCollisionResult;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class SweepAttackFunctor {
public:
    SweepAttackFunctor(Actor * apAttacker, Actor * apPrimaryTarget, BGSAttackData * apAttackData, BGSEquipIndex aEquipIndex);
    bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & hrPotentialTarget);
private:
    Actor * pAttacker;  // 0x0
    Actor * pPrimaryTarget;  // 0x8
    BGSAttackData * pAttackData;  // 0x10
    BGSEquipIndex EquipIndex;  // 0x18
    float fAttackReach;  // 0x1c
};

class GetCurrentWeaponHealthPctFunctor {
public:
    GetCurrentWeaponHealthPctFunctor(const BGSEquipSlot * apEquipSlot);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arEquippedItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack & arEquippedItem);
    float QHealthPct() const;
private:
    TESBoundObject * pCurrentObject;  // 0x0
    const BGSEquipSlot * pEquipSlot;  // 0x8
    float fHealth;  // 0x10
    BSContainer::ForEachResult eResult;  // 0x14
};

namespace `anonymous-namespace' {

class hknpBSIgnorePoseBoundForActorsInFurnitureCollector : public hknpClosestHitCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hknpBSIgnorePoseBoundForActorsInFurnitureCollector(const `anonymous-namespace'::hknpBSIgnorePoseBoundForActorsInFurnitureCollector &);
public:
    hknpBSIgnorePoseBoundForActorsInFurnitureCollector(const hknpBSWorld &);
    virtual ~hknpBSIgnorePoseBoundForActorsInFurnitureCollector();
    virtual void addHit(const hknpCollisionResult &);
private:
    `anonymous-namespace'::hknpBSIgnorePoseBoundForActorsInFurnitureCollector & operator=(const `anonymous-namespace'::hknpBSIgnorePoseBoundForActorsInFurnitureCollector &);
    const hknpBSWorld & rWorld;  // 0x90
};

}  // namespace `anonymous-namespace'
