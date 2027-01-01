#pragma once
#include "bscore/bsscraparray.h"
#include "game/ai/combat/combatinventory.h"

class BGSObjectInstance;
class CombatEquippedItem;
class CombatInventory;
class CombatInventoryItem;
template <class T, class U> struct BSTTuple;
template <class T> class NiPointer;

struct FindEquippedItemFunctor {
    bool operator()(const CombatEquippedItem & arEquippedItem, const CombatInventoryItem * apItem) const;
};

struct FindEquippedItemFunctor2 {
    bool operator()(const CombatEquippedItem & arEquippedItem, const BGSObjectInstance & arItem) const;
};

struct InventoryItemCompareFunctor {
    bool operator()(const NiPointer<CombatInventoryItem> &, const NiPointer<CombatInventoryItem> &) const;
};

class CombatSortedInventoryItemArray : public BSScrapArray<BSTTuple<float, CombatInventoryItem *> > {
public:
    void InsertItem(CombatInventoryItem * apItem, unsigned int auiIndex, float afScore);
    CombatInventoryItem * GetItem();
    float CalcSortKey(float afScore, unsigned int auiIndex) const;
};

struct CalculateDesiredEquipmentScoreFunctor {
    CalculateDesiredEquipmentScoreFunctor(CombatInventory * apInventory);
    float operator()(CombatInventoryItem * apItem) const;
    CombatInventory * pInventory;  // 0x0
};

struct CalculateCurrentEquipmentScoreFunctor {
    CalculateCurrentEquipmentScoreFunctor(CombatInventory * apInventory);
    float operator()(CombatInventoryItem * apItem) const;
    CombatInventory * pInventory;  // 0x0
};

struct FindResourceFunctor {
    bool operator()(const CombatInventoryResourceManager::ActorValueEntry & arEntry1, const CombatInventoryResourceManager::ActorValueEntry & arEntry2) const;
};
