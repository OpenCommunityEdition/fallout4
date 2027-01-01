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
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    bool QUseAllParents() const { return uiFlags & 1; }
    bool QParentsOptional() const { return (uiFlags >> 1) & 1; }
    bool QItemSlot() const { return (uiFlags >> 2) & 1; }
    bool QHasMultipleSlots() const { return ParentSlotA.QSize() > 1 && !(uiFlags & 0x1); }
    const ActorValueInfo *QConditionActorValue() const { return pConditionActorValue; }
    void SetConditionActorValue(ActorValueInfo *apInfo) { pConditionActorValue = apInfo; }
    bool CheckForSlotConflict(const BGSEquipSlot *apCheckSlot) const;
    bool UsesSlot(const BGSEquipSlot *apCheckSlot, bool abIgnoreOptional) const;
    bool SlotRequired(const BGSEquipSlot *) const;
    bool ConditionRequired(const ActorValueInfo *apCondition) const {
        return ForEachRequiredBaseSlot([&](const BGSEquipSlot *apEquipSlot) -> BSContainer::ForEachResult {
            return apEquipSlot->QConditionActorValue() == apCondition ? BSContainer::Stop : BSContainer::Continue;
        }) == BSContainer::Stop;
    }
    unsigned int GetBaseSlotCount() const;
    unsigned int GetBaseSlotIndex(const BGSEquipSlot *apEquipSlot) const;
    const BGSEquipSlot *GetBaseSlot(unsigned int auiSlotIndex) const;
    unsigned int GetSlotCount() const;
    unsigned int GetSlotIndex(const BGSEquipSlot *apEquipSlot) const;
    const BGSEquipSlot *GetSlot(unsigned int auiSlotIndex) const;
    unsigned int QParentCount() const { return ParentSlotA.QSize(); }
    BGSEquipSlot *QParent(unsigned int auiIndex) const { return ParentSlotA[auiIndex]; }
protected:
    void SetUseAllParents(bool);
    void SetParentsOptional(bool);
    void SetItemSlot(bool abVal) {
        if (abVal)
            uiFlags |= 0x4;
        else
            uiFlags &= ~0x4;
    }
public:
    // A slot that other slots make up stands for them. These call the functor for the slots at the bottom; the first functor says which
    // of the combined slots are followed.
    template <class Functor>
    BSContainer::ForEachResult ForEachBaseSlot(const Functor &arFunctor) const {
        return ForEachBaseSlot([](const BGSEquipSlot *) { return true; }, arFunctor);
    }
    template <class Functor>
    BSContainer::ForEachResult ForEachRequiredBaseSlot(const Functor &arFunctor) const {
        return ForEachBaseSlot([](const BGSEquipSlot *apEquipSlot) { return !apEquipSlot->QParentsOptional(); }, arFunctor);
    }
    template <class Functor>
    BSContainer::ForEachResult ForEachSlot(const Functor &arFunctor) const {
        return ForEachSlot([](const BGSEquipSlot *) { return true; }, arFunctor);
    }

    template <class CheckFunctor, class Functor>
    BSContainer::ForEachResult ForEachBaseSlot(const CheckFunctor &arCheckSlotFunctor, const Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        if (ParentSlotA.QSize() > 0) {
            if (arCheckSlotFunctor(this)) {
                eresult = ParentSlotA.ForEach([&](const BGSEquipSlot *apEquipSlot) -> BSContainer::ForEachResult {
                    return apEquipSlot->ForEachBaseSlot(arCheckSlotFunctor, arFunctor);
                });
            }
        } else {
            eresult = arFunctor(this);
        }
        return eresult;
    }

    template <class CheckFunctor, class Functor>
    BSContainer::ForEachResult ForEachSlot(const CheckFunctor &arCheckSlotFunctor, const Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        if (ParentSlotA.QSize() > 0 && !QUseAllParents()) {
            if (arCheckSlotFunctor(this)) {
                eresult = ParentSlotA.ForEach([&](const BGSEquipSlot *apEquipSlot) -> BSContainer::ForEachResult {
                    return apEquipSlot->ForEachSlot(arCheckSlotFunctor, arFunctor);
                });
            }
        } else {
            eresult = arFunctor(this);
        }
        return eresult;
    }
protected:
    BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator> ParentSlotA;
    unsigned int uiFlags;
    ActorValueInfo *pConditionActorValue;
};
