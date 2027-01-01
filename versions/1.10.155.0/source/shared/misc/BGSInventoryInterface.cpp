#include <windows.h>
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryinterface.local.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace AgentLock { extern BSCriticalSection cs; }

namespace AgentLock {

BSCriticalSection cs;

}  // namespace AgentLock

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

void BGSInventoryInterface::IncRefCount(const unsigned int &arHandleID) {
    AgentLock::cs.Lock();
    bool bfound = false;
    unsigned int uiagentIndex = FindFirstGreaterEqualSorted(AgentArray, arHandleID, *this, bfound);
    if (bfound)
        ++(&AgentArray.GetFirst())[uiagentIndex].usRefCount;
    AgentLock::cs.Leave();
}

void BGSInventoryInterface::DecRefCount(const unsigned int &arHandleID) {
    AgentLock::cs.Lock();
    bool bfound = false;
    unsigned int uiagentIndex = FindFirstGreaterEqualSorted(AgentArray, arHandleID, *this, bfound);
    if (bfound) {
        if ((&AgentArray.GetFirst())[uiagentIndex].usRefCount)
            --(&AgentArray.GetFirst())[uiagentIndex].usRefCount;
        if (!(&AgentArray.GetFirst())[uiagentIndex].usRefCount)
            AgentArray.Remove(uiagentIndex, 1);
    }
    AgentLock::cs.Leave();
}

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

const ExtraDataList *BGSInventoryInterface::GetFirstExtra(const unsigned int &arHandleID) const {
    const BGSInventoryItem *pitem = RequestInventoryItem(arHandleID);
    if (pitem)
        return &pitem->QTopStack().QExtra();
    return reinterpret_cast<const ExtraDataList *>(pitem);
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

void SetPlayerHasTakenStackFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().SetExtraFlag(EXTRA_FLAG_PLAYER_HAS_TAKEN, true);
}

void BGSInventoryInterface::EquipItem(const unsigned int &arHandleID, unsigned int auiNumber, const ExtraDataList *apExtra,
    bool abEquip, const BGSEquipSlot *apEquipSlot, bool abForceEquip) {
    const BGSInventoryItem *pitem = RequestInventoryItem(arHandleID);
    if (pitem)
        const_cast<BGSInventoryItem *>(pitem)->SetEquipState(abEquip, apExtra, apEquipSlot, auiNumber, false, abForceEquip);
}

RemoveExtraFunctor::RemoveExtraFunctor(EXTRA_DATA_TYPE aeExtraType) : eExtraType(aeExtraType) {}

void RemoveExtraFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    unsigned char flag = eExtraType;
    arStack.QExtra().RemoveExtra(flag);
}

void BGSInventoryInterface::SetQuickkeyIndex(const unsigned int &arHandleID, unsigned int auiStackID, char acSetting) {
    const BGSInventoryItem *pitem = RequestInventoryItem(arHandleID);
    if (pitem) {
        const_cast<BGSInventoryItem *>(pitem)->SetQuickkeyIndex(auiStackID, acSetting);
        InventoryInterface::FavoriteChangedEvent kFavoriteChangedEvent = pitem;
        BSTEventSource<InventoryInterface::FavoriteChangedEvent>::Notify(kFavoriteChangedEvent);
    }
}

void BGSInventoryInterface::ToggleFavorite(const unsigned int &arHandleID, unsigned int auiStackID) {
    const BGSInventoryItem *pitem = RequestInventoryItem(arHandleID);
    if (pitem) {
        const_cast<BGSInventoryItem *>(pitem)->ToggleFavorite(auiStackID);
        InventoryInterface::FavoriteChangedEvent slot = pitem;
        BSTEventSource<InventoryInterface::FavoriteChangedEvent>::Notify(slot);
    }
}

bool BGSInventoryInterface::ForceMergeStacks(const unsigned int &arHandleID) {
    const BGSInventoryItem *pitem = RequestInventoryItem(arHandleID);
    if (pitem) {
        unsigned int uibefore = const_cast<BGSInventoryItem *>(pitem)->GetStackCount();
        const_cast<BGSInventoryItem *>(pitem)->MergeStacks();
        return const_cast<BGSInventoryItem *>(pitem)->GetStackCount() != uibefore;
    }
    return false;
}
