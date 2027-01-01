#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/objects/tesobjectweap.h"

class Actor;
class ActorValueInfo;
class AlchemyItem;
class BGSEquipSlot;
class BGSInventoryItem;
class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class CombatController;
class CombatDebugText;
class CombatEquipment;
class CombatEquippedItem;
class CombatInventory;
class CombatInventoryItem;
class CombatInventoryItemDataMap;
class CombatInventoryItemMagic;
class CombatInventoryItemSlot;
class MagicItem;
class ScrollItem;
class SpellItem;
class TESAmmo;
class TESForm;
class TESObjectARMO;
class TESObjectLIGH;
class TESShout;
struct EquipSlotData;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BGSObjectInstanceT;
template <class T> class NiPointer;

class CombatEquipment {
public:
    CombatEquipment();
    bool CheckItemRange(CombatInventoryItem * apItem) const;
    bool AddItem(CombatInventoryItem * apItem);
    void RemoveItems(unsigned short ausSlots);
    CombatInventoryItem * GetItem(unsigned short ausSlots) const;
    CombatInventoryItem::TYPE GetItemType(unsigned short ausSlots) const;
    const NiPointer<CombatInventoryItem> & QItem(unsigned int) const;
    bool CheckSlot(const CombatInventoryItemSlot & arSlot) const { return (arSlot.QUsedSlots() & usUsedSlots) == 0; }
    void Clear();
    unsigned int QItemCount() const { return ItemArray.QSize(); }
    float CalculateScore(unsigned short ausSlots, CombatInventoryItem::CATEGORY aeCategory);
    float QEquipmentScore() const { return fEquipmentScore; }
    float QEquipmentMaxRange() const { return fEquipmentMaxRange; }
    float QEquipmentOptimalRange() const { return fEquipmentOptimalRange; }
    void SetEquipmentMinimumRange(float afMinimumRange) { fEquipmentMinimumRange = afMinimumRange; }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText, const char * apName) const;
protected:
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;  // 0x0
    float fEquipmentScore;  // 0x18
    float fEquipmentMaxRange;  // 0x1c
    float fEquipmentOptimalRange;  // 0x20
    float fEquipmentMinimumRange;  // 0x24
    unsigned short usUsedSlots;  // 0x28
};

class CombatEquippedItem {
public:
    CombatEquippedItem(CombatInventoryItem * apItem) : spItem(apItem), fEquippedTimeStamp(AITimer::QTimer()) {}
    CombatEquippedItem() { spItem = 0; }
    const NiPointer<CombatInventoryItem> & QItem() const { return spItem; }
    float QEquipTime() const { return fEquippedTimeStamp.ElapsedTime(); }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatInventoryItem> spItem;  // 0x0
    AITimeStamp fEquippedTimeStamp;  // 0x8
};

class CombatInventoryItemDataMap {
public:
    void SetCount(const BGSObjectInstance &arItem, unsigned int auiCount) { Map.SetAt(arItem, auiCount); }

    unsigned int GetCount(const BGSObjectInstance &arItem) const {
        unsigned int uicount = 0;
        return Map.GetAt(arItem, uicount) ? uicount : 0xffffffff;
    }

    void DecrementCount(const BGSObjectInstance &arItem) {
        unsigned int uicount;
        if (Map.GetAt(arItem, uicount))
            Map.SetAt(arItem, uicount - 1);
    }

    void Clear() { Map.Clear(); }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    BSTHashMap<BGSObjectInstance, unsigned int, BSTDefaultScatterTable> Map;  // 0x0
};

