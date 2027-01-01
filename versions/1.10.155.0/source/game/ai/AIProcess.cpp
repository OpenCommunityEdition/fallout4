#include "bscore/bssimplelist.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess.local.h"
#include "game/ai/aiprocesspriv.h"
#include "shared/ai/packagedefs.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

bool EvaluateInventoryFunctor::QShouldAdd() const {
    return bShouldAdd;
}

}  // namespace

namespace AIProcessPriv {

AddIfHelper::AddIfHelper(EvaluateForAcquire_Results &arResults, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) : rResults(arResults), hRef(ahRef) {}

}  // namespace AIProcessPriv

namespace {

bool SearchEquippedItemsFunctor::operator()(const EquippedItem &arItem, const BGSEquipSlot *arCheckItem) const {
    return arItem.QEquipSlot()->CheckForSlotConflict(arCheckItem);
}

}  // namespace

BuildMultiTargetObjectListFunctor::BuildMultiTargetObjectListFunctor(BSSimpleList<ObjectstoAcquire *> &arObjectsToAcquireList, PACKAGE_OBJECT_TYPE aeType, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) : rObjectsToAcquireList(arObjectsToAcquireList), eType(aeType), hRef(ahRef) {}
