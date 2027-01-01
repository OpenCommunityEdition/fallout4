#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryinterface.local.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

AgentSearchFunctor::AgentSearchFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTargetRef,
                                       unsigned int auiTargetIndex) : hTargetRef(ahTargetRef), uiTargetIndex(auiTargetIndex),
                                       uiHandleID(0xFFFFFFFF) {}

BSContainer::ForEachResult AgentSearchFunctor::operator()(BGSInventoryInterface::Agent &arAgent) {
    if (arAgent.hItemOwner == hTargetRef && arAgent.usListIndex == uiTargetIndex) {
        ++arAgent.usRefCount;
        uiHandleID = arAgent.uiHandleID;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

const unsigned int &AgentSearchFunctor::QHandleID() const {
    return uiHandleID;
}

}  // namespace

bool BGSInventoryInterface::IsValidHandle(const unsigned int &arHandleID) {
    return arHandleID != 0xFFFFFFFF;
}

TESBoundObject *BGSInventoryInterface::GetObjectA(const unsigned int &arHandleID) const {
    const BGSInventoryItem *pRequestInventoryItem = RequestInventoryItem(arHandleID);
    if (pRequestInventoryItem)
        return pRequestInventoryItem->QObject();
    return 0;
}

const TBO_InstanceData *BGSInventoryInterface::GetInstanceData(const unsigned int &arHandleID, unsigned int auiStackID) const {
    const BGSInventoryItem *pRequestInventoryItem = RequestInventoryItem(arHandleID);
    if (pRequestInventoryItem)
        return pRequestInventoryItem->GetInstanceData(auiStackID);
    return 0;
}

const char *BGSInventoryInterface::GetDisplayFullName(const unsigned int &arHandleID, unsigned int auiStackID) const {
    const BGSInventoryItem *pRequestInventoryItem = RequestInventoryItem(arHandleID);
    if (pRequestInventoryItem)
        return pRequestInventoryItem->GetDisplayFullName(auiStackID);
    return 0;
}

int BGSInventoryInterface::GetItemCount(const unsigned int &arHandleID) const {
    const BGSInventoryItem *pRequestInventoryItem = RequestInventoryItem(arHandleID);
    if (pRequestInventoryItem)
        return pRequestInventoryItem->SumStackCounts();
    return 0;
}

bool BGSInventoryInterface::GetItemHasExtra(const unsigned int &arHandleID, unsigned int auiStackID, EXTRA_DATA_TYPE aeExtra) const {
    const BGSInventoryItem *pRequestInventoryItem = RequestInventoryItem(arHandleID);
    return pRequestInventoryItem && pRequestInventoryItem->HasExtra(auiStackID, aeExtra);
}

bool BGSInventoryInterface::IsItemQuestObject(const unsigned int &arHandleID, unsigned int auiStackID) const {
    const BGSInventoryItem *pRequestInventoryItem = RequestInventoryItem(arHandleID);
    return pRequestInventoryItem && pRequestInventoryItem->IsQuestObject(auiStackID);
}

TESForm *BGSInventoryInterface::GetItemOwnership(const unsigned int &arHandleID) const {
    const BGSInventoryItem *pRequestInventoryItem = RequestInventoryItem(arHandleID);
    if (pRequestInventoryItem)
        return pRequestInventoryItem->GetOwnerForm();
    return 0;
}

char BGSInventoryInterface::GetQuickkeyIndex(const unsigned int &arHandleID, unsigned int auiStackID) {
    const BGSInventoryItem *pRequestInventoryItem = RequestInventoryItem(arHandleID);
    if (pRequestInventoryItem)
        return pRequestInventoryItem->GetQuickkeyIndex(auiStackID);
    return -2;
}

bool BGSInventoryInterface::IsFavorite(const unsigned int &arHandleID, unsigned int auiStackID) {
    const BGSInventoryItem *pRequestInventoryItem = RequestInventoryItem(arHandleID);
    return pRequestInventoryItem && pRequestInventoryItem->GetQuickkeyIndex(auiStackID) != -2;
}

RemoveExtraFunctor::RemoveExtraFunctor(EXTRA_DATA_TYPE aeExtraType) : eExtraType(aeExtraType) {}
