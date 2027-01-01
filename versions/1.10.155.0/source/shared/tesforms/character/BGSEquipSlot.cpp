#include "shared/fileio/tesdatahandler.h"
#include "shared/tesforms/character/bgsequipslot.h"

void BGSEquipSlot::InitializeData() {
    uiFlags = 0;
    pConditionActorValue = 0;
}

unsigned int BGSEquipSlot::GetBaseSlotCount() const {
    unsigned int uicount = 0;
    ForEachBaseSlot([&](const BGSEquipSlot *) -> BSContainer::ForEachResult {
        ++uicount;
        return BSContainer::Continue;
    });
    return uicount;
}

unsigned int BGSEquipSlot::GetBaseSlotIndex(const BGSEquipSlot *apEquipSlot) const {
    unsigned int uiindex = 0;
    BSContainer::ForEachResult eresult = ForEachBaseSlot([&](const BGSEquipSlot *apSlot) -> BSContainer::ForEachResult {
        ++uiindex;
        return apSlot == apEquipSlot ? BSContainer::Stop : BSContainer::Continue;
    });
    return eresult == BSContainer::Stop ? uiindex - 1 : 0xFFFFFFFF;
}

const BGSEquipSlot *BGSEquipSlot::GetBaseSlot(unsigned int auiSlotIndex) const {
    const BGSEquipSlot *pslot = nullptr;
    unsigned int uiindex = auiSlotIndex;
    ForEachBaseSlot([&](const BGSEquipSlot *apSlot) -> BSContainer::ForEachResult {
        pslot = uiindex-- == 0 ? apSlot : nullptr;
        return pslot ? BSContainer::Stop : BSContainer::Continue;
    });
    return pslot;
}

unsigned int BGSEquipSlot::GetSlotCount() const {
    unsigned int uicount = 0;
    ForEachSlot([&](const BGSEquipSlot *) -> BSContainer::ForEachResult {
        ++uicount;
        return BSContainer::Continue;
    });
    return uicount;
}

unsigned int BGSEquipSlot::GetSlotIndex(const BGSEquipSlot *apEquipSlot) const {
    unsigned int uiindex = 0;
    BSContainer::ForEachResult eresult = ForEachSlot([&](const BGSEquipSlot *apSlot) -> BSContainer::ForEachResult {
        ++uiindex;
        return apSlot == apEquipSlot ? BSContainer::Stop : BSContainer::Continue;
    });
    return eresult == BSContainer::Stop ? uiindex - 1 : 0xFFFFFFFF;
}

const BGSEquipSlot *BGSEquipSlot::GetSlot(unsigned int auiSlotIndex) const {
    const BGSEquipSlot *pslot = nullptr;
    unsigned int uiindex = auiSlotIndex;
    ForEachSlot([&](const BGSEquipSlot *apSlot) -> BSContainer::ForEachResult {
        pslot = uiindex-- == 0 ? apSlot : nullptr;
        return pslot ? BSContainer::Stop : BSContainer::Continue;
    });
    return pslot;
}

// A slot is one for items when one of the slots at its bottom is.
void BGSEquipSlot::InitEquipSlots() {
    TESDataHandler::QInstance().ForEachFormOfType(EQUP_ID, [](TESForm *apForm) -> BSContainer::ForEachResult {
        BGSEquipSlot *pslot = static_cast<BGSEquipSlot *>(apForm);
        BSContainer::ForEachResult eresult = pslot->ForEachBaseSlot([](const BGSEquipSlot *apSlot) -> BSContainer::ForEachResult {
            return apSlot->QItemSlot() ? BSContainer::Stop : BSContainer::Continue;
        });
        pslot->SetItemSlot(eresult == BSContainer::Stop);
        return BSContainer::Continue;
    });
}
