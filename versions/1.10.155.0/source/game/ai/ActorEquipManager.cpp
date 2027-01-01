#include "bscore/bsspinlock.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actorequipmanager.local.h"
#include "game/ai/aiprocess.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

namespace {

BSSpinLock EquipLock;

}  // namespace

void ObjectEquipParams::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&uiNumber, 4, 0);
    apSaveGameBuffer->SaveFormID(pEquipSlot, 0);
    apSaveGameBuffer->SaveFormID(pSlotBeingReplaced, 0);
    apSaveGameBuffer->SaveData(&bQueueEquip, 1, 0);
    apSaveGameBuffer->SaveData(&bForceEquip, 1, 0);
    apSaveGameBuffer->SaveData(&bPlayEquipSounds, 1, 0);
    apSaveGameBuffer->SaveData(&bApplyNow, 1, 0);
    apSaveGameBuffer->SaveData(&bExtraWasDeleted, 1, 0);
}

void ObjectEquipParams::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&uiNumber, 4);
    apLoadGameBuffer->LoadFormID(pEquipSlot);
    apLoadGameBuffer->LoadFormID(pSlotBeingReplaced);
    apLoadGameBuffer->LoadData(&bQueueEquip, 1);
    apLoadGameBuffer->LoadData(&bForceEquip, 1);
    apLoadGameBuffer->LoadData(&bPlayEquipSounds, 1);
    apLoadGameBuffer->LoadData(&bApplyNow, 1);
    apLoadGameBuffer->LoadData(&bExtraWasDeleted, 1);
}

void ObjectEquipParams::Revert(BGSLoadFormBuffer *apLoadFormBuffer) {
    uiNumber = 1;
    bQueueEquip = false;
    bForceEquip = false;
    bPlayEquipSounds = true;
    bApplyNow = false;
    pEquipSlot = 0;
    pSlotBeingReplaced = 0;
    bExtraWasDeleted = false;
}

MagicEquipParams::MagicEquipParams(const BGSEquipSlot *apEquipSlot) : pEquipSlot(apEquipSlot), bQueueEquip(false), bForceEquip(false) {}

bool ActorEquipManager::EquipSpell(Actor *apActor, SpellItem *apSpell, MagicSystem::CastingSource apSlot) {
    if (apActor && apSpell)
        return EquipSpell(apActor, apSpell, apActor->GetMagicEquipSlot(apSlot));
    return true;
}

void ActorEquipManager::UnequipSpell(Actor *apActor, SpellItem *apSpell, MagicSystem::CastingSource apSlot) {
    if (apActor && apSpell)
        UnequipSpell(apActor, apSpell, apActor->GetMagicEquipSlot(apSlot));
}

void ActorEquipManager::UnequipItem(Actor *apActor, const EquippedItem &arEquippedItem, bool abQueueEquip) {
    if (apActor) {
        if (arEquippedItem.QItem().QObject()->GetFormTypeAsChar() == 25)
            UnequipSpell(apActor, static_cast<SpellItem *>(arEquippedItem.QItem().QObject()), arEquippedItem.QEquipSlot());
        else
            UnequipObject(apActor, arEquippedItem.QItem(), 0xFFFFFFFF, arEquippedItem.QEquipSlot(), 0xFFFFFFFF, abQueueEquip, true, false,
                false, 0);
    }
}

UnequipFormTypeFunctor::UnequipFormTypeFunctor(Actor &arActor, ENUM_FORM_ID aeFormType, bool abMultiple) : rActor(arActor),
                                               eFormType(aeFormType), bMultiple(abMultiple) {}
