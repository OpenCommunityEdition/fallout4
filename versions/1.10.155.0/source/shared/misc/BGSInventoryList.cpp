#include "bsmain/bspointerhandle.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.local.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SaveGameFunctor::SaveGameFunctor(BGSSaveFormBuffer *apSaveGameBuffer) : pSaveGameBuffer(apSaveGameBuffer) {}

RefMatchFunctor::RefMatchFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) : hRef(ahRef) {}

RemoveQuestAliasFunctor::RemoveQuestAliasFunctor(const BGSRefAlias &arRefAlias) : rRefAlias(arRefAlias) {}

SetTimeLeftFunctor::SetTimeLeftFunctor(float afTime) : fTime(afTime) {}

void SetTimeLeftFunctor::SetTime(float afTime) {
    fTime = afTime;
}

ProcessWeaponStrikeMagicFunctor::ProcessWeaponStrikeMagicFunctor() : pEnchantmentOUT(0), pPoisonOUT(0) {}

SetItemOwnershipFunctor::SetItemOwnershipFunctor(TESForm *apOwner) : pOwner(apOwner) {}

SetItemOriginalReferenceFunctor::SetItemOriginalReferenceFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) : hRef(ahRef) {}