class CombatInventory {
public:
    enum FLAGS {
        DIRTY = 1,
        CAN_MOVE,
    };
    CombatInventory(CombatController * apCombatController);
    ~CombatInventory();
    bool QFlag(short aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(short aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(short aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    void Clear();
    void Init();
    void Update();
    void ForceUpdate() { UpdateTimer.ForceTrigger(); }
    CombatController * QCombatController() const { return pCombatController; }
    const CombatEquipment & QCurrentEquipment() const { return CurrentEquipment; }
    float QMaxRange() const { return fMaxRange; }
    float QRawMaxRange() const { return fMaxRange - fActorExtents; }
    float QOptimalMinRange() const { return fOptimalMinRange; }
    float QOptimalMaxRange() const { return fOptimalMaxRange; }
    float QAdjustedMaxRange() const { return BSMIN(fMaxRange, fDetectionRange); }
    float QAdjustedOptimalMinRange() const { return BSMIN(fOptimalMinRange, fDetectionRange); }
    float QAdjustedOptimalMaxRange() const { return BSMIN(fOptimalMaxRange, fDetectionRange); }
    float QDetectionRange() const { return fDetectionRange; }
    float QActorExtents() const { return fActorExtents; }
    float QActorCollisionExtents() const { return fActorCollisionExtents; }
    float QMaximumOffensiveRange() const { return fMaximumOffensiveRange; }
    float QMaximumOptimalOffensiveRange() const { return fMaximumOptimalOffensiveRange; }
    float QAdjustedMaximumOffensiveRange() const;
    float QAdjustedMaximumOptimalOffensiveRange() const;
    float QMinimumRange() const { return fMinimumRange; }
    float QEffectiveDistanceMin() const { return fEffectiveDistanceMin; }
    float QEffectiveDistanceMax() const { return fEffectiveDistanceMax; }
    bool IsInDetectionRange() const;
protected:
    bool CheckMinimumRange(const CombatInventoryItem * afRange) const;
public:
    bool CheckMinimumRange(float afRange) const { return afRange + fActorExtents > fMinimumRange + 0.0001f; }
    bool CheckMinimumOffensiveRange() const { return fMaximumOptimalOffensiveRange + fActorExtents > fMinimumRange + 0.0001f; }
    const BGSEquipSlot * GetEquipSlot(unsigned int auiIndex) const;
    unsigned int GetEquipSlotCount() const {
        if (pEquipSlotArray)
            return pEquipSlotArray->QSize();
        return 1;
    }
    unsigned int QItemCount(CombatInventoryItem::CATEGORY) const;
    CombatInventoryItem * GetItem(const BGSObjectInstance & arItem) const;

    CombatInventoryItem *GetItem(CombatInventoryItem::CATEGORY aeCategory, unsigned int auiIndex) const {
        return InventoryArray[aeCategory].QSize() > auiIndex ? InventoryArray[aeCategory][auiIndex] : NiPointer<CombatInventoryItem>();
    }

    bool HasItem(const BGSObjectInstance & arItem) const;
    bool CanEquip(unsigned int auiSlot, CombatInventoryItem * apItem);
    void Equip(unsigned int auiSlot, CombatInventoryItem * apItem);
    void SetDirty(bool abValue) { SetFlag(DIRTY, abValue); }
    bool IsItemEquipped(const BGSObjectInstance & apItem) const;
    bool IsItemEquipped(CombatInventoryItem * apItem) const;
    bool IsItemValid(const CombatInventoryItem * apItem) const;
protected:
    bool CheckCanEquip(const CombatInventoryItem * arItem) const;
public:
    bool CheckCanEquip(const BGSObjectInstance & arItem) const;
    float CalculateDesiredEquipmentScore(CombatInventoryItem * apItem) const;
    float CalculateCurrentEquipmentScore(CombatInventoryItem * apItem) const;
    float CalculateMaximumDPS(Actor * apTarget) const;
    float CalculateCurrentMaximumRange(CombatInventoryItem::CATEGORY aeCategory) const;
    void CalculateCurrentMaximumRanges(CombatInventoryItem::CATEGORY aeCategory, float & arfMaximumRange, float & arfMaximumOptimalRange) const;
    CombatInventoryItem * FindCurrentMaximumRangeItem(CombatInventoryItem::CATEGORY aeCategory) const;
    CombatInventoryItem * FindCurrentMaximumScoreItem(CombatInventoryItem::CATEGORY aeCategory) const;
    float GetMaximumScore(CombatInventoryItem::CATEGORY aeCategory) const;
    float CalculateItemScore(const BGSObjectInstance & arItem, TESForm * apSecondaryItem) const;
    void ForceEquipmentUpdate();
    bool CheckSlot(const BGSEquipSlot * apSlot) const;
    bool CreateSlot(const BGSEquipSlot * apSlot, CombatInventoryItemSlot & arSlot) const;
    CombatInventoryItemSlot::Slots GetSlots(const BGSEquipSlot * apSlot) const;
    bool CanChangeEquipment() const;
    const CombatInventoryItemDataMap & QItemDataMap() const { return ItemDataMap; }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplaySimpleDebugText(const CombatDebugText & arDebugText) const;
    void DisplayDebugText(CombatDebugText & arDebugText) const;

    template <class Functor>
    BSContainer::ForEachResult ForEachItem(const Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; i < 7 && eresult == BSContainer::Continue; ++i)
            eresult = InventoryArray[i].ForEach(arFunctor);
        return eresult;
    }

protected:
    void UpdateInventory();
    void UpdateItemScores();
    bool AddItem(const BGSObjectInstance & arItem);
    bool AddItem(CombatInventoryItem * apItem, const BGSEquipSlot * apSlot);
    bool AddInventoryItem(const BGSObjectInstance & arItem, const BGSInventoryItem & arInventoryItem);
    bool CanUseInventoryItem(const BGSInventoryItem & arInventoryItem) const;
    void StoreItemData(const BGSObjectInstance & arItem, const BGSInventoryItem & arInventoryItem);
    bool AddCompositeItem(const BGSObjectInstance & arPrimaryItem, TESForm * apSecondaryItem);
    bool AddPrimaryItem(const BGSObjectInstance & arItem);
    bool AddSecondaryItem(TESForm * apItem);
    bool AddMeleeWeapon(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    bool AddRangedWeapon(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, TESAmmo * apAmmo);
    bool AddArmor(const BGSObjectInstanceT<TESObjectARMO> & arArmor);
    bool AddTorch(TESObjectLIGH * apTorch);
    bool AddSpell(SpellItem * apSpell);
    bool AddPotion(AlchemyItem * apPotion);
    bool AddShout(TESShout *);
    bool AddStaff(TESObjectWEAP * apStaff);
    bool AddScroll(ScrollItem * apScroll);
    CombatInventoryItemMagic * CreateMagicInventoryItem(CombatInventoryItem::TYPE aeType, TESForm * apItem, MagicItem * apMagic) const;
    void DetermineEquipment();
    float CalculateMaximumRange(CombatInventoryItem::CATEGORY aeCategory) const;
    float CalculateMaximumOptimalRange(CombatInventoryItem::CATEGORY aeCategory) const;
    float CalculateOptimalRange(float afOptimalRange) const;
    float CalculateOptimalRange(const CombatInventoryItem * apItem) const { return CalculateOptimalRange(apItem->GetOptimalRange()); }
    float CalculateModifiedOptimalRange(const CombatInventoryItem * apItem) const;
    void VerifyEquippedItems();
    void SetupItemRestrictions();
    void CalculateAvailableEquipSlots();
    void SetupDefaultEquipment();
    bool IsDefaultEquipment(const BGSObjectInstance &arItem) const { return IsInArray(DefaultEquipmentArray, arItem); }
    bool CheckItemRestricted(const CombatInventoryItem * apItem) const;
    CombatController * pCombatController;  // 0x0
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> InventoryArray[7];  // 0x8
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> PrimaryItemArray;  // 0xb0
    BSTArray<TESForm *, BSTArrayHeapAllocator> SecondaryItemArray;  // 0xc8
    const BSTArray<EquipSlotData, BSTArrayHeapAllocator> * pEquipSlotArray;  // 0xe0
    CombatInventoryItemDataMap ItemDataMap;  // 0xe8
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> DefaultEquipmentArray;  // 0x118
    CombatEquipment DesiredEquipment;  // 0x130
    CombatEquipment CurrentEquipment;  // 0x160
    BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> EquippedItemArray;  // 0x190
    AITimer UpdateTimer;  // 0x1a8
    float fMaxRange;  // 0x1b0
    float fOptimalMinRange;  // 0x1b4
    float fOptimalMaxRange;  // 0x1b8
    float fActorExtents;  // 0x1bc
    float fActorCollisionExtents;  // 0x1c0
    float fEffectiveDistanceMin;  // 0x1c4
    float fEffectiveDistanceMax;  // 0x1c8
    float fMaximumOffensiveRange;  // 0x1cc
    float fMaximumOptimalOffensiveRange;  // 0x1d0
    float fMinimumRange;  // 0x1d4
    float fOptimalRangeMult;  // 0x1d8
    float fDetectionRange;  // 0x1dc
    unsigned int uiItemRestrictions;  // 0x1e0
    unsigned short usAvailableEquipSlots;  // 0x1e4
    unsigned short usDefaultEquipmentSlots;  // 0x1e6
    CombatFlagsT<short> Flags;  // 0x1e8
    BSReadWriteLock Lock;  // 0x1ec
};

class CombatInventoryResourceManager {
public:
    struct ActorValueEntry {
        ActorValueEntry(const ActorValueInfo * apActorValue, float afValue, float afRegenRate);
        const ActorValueInfo * pActorValue;  // 0x0
        float fValue;  // 0x8
        float fCurrentValue;  // 0xc
        float fRegenRate;  // 0x10
    };
    CombatInventoryResourceManager(Actor * apOwner, const CombatInventory * apInventory, float afRequiredMult, float afRegenTime);
    bool CheckResource(CombatInventoryItem * apItem);
    bool CheckResourceUnused(CombatInventoryItem * apItem);
    CombatInventoryResourceManager::ActorValueEntry & GetActorValueEntry(CombatInventoryItem * apItem, const ActorValueInfo * apActorValue);
protected:
    BSScrapArray<CombatInventoryResourceManager::ActorValueEntry> ActorValueArray;  // 0x0
    Actor * pOwner;  // 0x20
    const CombatInventory * pInventory;  // 0x28
    float fRequiredMult;  // 0x30
    float fRegenTime;  // 0x34
};
