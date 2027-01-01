#pragma once
#include "bscore/bscoretypes.h"

class BGSInventoryEquipSlotIndex;

class BGSInventoryEquipSlotIndex {
public:
    BGSInventoryEquipSlotIndex(unsigned int auiSlotIndex) : uiSlotIndex(auiSlotIndex) {}
    unsigned int QIndex() const { return uiSlotIndex; }
    bool QValid() const;
    static const unsigned int MAX;
protected:
    unsigned int uiSlotIndex;  // 0x0
};

class BGSInventoryEquipSlots {
public:
    BGSInventoryEquipSlots(unsigned int auiSlots) : uiSlots(auiSlots) {}
protected:
    bool QSlot(unsigned int aSlotIndex) const { return (uiSlots & (1 << aSlotIndex)) != 0; }
public:
    bool QSlot(BGSInventoryEquipSlotIndex aSlotIndex) const { return QSlot(aSlotIndex.QIndex()); }
    bool QEmpty() const { return uiSlots == 0; }
    unsigned int GetSlotCount() const {
        unsigned int uicount = 0;
        for (unsigned int uislotsCopy = uiSlots; uislotsCopy; uislotsCopy &= uislotsCopy - 1)
            ++uicount;
        return uicount;
    }
    BGSInventoryEquipSlotIndex GetNextSlot(BGSInventoryEquipSlotIndex aStartSlot) const {
        unsigned int uiindex = -1;
        for (unsigned int i = aStartSlot.QIndex(); i < 3 && uiindex > 3; ++i)
            uiindex = QSlot(i) ? i : -1;
        return BGSInventoryEquipSlotIndex(uiindex);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachEquipSlotIndex(const Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; i < 3 && eresult == BSContainer::Continue; ++i) {
            if (QSlot(i))
                eresult = arFunctor(i);
        }
        return eresult;
    }

protected:
    unsigned int uiSlots;  // 0x0
};
