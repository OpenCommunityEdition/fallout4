#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/magic/alchemyitem.h"

class AlchemyItem;
class BGSCreatedObjectManager;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class EffectItem;
class EnchantmentItem;
class MagicItem;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer> {
public:
    template <class T>
    struct BSTCreatedObjectSmartPointerPolicy {
        BSTCreatedObjectSmartPointerPolicy();
        ~BSTCreatedObjectSmartPointerPolicy();

        static T *Acquire(T *apPtr) {
            if (apPtr && apPtr->IsCreated() && apPtr->GetFormType() == ALCH_ID)
                BGSCreatedObjectManager::QInstance().IncrementRef(static_cast<AlchemyItem *>(apPtr));
            return apPtr;
        }

        static void Release(T *apPtr) {
            if (apPtr && apPtr->IsCreated() && apPtr->GetFormType() == ALCH_ID)
                BGSCreatedObjectManager::QInstance().DecrementRef(static_cast<AlchemyItem *>(apPtr));
        }
    };
    struct CreatedMagicItemData {
        CreatedMagicItemData(MagicItem *apCreatedItem, unsigned int auiCount) : pCreatedItem(apCreatedItem), uiCount(auiCount) {}
        CreatedMagicItemData() : pCreatedItem(nullptr), uiCount(0) {}

        MagicItem *pCreatedItem;
        unsigned int uiCount;
    };
    typedef BSTSmartPointer<AlchemyItem, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> BGSCreatedAlchemySmartPtr;
    typedef BSTArray<EffectItem> CreatedEffectItemArray;
    BGSCreatedObjectManager();
    ~BGSCreatedObjectManager();
    void ClearAllData();
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void PerformQueuedDeletes();
    EnchantmentItem *AddWeaponEnchantment(const BSTArray<EffectItem> &arEffectDataA);
    EnchantmentItem *AddArmorEnchantment(const BSTArray<EffectItem> &arEffectDataA);
    void AddPotion(BSTSmartPointer<AlchemyItem, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> &aspCreatedItem,
                   const BSTArray<EffectItem> &arEffectDataA);
    void AddPoison(BSTSmartPointer<AlchemyItem, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> &aspCreatedItem,
                   const BSTArray<EffectItem> &arEffectDataA);
    void DestroyEnchantment(EnchantmentItem *apEnchantment, bool abWeapon);
    void IncrementRef(AlchemyItem *apAlchItem);
    void DecrementRef(AlchemyItem *apAlchItem);
    static void InitEnchantment(EnchantmentItem &arEnchantment, const BSTArray<EffectItem> &arEffectDataA,
                                bool abWeapon);
    static void SetEffectItemData(const BSTArray<EffectItem> &arEffectDataA, MagicItem &arCreatedItem);
protected:
    void LoadEnchantment(BGSLoadGameBuffer *apLoadGameBuffer, bool abWeapon);
    void LoadPotion(BGSLoadGameBuffer *apLoadGameBuffer, bool abPoison);
    BSTArray<BGSCreatedObjectManager::CreatedMagicItemData> WeaponEnchantmentsA;
    BSTArray<BGSCreatedObjectManager::CreatedMagicItemData> ArmorEnchantmentsA;
    BSTHashMap<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData> Potions;
    BSTHashMap<unsigned int, BGSCreatedObjectManager::CreatedMagicItemData> Poisons;
    BSTSet<MagicItem *> QueuedDeleteMagicItems;
    BSSpinLock DataLock;
};
