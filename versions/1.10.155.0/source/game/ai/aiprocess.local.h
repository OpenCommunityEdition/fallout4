#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bsmain/bspointerhandle.h"
#include "shared/ai/packagedefs.h"

class Actor;
class BGSEquipSlot;
class BGSInventoryItem;
class BuildMultiTargetObjectListFunctor;
class EquippedItem;
class TESBoundObject;
class TESObjectREFR;
struct EvaluateForAcquire_Results;
struct ObjectstoAcquire;
template <class T> class BSSimpleList;
template <int T, int U> class BSUntypedPointerHandle;
namespace AIProcessPriv { class AddIfHelper; }

namespace `anonymous-namespace' {

enum BOOL_BITS {
    BOOL_ACTIVATED_PACK_TARGET = 1,
    BOOL_COMPLETE_ACTION,
    BOOL_COMBAT_AGGRESSION = 4,
    BOOL_ALERT = 8,
    BOOL_FOLLOWER = 16,
    BOOL_PACKAGE_DONE = 32,
    BOOL_PACKAGE_IDLE_DONE = 64,
    BOOL_LOCKED_LOCATION = 128,
};

struct EvaluateGenericLocation_Results {
    EvaluateGenericLocation_Results();
    Actor * pActor;  // 0x0
    PACKAGE_OBJECT_TYPE ePackageObjectType;  // 0x8
    BSScrapArray<TESObjectREFR *> resultsA;  // 0x10
    TESBoundObject * pObjectForLocation;  // 0x30
    TESBoundObject * pObjecttoAcquire;  // 0x38
};

class EvaluateInventoryFunctor {
    EvaluateInventoryFunctor(const `anonymous-namespace'::EvaluateInventoryFunctor &);
public:
    EvaluateInventoryFunctor(`anonymous-namespace'::EvaluateGenericLocation_Results &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    bool QShouldAdd() const;
private:
    `anonymous-namespace'::EvaluateInventoryFunctor & operator=(const `anonymous-namespace'::EvaluateInventoryFunctor &);
    `anonymous-namespace'::EvaluateGenericLocation_Results & rResults;  // 0x0
    bool bShouldAdd;  // 0x8
};

}  // namespace `anonymous-namespace'

namespace AIProcessPriv {

class AddIfHelper {
    AddIfHelper(const AIProcessPriv::AddIfHelper &);
public:
    AddIfHelper(EvaluateForAcquire_Results & arResults, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
private:
    AIProcessPriv::AddIfHelper & operator=(const AIProcessPriv::AddIfHelper &);
    EvaluateForAcquire_Results & rResults;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x8
};

}  // namespace AIProcessPriv

namespace `anonymous-namespace' {

struct SearchEquippedItemsFunctor {
    bool operator()(const EquippedItem &, const EquippedItem &) const;
    bool operator()(const EquippedItem &, const BGSEquipSlot *) const;
};

}  // namespace `anonymous-namespace'

class BuildMultiTargetObjectListFunctor {
    BuildMultiTargetObjectListFunctor(const BuildMultiTargetObjectListFunctor &);
public:
    BuildMultiTargetObjectListFunctor(BSSimpleList<ObjectstoAcquire *> & arObjectsToAcquireList, PACKAGE_OBJECT_TYPE aeType, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
private:
    BuildMultiTargetObjectListFunctor & operator=(const BuildMultiTargetObjectListFunctor &);
    BSSimpleList<ObjectstoAcquire *> & rObjectsToAcquireList;  // 0x0
    PACKAGE_OBJECT_TYPE eType;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0xc
};
