#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/misc/bgscreatedobjectmanager.local.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/magicitem.h"

namespace { bool MatchesHelper(MagicItem *, const BSTArray<EffectItem, BSTArrayHeapAllocator> &); }
namespace MagicItemCreationHelpers { unsigned int FindCreatedItem(const BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator> &arArray, const BSTArray<EffectItem, BSTArrayHeapAllocator> &arEffectDataA); }

namespace {

BSContainer::ForEachResult FreeFunc::operator()(TESForm *arData) {
    TESDataHandler::QInstance().ReleaseForm(arData);
    delete arData;
    return BSContainer::Continue;
}

BSContainer::ForEachResult FreeFunc::operator()(BGSCreatedObjectManager::CreatedMagicItemData &arData) {
    MagicItem *pCreatedItem = arData.pCreatedItem;
    TESDataHandler::QInstance().ReleaseForm(pCreatedItem);
    delete pCreatedItem;
    arData.pCreatedItem = 0;
    return BSContainer::Continue;
}

BSContainer::ForEachResult FreeFunc::operator()(unsigned int auiValue,
                                              const BGSCreatedObjectManager::CreatedMagicItemData &arCreatedMagicItemData) {
    MagicItem *pCreatedItem = arCreatedMagicItemData.pCreatedItem;
    TESDataHandler::QInstance().ReleaseForm(pCreatedItem);
    delete pCreatedItem;
    return BSContainer::Continue;
}

bool MatchesHelper(MagicItem *apItem, const BSTArray<EffectItem> &arEffectDataA) {
    bool bretval = false;
    if (apItem && arEffectDataA.QSize() == apItem->QNumEffects()) {
        bretval = true;
        for (unsigned int i = 0; i < arEffectDataA.QSize() && bretval; ++i)
            bretval = !arEffectDataA[i].Compare(apItem->GetEffect(i));
    }
    return bretval;
}

template <class ArrayType, class Functor>
unsigned int IndexForMatch(const ArrayType &arArray, Functor aFunc) {
    unsigned int uiresult = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.QSize(); ++i) {
        if (aFunc(arArray[i])) {
            uiresult = i;
            break;
        }
    }
    return uiresult;
}

MatchCreatedItemFunctor::MatchCreatedItemFunctor(const BSTArray<EffectItem, BSTArrayHeapAllocator> &arEffectDataA) :
                                                 rEffectDataA(arEffectDataA) {}

bool MatchCreatedItemFunctor::operator()(const BGSCreatedObjectManager::CreatedMagicItemData &arData) {
    return MatchesHelper(arData.pCreatedItem, rEffectDataA);
}

bool CreatedEnchantmentFinder(const BGSCreatedObjectManager::CreatedMagicItemData &arMagicItemData, EnchantmentItem *apEnchantment) {
    return arMagicItemData.pCreatedItem == apEnchantment;
}

bool CreatedAlchemyItemFinder(const BGSCreatedObjectManager::CreatedMagicItemData &arMagicItemData, AlchemyItem *apAlchItem) {
    return arMagicItemData.pCreatedItem == apAlchItem;
}

}  // namespace

namespace MagicItemCreationHelpers {

EnchantmentItem *CreateNewEnchantment(const BSTArray<EffectItem, BSTArrayHeapAllocator> &arEffectDataA, bool abWeapon) {
    EnchantmentItem *pEnchantmentItem = new EnchantmentItem;
    BGSCreatedObjectManager::InitEnchantment(*pEnchantmentItem, arEffectDataA, abWeapon);
    TESDataHandler::QInstance().AddFormToDataHandler(pEnchantmentItem);
    return pEnchantmentItem;
}

unsigned int FindCreatedItem(const BSTArray<BGSCreatedObjectManager::CreatedMagicItemData> &arArray, const BSTArray<EffectItem> &arEffectDataA) {
    return IndexForMatch(arArray, [&](const BGSCreatedObjectManager::CreatedMagicItemData &r) -> bool {
        return MatchesHelper(r.pCreatedItem, arEffectDataA);
    });
}

}  // namespace MagicItemCreationHelpers
