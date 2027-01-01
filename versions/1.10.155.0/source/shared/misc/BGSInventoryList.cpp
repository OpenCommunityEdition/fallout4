#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bgsinventorylist.local.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace StackConditionFunctions { bool IsTemporary(const BGSInventoryItem::Stack &); }
namespace StackConditionFunctions { bool IsLeveledItem(const BGSInventoryItem::Stack &); }
namespace StackConditionFunctions { bool IsNotAliased(const BGSInventoryItem::Stack &); }
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer;

unsigned int BGSInventoryList::FindItemIndex(const TESBoundObject *apObject) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(QLock());
    return Find(DataA, apObject, 0, [](const BGSInventoryItem &arItem, const TESBoundObject *apObj) -> bool { return arItem.QObject() == apObj; });
}

void BGSInventoryList::AddItem(TESBoundObject *apObj, const BGSInventoryItem::Stack &arStack, unsigned int *apuiOldCount,
                               unsigned int *apuiNewCount) {
    if (RWLock.IsWritingThread()) {
        AddItem_PostLock(apObj, arStack, apuiOldCount, apuiNewCount);
    } else {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(RWLock);
        AddItem_PostLock(apObj, arStack, apuiOldCount, apuiNewCount);
    }
}

SaveGameFunctor::SaveGameFunctor(BGSSaveFormBuffer *apSaveGameBuffer) : pSaveGameBuffer(apSaveGameBuffer) {}

BSContainer::ForEachResult SaveGameFunctor::operator()(const BGSInventoryItem &arItem) {
    arItem.SaveGame(pSaveGameBuffer);
    return BSContainer::Continue;
}

RefMatchFunctor::RefMatchFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) : hRef(ahRef) {}

bool RefMatchFunctor::CompareData(const BGSInventoryItem::Stack &arStack) {
    return arStack.QExtra().GetOriginalReferenceHandle() == hRef;
}

RemoveQuestAliasFunctor::RemoveQuestAliasFunctor(const BGSRefAlias &arRefAlias) : rRefAlias(arRefAlias) {}

namespace StackConditionFunctions {

bool IsTemporary(const BGSInventoryItem::Stack &arStack) {
    return arStack.IsTemporary();
}

bool IsLeveledItem(const BGSInventoryItem::Stack &arStack) {
    return arStack.QExtra().HasLeveledItem();
}

}  // namespace StackConditionFunctions

void BGSInventoryList::RemoveTemporaryItems() {
    RemoveItemsConditionally(StackConditionFunctions::IsTemporary);
}

void BGSInventoryList::RemoveDefaultLeveledItems() {
    RemoveItemsConditionally(StackConditionFunctions::IsLeveledItem);
}

void BGSInventoryList::RemoveNonAliasItems() {
    RemoveItemsConditionally(StackConditionFunctions::IsNotAliased);
}

SetTimeLeftFunctor::SetTimeLeftFunctor(float afTime) : fTime(afTime) {}

float SetTimeLeftFunctor::QTime() const {
    return fTime;
}

void SetTimeLeftFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().SetTimeLeft(fTime);
}

void SetTimeLeftFunctor::SetTime(float afTime) {
    fTime = afTime;
}

void BGSInventoryList::SetTorchTimer(float afTime) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
    for (BGSInventoryItem &it : DataA) {
        if (it.QObject() && it.QObject()->GetFormTypeAsChar() == LIGH_ID && it.IsEquipped(0)) {
            BGSInventoryItem::CheckStackIDFunctor compare(0);
            SetTimeLeftFunctor write(afTime);
            BSUntypedPointerHandle<> handle = BSUntypedPointerHandle<>::hNull;
            it.FindAndWriteStackData(compare, write, false, *reinterpret_cast<BSPointerHandle<TESObjectREFR> *>(&handle));
            break;
        }
    }
}

ProcessWeaponStrikeMagicFunctor::ProcessWeaponStrikeMagicFunctor() : pEnchantmentOUT(0), pPoisonOUT(0) {}

bool ProcessWeaponStrikeMagicFunctor::CompareData(const BGSInventoryItem::Stack &arStack) {
    bool bremovePoisonFromThisStack = false;
    if (!pEnchantmentOUT)
        pEnchantmentOUT = arStack.QExtra().GetEnchantment();
    if (!pPoisonOUT) {
        pPoisonOUT = arStack.QExtra().GetPoison();
        if (pPoisonOUT)
            bremovePoisonFromThisStack = true;
    }
    return bremovePoisonFromThisStack;
}

EnchantmentItem *ProcessWeaponStrikeMagicFunctor::QFoundEnchantment() const {
    return pEnchantmentOUT;
}

AlchemyItem *ProcessWeaponStrikeMagicFunctor::QFoundPoison() const {
    return pPoisonOUT;
}

void ProcessWeaponStrikeMagicFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().RemovePoison();
}

void BGSInventoryList::SetCachedWeightDirty() {
    if (hOwner == hPlayer && fCachedWeight != -1.0f)
        fPreviousPlayerInventoryWeight = fCachedWeight;
    fCachedWeight = -1.0f;
}

SetItemOwnershipFunctor::SetItemOwnershipFunctor(TESForm *apOwner) : pOwner(apOwner) {}

void SetItemOwnershipFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().SetOwnership(pOwner, false);
}

SetItemOriginalReferenceFunctor::SetItemOriginalReferenceFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) :
                                                                 hRef(ahRef) {}

BSContainer::ForEachResult BGSInventoryList::InventoryWeightFunctor::operator()(const BGSInventoryItem &arItem) {
    fWeight = CalcItemWeight(arItem) + fWeight;
    return BSContainer::Continue;
}

BSContainer::ForEachResult BGSInventoryList::IsQuestObjectFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject() == pObj) {
        bResult = arItem.IsQuestObject(uiStackID);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
