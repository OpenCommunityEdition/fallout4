#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bipedanimdef.h"

#undef BS_FILE
#ifdef BS_ALT_BGSINVENTORYITEM   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Shared/Misc/BGSInventoryItem.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\misc\\BGSInventoryItem.h"
#endif

class AlchemyItem;
class BGSEquipSlot;
class BGSInventoryEquipSlotIndex;
class BGSInventoryEquipSlots;
class BGSInventoryItem;
class BGSKeyword;
class BGSKeywordForm;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSCriticalSection;
class EnchantmentItem;
class ExtraDataList;
class TBO_InstanceData;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSInventoryItemEvent { struct Event; }
namespace BGSMod { namespace Attachment { class Mod; }}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        enum Flag {
            INV_SLOT_INDEX_1,
            INV_SLOT_INDEX_2,
            INV_SLOT_INDEX_3,
            INV_EQUIP_STATE_LOCKED,
            INV_SHOULD_EQUIP,
            INV_TEMPORARY,
            INV_SLOT_MASK = 7,
        };
        typedef bool (*ConditionFunction)(const BGSInventoryItem::Stack &);
        virtual ~Stack();
        Stack(const BGSInventoryItem::Stack & arSourceStack);
        Stack(const ExtraDataList * apExtra, unsigned int auiCount, unsigned short ausFlags);
        void MakeDeepCopy(BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> & arspOutCopy) const;
        bool operator==(const BGSInventoryItem::Stack & arCompStack) const;
        bool IsUIEqual(const BGSInventoryItem::Stack & arCompStack) const;
        const ExtraDataList &QExtra() const {
            BSASSERT(86, spExtra, "Null ExtraDataList ptr in Stack.");
            return *spExtra;
        }
        ExtraDataList &QExtra() {
            BSASSERT(85, spExtra, "Null ExtraDataList ptr in Stack.");
            return *spExtra;
        }
        void SetExtra(ExtraDataList *apExtra) {
            BSASSERT(87, apExtra, "Setting nullptr ExtraDataList ptr in Stack.");
            spExtra = apExtra;
        }
        unsigned int QCount() const { return uiCount; }
        void SetCount(unsigned int auiCount) { uiCount = auiCount; }
        const BGSInventoryItem::Stack *QNext() const { return spNextStack.GetPtr(); }
        static unsigned short QExcludedFlags() { return INV_SLOT_MASK | (1 << INV_SHOULD_EQUIP); }
        void SetFlag(BGSInventoryItem::Stack::Flag aeFlag, bool abOn) { SetFlags(1 << aeFlag, abOn); }
        void SetFlags(unsigned short ausFlags, bool abOn) {
            if (abOn)
                usFlags |= ausFlags;
            else
                usFlags &= ~ausFlags;
        }
        bool IsFlagSet(BGSInventoryItem::Stack::Flag aeFlag) const { return (usFlags & (1 << aeFlag)) != 0; }
        unsigned short GetFlags(unsigned short ausFlags) const { return usFlags & ausFlags; }
        bool IsEquipped(BGSInventoryEquipSlotIndex aSlotIndex) const { return (usFlags & (1 << aSlotIndex.QIndex())) != 0; }
        bool IsEquipped() const { return (usFlags & INV_SLOT_MASK) != 0; }
        BGSInventoryEquipSlots GetEquipSlots() const { return BGSInventoryEquipSlots(usFlags & INV_SLOT_MASK); }
        bool IsEquipStateLocked() const { return (usFlags >> INV_EQUIP_STATE_LOCKED) & 1; }
        bool ShouldEquip() const { return (usFlags >> INV_SHOULD_EQUIP) & 1; }  // our name
        bool IsTemporary() const { return (usFlags >> INV_TEMPORARY) & 1; }  // our name
        bool HasKeyword(const BGSKeyword * apKeyword, const BGSKeywordForm * apBaseKeywords) const;
        void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
        void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
        void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    protected:
        BGSInventoryItem::Stack & operator=(const BGSInventoryItem::Stack & arSourceStack);
        void InsertStack(BGSInventoryItem::Stack *apNewStack) {
            BSASSERT(135, apNewStack && !apNewStack->spNextStack, "InsertStack called with invalid stack.");
            if (apNewStack) {
                apNewStack->spNextStack = spNextStack;
                spNextStack = apNewStack;
            }
        }
    public:
        static const unsigned int ALL_STACKS;
    private:
        friend class BGSInventoryItem;
        BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;  // 0x10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;  // 0x18
        unsigned int uiCount;  // 0x20
        unsigned short usFlags;  // 0x24
    };
    class StackDataCompareFunctor {
    public:
        virtual bool CompareData(const BGSInventoryItem::Stack &) = 0;
        virtual bool UseDefaultStackIfNoMatch() const { return false; }
    };
    class CheckStackIDFunctor : public BGSInventoryItem::StackDataCompareFunctor {
    public:
        CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
        virtual bool CompareData(const BGSInventoryItem::Stack &);
    private:
        unsigned int uiTargetIndex;  // 0x8
    };
    class CheckExtraDataFunctor : public BGSInventoryItem::StackDataCompareFunctor {
    public:
        CheckExtraDataFunctor(const ExtraDataList *apExtra) : pExtra(apExtra) {}
        virtual bool CompareData(const BGSInventoryItem::Stack & arStack);
    private:
        const ExtraDataList * pExtra;  // 0x8
    };
    class CompareExtraDataFunctor : public BGSInventoryItem::StackDataCompareFunctor {
    public:
        CompareExtraDataFunctor(const ExtraDataList *);
        virtual bool CompareData(const BGSInventoryItem::Stack & arStack);
    private:
        const ExtraDataList * pExtra;  // 0x8
    };
    class HasExtraDataFunctor : public BGSInventoryItem::StackDataCompareFunctor {
    public:
        HasExtraDataFunctor(unsigned char acExtraType) : cExtraType(acExtraType) {}
        virtual bool CompareData(const BGSInventoryItem::Stack & arStack);
    private:
        unsigned char cExtraType;  // 0x8
    };
    class FindEquippedStackFunctor : public BGSInventoryItem::StackDataCompareFunctor {
    public:
        virtual bool CompareData(const BGSInventoryItem::Stack & arStack);
    };
    class IsUIEquivalentStackFunctor : public BGSInventoryItem::StackDataCompareFunctor {
    public:
        IsUIEquivalentStackFunctor(BGSInventoryItem::Stack *apModelStack) : spModelStack(apModelStack) {}
        virtual bool CompareData(const BGSInventoryItem::Stack & arStack);
    private:
        BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> spModelStack;  // 0x8
    };
    class StackDataWriteFunctor {
    protected:
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &) = 0;
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        void WriteData(TESBoundObject & arBaseObj, BGSInventoryItem::Stack & arStack);
        bool QShouldSplitStacks() const { return bShouldSplitStacks; }
        bool QTransferEquippedToSplitStack() const { return bTransferEquippedToSplitStack; }
    protected:
        bool bShouldSplitStacks;  // 0x8
        bool bTransferEquippedToSplitStack;  // 0x9
    };
    class ClearEquipFlagsFunctor : public BGSInventoryItem::StackDataWriteFunctor {
    protected:
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
    };
    class SetFlagFunctor : public BGSInventoryItem::StackDataWriteFunctor {
    public:
        SetFlagFunctor(BGSInventoryItem::Stack::Flag aeFlag, bool abSetting) : eFlag(aeFlag), bSetting(abSetting) {}
    protected:
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
    private:
        BGSInventoryItem::Stack::Flag eFlag;  // 0x10
        bool bSetting;  // 0x14
    };
    class SetHealthFunctor : public BGSInventoryItem::StackDataWriteFunctor {
    public:
        SetHealthFunctor(float afHealth) : fHealth(afHealth) { bTransferEquippedToSplitStack = true; }
    protected:
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
    private:
        float fHealth;  // 0x10
    };
    class ModCountFunctor : public BGSInventoryItem::StackDataWriteFunctor {
    public:
        ModCountFunctor(int aiDelta) : iDelta(aiDelta) { bShouldSplitStacks = false; }
        int QDelta() const { return iDelta; }
    protected:
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
    private:
        int iDelta;  // 0x10
    };
    class WriteTextExtra : public BGSInventoryItem::StackDataWriteFunctor {
        WriteTextExtra(const BGSInventoryItem::WriteTextExtra & apName);
    public:
        WriteTextExtra(const char *apName) : pName(apName) {}
        virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
        bool QShouldSplitStacks() const;
    private:
        BGSInventoryItem::WriteTextExtra & operator=(const BGSInventoryItem::WriteTextExtra &);
        const char * pName;  // 0x10
    };
    class ModifyModDataFunctor : public BGSInventoryItem::StackDataWriteFunctor {
        ModifyModDataFunctor(const BGSInventoryItem::ModifyModDataFunctor &);
    public:
        ModifyModDataFunctor(BGSMod::Attachment::Mod *apMod, const unsigned char aucSlotIndex, const bool abAttach, bool *apSuccess) : pMod(apMod), pFoundObj(0), pSuccess(apSuccess), ucSlotIndex(aucSlotIndex), bAttach(abAttach), bEquipLocked(false) {
            if (pSuccess)
                *pSuccess = true;
        }
        bool QEquipLocked() const { return bEquipLocked; }
        TESBoundObject *QFoundObject() const { return pFoundObj; }
    protected:
        virtual void WriteDataImpl(TESBoundObject & arBaseObj, BGSInventoryItem::Stack & arStack);
    private:
        BGSInventoryItem::ModifyModDataFunctor & operator=(const BGSInventoryItem::ModifyModDataFunctor &);
        BGSMod::Attachment::Mod * pMod;  // 0x10
        TESBoundObject * pFoundObj;  // 0x18
        bool * pSuccess;  // 0x20
        const unsigned char ucSlotIndex;  // 0x28
        const bool bAttach;  // 0x29
        bool bEquipLocked;  // 0x2a
    };
    class GetEquippedStackFunctor {
    public:
        GetEquippedStackFunctor(TESBoundObject *apObject, const BGSEquipSlot *apEquipSlot)
            : pFoundStack(0), usFoundStackID(0), pObject(apObject), pEquipSlot(apEquipSlot) {}
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &arStack) {
            if (arStack.IsEquipped()) {
                unsigned int slotIndex = pEquipSlot ? BGSEquipType::GetEquipSlotIndex(
                    BGSObjectInstance(pObject, arStack.QExtra().GetInstanceData()), pEquipSlot) : 0;
                if (arStack.IsEquipped(slotIndex))
                    pFoundStack = &arStack;
                else
                    ++usFoundStackID;
            } else {
                ++usFoundStackID;
            }
            return pFoundStack ? BSContainer::Stop : BSContainer::Continue;
        }
        const BGSInventoryItem::Stack *QFoundStack() const { return pFoundStack; }
        unsigned int QStackID() const { return usFoundStackID; }
    private:
        const BGSInventoryItem::Stack * pFoundStack;  // 0x0
        unsigned short usFoundStackID;  // 0x8
        TESBoundObject * pObject;  // 0x10
        const BGSEquipSlot * pEquipSlot;  // 0x18
    };
    typedef BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> StackSmartPtr;
    BGSInventoryItem(BGSInventoryItem && arItem);
    BGSInventoryItem(const BGSInventoryItem & arItem);
    BGSInventoryItem(TESBoundObject * apObject, const BGSInventoryItem::Stack & arStack);
    BGSInventoryItem(TESBoundObject * apObject, ExtraDataList * apExtra, unsigned int auiCount);
    BGSInventoryItem() : pObject(0) {}
    ~BGSInventoryItem();
    static BGSInventoryItem & GetScratchItem();
    void SetBaseObject(TESBoundObject *apObject, unsigned int auiCount) {
        pObject = apObject;
        if (spStackData)
            spStackData->SetCount(auiCount);
    }
    void SetData(TESBoundObject *apObject, ExtraDataList *apExtra, unsigned int auiCount) {
        SetBaseObject(apObject, auiCount);
        if (spStackData)
            spStackData->SetExtra(apExtra);
    }
    const BGSInventoryItem & operator=(BGSInventoryItem && arRhs);
    const BGSInventoryItem & operator=(const BGSInventoryItem & arRhs);
    void ShareWith(BGSInventoryItem & arRhs) const;
    TESBoundObject *QObject() const { return pObject; }
    unsigned int SumStackCounts() const;
    TBO_InstanceData * GetInstanceData(unsigned int auiStackID) const;
    unsigned int GetInstanceDataStack(const TBO_InstanceData * apInstanceData) const;
    float GetTotalWeight() const;
    int GetTotalValue() const;
    bool IsQuestObject(unsigned int auiStackID) const;
    bool CanBePickedUp() const;
    const char * GetDisplayFullName(const ExtraDataList & auiStackID) const;
    const char * GetDisplayFullName(unsigned int auiStackID) const;
    static const char * GetDisplayFullName(TESBoundObject & arObject, const ExtraDataList & arExtra);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    bool IsEquipped(unsigned int aeBodyPart) const;
    bool IsEquipped(BIPED_OBJECT aeBodyPart) const;
    unsigned int GetEquippedCount() const;
    unsigned int GetEquippedSlots(BSScrapArray<const BGSEquipSlot *> & arEquipSlotArray) const;
    unsigned int GetEquippedStackID() const;
    bool HasExtra(unsigned int auiStackID, EXTRA_DATA_TYPE aeExtra) const;
    bool HasExtra(EXTRA_DATA_TYPE aeExtra) const;
    const ExtraDataList * GetExtraDataAt(unsigned int auiIndex) const;
    void SetEquipStateLocked(bool abLock);
    void SetEquipState(bool abEquip, const ExtraDataList * auiStackID, const BGSEquipSlot * apEquipSlot, unsigned int auiNumber, bool abLockState, bool abForceEquip);
    void SetEquipState(bool abEquip, unsigned int auiStackID, const BGSEquipSlot * apEquipSlot, unsigned int auiNumber, bool abLockState, bool abForceEquip);
    char GetQuickkeyIndex(unsigned int auiStackID) const;
    void SetQuickkeyIndex(unsigned int auiStackID, char acQuickkeyIndex);
    void ToggleFavorite(unsigned int auiStackID);
    int GetInventoryValue(unsigned short ausStackID, bool abScale) const {
        return GetInventoryValue(static_cast<unsigned int>(ausStackID), abScale);
    }
    int GetInventoryValue(unsigned int ausStackID, bool abScale) const;
    int GetInventoryValue(bool abScale) const;
    TESForm * GetOwnerForm() const;
    unsigned int GetStealValue(TESForm * apOwner, unsigned int auiStackID, int aiAmountToTake, bool abDefaultStolen) const;
    void Poison(AlchemyItem * apPoison, unsigned int auiUses);
    void Enchant(EnchantmentItem * apEnch);
    bool IsEmpty() const { return !spStackData->QNext() && QTopStack().QCount() == 0; }
    bool RemoveStack(BGSInventoryItem::Stack * apStackToRemove);
    unsigned int RemoveFromStack(unsigned int auiStackID, unsigned int auiNumberToRemove, bool abManualMerge, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner);
    bool HasMultipleStacks() const { return spStackData->QNext() != 0; }
    bool IsTopStack(const BGSInventoryItem::Stack *apStack) const { return spStackData.GetPtr() == apStack; }
    const BGSInventoryItem::Stack &QTopStack() const { return *spStackData; }

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (Stack *pstack = spStackData.GetPtr(); eresult == BSContainer::Continue && pstack; pstack = pstack->spNextStack.GetPtr())
            eresult = arFunctor(*pstack);
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(const Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (Stack *pstack = spStackData.GetPtr(); eresult == BSContainer::Continue && pstack; pstack = pstack->spNextStack.GetPtr())
            eresult = arFunctor(*pstack);
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachExtraList(Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (const Stack *pstack = spStackData.GetPtr(); eresult == BSContainer::Continue && pstack; pstack = pstack->spNextStack.GetPtr())
            eresult = arFunctor(pstack->QExtra());
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachExtraList(const Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (const Stack *pstack = spStackData.GetPtr(); eresult == BSContainer::Continue && pstack; pstack = pstack->spNextStack.GetPtr())
            eresult = arFunctor(pstack->QExtra());
        return eresult;
    }

    // Takes the item off in all slots. The functor is called for each of them.
    template <class Functor>
    void Unequip(Functor &arPostProcessFunc) {
        for (Stack *pstack = spStackData.GetPtr(); pstack; pstack = pstack->spNextStack.GetPtr()) {
            if (pstack->IsEquipped()) {
                BGSObjectInstance object(QObject(), pstack->QExtra().GetInstanceData());
                pstack->GetEquipSlots().ForEachEquipSlotIndex([&](unsigned int auiIndex) -> BSContainer::ForEachResult {
                    arPostProcessFunc(object, BGSEquipType::GetEquipSlot(object, auiIndex));
                    return BSContainer::Continue;
                });
                ClearEquipFlagsFunctor clearFlags;
                clearFlags.WriteData(*pObject, *pstack);
            }
        }
        MergeStacks();
    }

    bool IsAnyStackFlagged(BGSInventoryItem::Stack::Flag aeFlag) const;
    unsigned int GetStackCount() const;
    const BGSInventoryItem::Stack * GetStackAt(unsigned int auiIndex) const;
    void MergeStacks();
    bool FindAndWriteStackData(BGSInventoryItem::StackDataCompareFunctor & arCompareFunc, BGSInventoryItem::StackDataWriteFunctor & arWriteFunc, bool abManualMerge, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner);
    void MassWriteStackData(BGSInventoryItem::StackDataCompareFunctor & arCompareFunc, BGSInventoryItem::StackDataWriteFunctor & arWriteFunc, bool abManualMerge, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner);
protected:
    void WriteStackData(BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> spTargetStack, BGSInventoryItem::StackDataWriteFunctor & arWriteFunc);
private:
    static BSCriticalSection InventoryCS;
    TESBoundObject * pObject;  // 0x0
    BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> spStackData;  // 0x8
#ifdef BETAVERSION
public:
    void RecalcInstanceData() const;
#endif
};

namespace BGSInventoryItemEvent {

struct Event {
private:
    Event(const BGSInventoryItemEvent::Event &);
public:
    Event(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & arOwner, InventoryInterface::Handle ahItem);
private:
    BGSInventoryItemEvent::Event & operator=(const BGSInventoryItemEvent::Event &);
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x0
    InventoryInterface::Handle hItem;  // 0x4
};

}  // namespace BGSInventoryItemEvent
