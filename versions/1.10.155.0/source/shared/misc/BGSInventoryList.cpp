#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bsmain/bspointerhandle.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bgsinventorylist.local.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

RemoveQuestAliasFunctor::RemoveQuestAliasFunctor(const BGSRefAlias &arRefAlias) : rRefAlias(arRefAlias) {}

SetTimeLeftFunctor::SetTimeLeftFunctor(float afTime) : fTime(afTime) {}

float SetTimeLeftFunctor::QTime() const {
    return fTime;
}

void SetTimeLeftFunctor::SetTime(float afTime) {
    fTime = afTime;
}

ProcessWeaponStrikeMagicFunctor::ProcessWeaponStrikeMagicFunctor() : pEnchantmentOUT(0), pPoisonOUT(0) {}

EnchantmentItem *ProcessWeaponStrikeMagicFunctor::QFoundEnchantment() const {
    return pEnchantmentOUT;
}

AlchemyItem *ProcessWeaponStrikeMagicFunctor::QFoundPoison() const {
    return pPoisonOUT;
}

SetItemOwnershipFunctor::SetItemOwnershipFunctor(TESForm *apOwner) : pOwner(apOwner) {}

SetItemOriginalReferenceFunctor::SetItemOriginalReferenceFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) :
                                                                 hRef(ahRef) {}
