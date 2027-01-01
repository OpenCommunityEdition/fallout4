#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

class AlchemyItem;
class BGSEquipIndex;
class BGSLoadFormBuffer;
class BGSRefAlias;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class EnchantmentItem;
class ExtraDataList;
class TESBoundObject;
class TESContainer;
class TESForm;
class TESObjectREFR;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSInventoryListEvent { struct Event; }

namespace BGSInventoryListEvent {

struct Event {
private:
    Event(const BGSInventoryListEvent::Event &);
public:
    Event(BGSInventoryListEvent::Type aChangeType, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner, TESBoundObject * apItem, unsigned int auiStackId, unsigned int auiCount);
private:
    BGSInventoryListEvent::Event & operator=(const BGSInventoryListEvent::Event &);
public:
    BGSInventoryListEvent::Type ChangeType;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x4
    TESBoundObject * pObjAffected;  // 0x8
    unsigned int uiCount;  // 0x10
    unsigned int uiStackId;  // 0x14
};

}  // namespace BGSInventoryListEvent

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    class InventoryWeightFunctor {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
        virtual float CalcItemWeight(const BGSInventoryItem &) = 0;
        InventoryWeightFunctor();
        float QWeight() const;
    protected:
        float fWeight;  // 0x8
    };
    class IsQuestObjectFunctor {
        IsQuestObjectFunctor(const BGSInventoryList::IsQuestObjectFunctor &);
    public:
        IsQuestObjectFunctor(TESBoundObject * apObj, unsigned int auiStackID);
        BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
        bool QResult() const;
    private:
        BGSInventoryList::IsQuestObjectFunctor & operator=(const BGSInventoryList::IsQuestObjectFunctor &);
        TESBoundObject * pObj;  // 0x0
        unsigned int uiStackID;  // 0x8
        bool bResult;  // 0xc
    };
    class CanUnequipObjectFunctor {
    public:
        CanUnequipObjectFunctor(const BGSObjectInstance & arObject, BGSInventoryEquipSlotIndex aSlotIndex);
        BSContainer::ForEachResult operator()(const BGSInventoryItem & arEquippedItem);
        bool QOK() const;
    private:
        BGSObjectInstance Object;  // 0x0
        BGSInventoryEquipSlotIndex SlotIndex;  // 0x10
        bool bOK;  // 0x14
    };
    typedef BSScrapArray<BSTTuple<unsigned int, unsigned int> > ReEquipArray;
    typedef bool (*ObjectCompareFn)(TESBoundObject *, TESBoundObject *);
    BGSInventoryList(const TESContainer * apContainer, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner);
    ~BGSInventoryList();
    void BuildFromContainer(const TESContainer & arSource);
    void AddItem(const BGSInventoryItem & arItem);
    void AddItem(TESBoundObject * apObj, unsigned int arStack, ExtraDataList * apuiOldCount, unsigned short apuiNewCount);
    void AddItem(TESBoundObject * apObj, const BGSInventoryItem::Stack & arStack, unsigned int * apuiOldCount, unsigned int * apuiNewCount);
    void Clear();
    unsigned int GetCount(const TESBoundObject * apObject) const;
    unsigned int GetQuestItemCount(const TESBoundObject * apObject) const;
    const BGSInventoryItem * GetItemAt(unsigned int auiIndex) const;
    unsigned int FindItemIndex(const TESBoundObject * apObject) const;
    bool QEmpty() const;
    unsigned int QItemCount() const;
    void EquipItem(TESBoundObject * apObject, unsigned int auiNumber, const ExtraDataList * apExtra, BGSEquipIndex aEquipIndex, bool abForceEquip);
    void SetEquipStateLocked(TESBoundObject * apObject, bool abLock);
    void ProcessShouldEquipItems(BSScrapArray<BSTTuple<unsigned int, unsigned int> > & arItemsToReEquipOUT);
    unsigned int RemoveFromItem(TESBoundObject * apTargetObj, unsigned int auiStackID, unsigned int auiNumberToRemove, bool abManualMerge);
    void RemoveItemsConditionally(bool (*aConditionFn)(const BGSInventoryItem::Stack &));
    void RemoveTemporaryItems();
    void RemoveDefaultLeveledItems();
    void RemoveNonAliasItems();
    void SetTorchTimer(float afTime);
    float ModTorchTimer(float afDelta);
    void ProcessWeaponStrikeMagic(TESBoundObject * apWeapon, EnchantmentItem *& apEnchantmentOUT, AlchemyItem *& apPoisonOUT);
    const char * GetDisplayFullName(TESBoundObject * apObj, unsigned int auiStackID) const;
    void PoisonObject(TESBoundObject * apTargetObj, AlchemyItem * apPoison, unsigned int auiUses);
    void EnchantObject(TESBoundObject * apTargetObj, EnchantmentItem * apEnchantment);
    bool RefreshItemCharge(TESBoundObject *, float);
    static bool StandardObjectCompareCallbackFn(TESBoundObject * apObj1, TESBoundObject * apObj2);
    void FindAndWriteStackDataForItem(BGSInventoryItem::StackDataCompareFunctor & arCompareFunc, BGSInventoryItem::StackDataWriteFunctor & arWriteFunc, bool abAlwaysContinue);
    void FindAndWriteStackDataForItem(TESBoundObject * apObject, BGSInventoryItem::StackDataCompareFunctor & arCompareFunc, BGSInventoryItem::StackDataWriteFunctor & arWriteFunc, bool (*apfObjCompFn)(TESBoundObject *, TESBoundObject *), bool abAlwaysContinue);
    float GetWeight(BGSInventoryList::InventoryWeightFunctor & arFunc) const;
    static void SetPlayerPreviousWeight(float afValue);
    static float QPlayerPreviousWeight();
    void SetCachedWeightDirty();
    bool GetCacheDirty();
    void SetItemOwnership(TESBoundObject * apObject, unsigned int auiStackID, TESForm * apOwner);
    void SetItemOriginalReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOriginalRef, bool abOverwrite, TESForm * apSpecificForm);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void RemoveQuestAlias(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, const BGSRefAlias & arRefAlias);
    BSReadWriteLock & QLock() const;
protected:
    void RemoveItem(unsigned int auiIndex);
    void AddItem_PostLock(TESBoundObject * apObj, const BGSInventoryItem::Stack & arStack, unsigned int * apuiOldCount, unsigned int * apuiNewCount);
private:
    static const float CACHED_WEIGHT_DIRTY;
    static float fPreviousPlayerInventoryWeight;
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 0x58
    float fCachedWeight;  // 0x70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x74
    BSReadWriteLock RWLock;  // 0x78
};
