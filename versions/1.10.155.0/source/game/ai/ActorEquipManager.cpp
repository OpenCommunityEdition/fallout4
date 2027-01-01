#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actorequipmanager.local.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsequipslot.h"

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

UnequipFormTypeFunctor::UnequipFormTypeFunctor(Actor &arActor, ENUM_FORM_ID aeFormType, bool abMultiple) : rActor(arActor), eFormType(aeFormType), bMultiple(abMultiple) {}
