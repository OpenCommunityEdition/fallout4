#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess.local.h"
#include "game/ai/aiprocesspriv.h"
#include "game/gameenums.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedefs.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern const char *pVoiceStateTextA[7];

namespace {

BSContainer::ForEachResult EvaluateInventoryFunctor::operator()(const BGSInventoryItem &arItem) {
    if (!arItem.IsEquipped(0) && rResults.ePackageObjectType != POTYPE_NONE)
        TESPackage::FormMatchesPackageObjectType(arItem.QObject(), rResults.ePackageObjectType);
    return static_cast<BSContainer::ForEachResult>(!bShouldAdd);
}

bool EvaluateInventoryFunctor::QShouldAdd() const {
    return bShouldAdd;
}

}  // namespace

bool AIProcess::GetLockedLocation() const {
    return ucLowProcessFlags >> 7 != 0;
}

void AIProcess::SetLockedLocation(bool abValue) {
    if (abValue)
        ucLowProcessFlags |= 0x80;
    else
        ucLowProcessFlags &= ~0x80;
}

namespace AIProcessPriv {

AddIfHelper::AddIfHelper(EvaluateForAcquire_Results &arResults,
                         BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) : rResults(arResults), hRef(ahRef) {}

}  // namespace AIProcessPriv

namespace {

bool SearchEquippedItemsFunctor::operator()(const EquippedItem &arItem, const BGSEquipSlot *arCheckItem) const {
    return arItem.QEquipSlot()->CheckForSlotConflict(arCheckItem);
}

bool SearchEquippedItemsFunctor::operator()(const EquippedItem &arItem, const EquippedItem &arCheckItem) const {
    return arItem.QItem().QObject() == arCheckItem.QItem().QObject() &&
        (!arCheckItem.QEquipSlot() || arItem.QEquipSlot()->CheckForSlotConflict(arCheckItem.QEquipSlot()));
}

}  // namespace

const char *AIProcess::GetVoiceStateText(VOICE_STATE aeState) {
    return pVoiceStateTextA[aeState];
}

BuildMultiTargetObjectListFunctor::BuildMultiTargetObjectListFunctor(BSSimpleList<ObjectstoAcquire *> &arObjectsToAcquireList,
                                                                     PACKAGE_OBJECT_TYPE aeType,
                                                                     BSPointerHandle<TESObjectREFR,
                                                                     BSUntypedPointerHandle<21, 5> > ahRef) :
                                                                     rObjectsToAcquireList(arObjectsToAcquireList), eType(aeType),
                                                                     hRef(ahRef) {}
