#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"

class AlchemyItem;
class BGSCreatedObjectManager;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class EffectItem;
class EnchantmentItem;
class MagicItem;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer> {
public:
    template <class T>
    struct BSTCreatedObjectSmartPointerPolicy {
        BSTCreatedObjectSmartPointerPolicy();
        ~BSTCreatedObjectSmartPointerPolicy();
        static T *Acquire(T *apPtr);
        static void Release(T *apPtr);
    };
    struct CreatedMagicItemData {
        CreatedMagicItemData(MagicItem *apCreatedItem, unsigned int auiCount) : pCreatedItem(apCreatedItem), uiCount(auiCount) {}
        CreatedMagicItemData() : pCreatedItem(nullptr), uiCount(0) {}

        MagicItem *pCreatedItem;
        unsigned int uiCount;
    };
    typedef BSTSmartPointer<AlchemyItem, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> BGSCreatedAlchemySmartPtr;
    typedef BSTArray<EffectItem, BSTArrayHeapAllocator> CreatedEffectItemArray;
    BGSCreatedObjectManager();
    ~BGSCreatedObjectManager();
    void ClearAllData();
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void PerformQueuedDeletes();
    EnchantmentItem *AddWeaponEnchantment(const BSTArray<EffectItem, BSTArrayHeapAllocator> &arEffectDataA);
    EnchantmentItem *AddArmorEnchantment(const BSTArray<EffectItem, BSTArrayHeapAllocator> &arEffectDataA);
    void AddPotion(BSTSmartPointer<AlchemyItem, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> &aspCreatedItem,
                   const BSTArray<EffectItem, BSTArrayHeapAllocator> &arEffectDataA);
    void AddPoison(BSTSmartPointer<AlchemyItem, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> &aspCreatedItem,
                   const BSTArray<EffectItem, BSTArrayHeapAllocator> &arEffectDataA);
    void DestroyEnchantment(EnchantmentItem *apEnchantment, bool abWeapon);
    void IncrementRef(AlchemyItem *apAlchItem);
    void DecrementRef(AlchemyItem *apAlchItem);
    static void InitEnchantment(EnchantmentItem &arEnchantment, const BSTArray<EffectItem, BSTArrayHeapAllocator> &arEffectDataA,
                                bool abWeapon);
    static void SetEffectItemData(const BSTArray<EffectItem, BSTArrayHeapAllocator> &arEffectDataA, MagicItem &arCreatedItem);
protected:
    void LoadEnchantment(BGSLoadGameBuffer *apLoadGameBuffer, bool abWeapon);
    void LoadPotion(BGSLoadGameBuffer *apLoadGameBuffer, bool abPoison);
    BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator> WeaponEnchantmentsA;
    BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator> ArmorEnchantmentsA;
    BSTHashMap<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTDefaultScatterTable> Potions;
    BSTHashMap<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData, BSTDefaultScatterTable> Poisons;
    BSTSet<MagicItem *, BSTScatterTableDefaultHashPolicy> QueuedDeleteMagicItems;
    BSSpinLock DataLock;
};
