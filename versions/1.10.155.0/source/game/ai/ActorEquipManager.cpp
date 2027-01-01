#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actorequipmanager.local.h"
#include "game/ai/aiprocess.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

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
