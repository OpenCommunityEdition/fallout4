#include "bscore/bstevent.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/objects/tesobjectbook.h"
#include "shared/tesforms/objects/tesobjectbook.local.h"

namespace BooksRead { namespace { BSTEventSource<Event> &QEventSource(); } }

BaseFormComponent *GetComponentsBOOK(TESForm *apForm, unsigned int auiType) {
    if (auiType == 0x4D494546 && apForm)
        return &apForm[11];
    return 0;
}

namespace BooksRead {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace BooksRead

bool OLD_DATA::IsFlagSet(OBJ_BOOK::Flag aeFlag) const {
    return (cFlags & (1 << aeFlag)) != 0;
}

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
    if ((Data.cFlags & 0x10) != 0)
        return reinterpret_cast<BGSPerk *>(Data.uTeaches.pActorValueToAdvance);
    return 0;
}

namespace {

bool CanActorValueBeAdvanced(const ActorValueInfo *apAv) {
    return true;
}

}  // namespace
