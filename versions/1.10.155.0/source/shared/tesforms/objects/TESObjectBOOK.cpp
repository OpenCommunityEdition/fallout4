#include "shared/ai/actorvalue.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/objects/tesobjectbook.h"

const ActorValueInfo *TESObjectBOOK::GetActorValueToAdvance() const {
    if ((Data.cFlags & OBJ_BOOK::BOOKFLAG_CANTTAKE) != 0)
        return Data.uTeaches.pActorValueToAdvance;
    return 0;
}

SpellItem *TESObjectBOOK::GetSpellTaught() const {
    if ((Data.cFlags & OBJ_BOOK::BOOKFLAG_ADDS_PERK) != 0)
        return reinterpret_cast<SpellItem *>(Data.uTeaches.pActorValueToAdvance);
    return 0;
}

BGSPerk *TESObjectBOOK::GetPerkToAdd() const {
    if ((Data.cFlags &0x10) != 0)
        return reinterpret_cast<BGSPerk *>(Data.uTeaches.pActorValueToAdvance);
    return 0;
}

namespace {

bool CanActorValueBeAdvanced(const ActorValueInfo *apAv) {
    return true;
}

}  // namespace
