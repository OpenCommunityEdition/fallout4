#pragma once
#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"

class ActorValueInfo;
class BGSEquipSlot;
class BSTArrayHeapAllocator;
class TESFile;

class BGSEquipSlot : public TESForm {
public:
    BGSEquipSlot();
    virtual ~BGSEquipSlot();
    static void InitEquipSlots();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    bool QUseAllParents() const;
    bool QParentsOptional() const;
    bool QItemSlot() const;
    bool QHasMultipleSlots() const;
    const ActorValueInfo * QConditionActorValue() const;
    void SetConditionActorValue(ActorValueInfo * apInfo);
    bool CheckForSlotConflict(const BGSEquipSlot * apCheckSlot) const;
    bool UsesSlot(const BGSEquipSlot * apCheckSlot, bool abIgnoreOptional) const;
    bool SlotRequired(const BGSEquipSlot *) const;
    bool ConditionRequired(const ActorValueInfo * apCondition) const;
    unsigned int GetBaseSlotCount() const;
    unsigned int GetBaseSlotIndex(const BGSEquipSlot * apEquipSlot) const;
    const BGSEquipSlot * GetBaseSlot(unsigned int auiSlotIndex) const;
    unsigned int GetSlotCount() const;
    unsigned int GetSlotIndex(const BGSEquipSlot * apEquipSlot) const;
    const BGSEquipSlot * GetSlot(unsigned int auiSlotIndex) const;
    unsigned int QParentCount() const;
    BGSEquipSlot * QParent(unsigned int auiIndex) const;
protected:
    void SetUseAllParents(bool);
    void SetParentsOptional(bool);
    void SetItemSlot(bool abVal);
    BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator> ParentSlotA;  // 0x20
    unsigned int uiFlags;  // 0x38
    ActorValueInfo * pConditionActorValue;  // 0x40
};
