#pragma once

class BGSInventoryEquipSlotIndex;

class BGSInventoryEquipSlotIndex {
public:
    BGSInventoryEquipSlotIndex(unsigned int auiSlotIndex);
    unsigned int QIndex() const;
    bool QValid() const;
    static const unsigned int MAX;
protected:
    unsigned int uiSlotIndex;  // 0x0
};

class BGSInventoryEquipSlots {
public:
    BGSInventoryEquipSlots(unsigned int auiSlots);
protected:
    bool QSlot(unsigned int aSlotIndex) const;
public:
    bool QSlot(BGSInventoryEquipSlotIndex aSlotIndex) const;
    bool QEmpty() const;
    unsigned int GetSlotCount() const;
    BGSInventoryEquipSlotIndex GetNextSlot(BGSInventoryEquipSlotIndex aStartSlot) const;
protected:
    unsigned int uiSlots;  // 0x0
};
