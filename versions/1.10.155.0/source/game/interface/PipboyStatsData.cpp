#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboystatsdata.h"
#include "game/magic/activeeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace ActorItemEquipped { void UnregisterSink(BSTEventSink<ActorItemEquipped::Event> *apSink); }
namespace BGSInventoryItemEvent { void UnregisterSink(BSTEventSink<BGSInventoryItemEvent::Event> *apSink); }
namespace PlayerActiveEffectChanged { void UnregisterSink(BSTEventSink<PlayerActiveEffectChanged::Event> *apSink); }

namespace nsPipboyStatsData {

PipboyInventoryData::ITEM_ICON_ID GetEffectIconID(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect) {
    if (arspEffect) {
        MagicItem *pSpell = arspEffect->QSpell();
        if (pSpell && pSpell->GetSpellType() == MagicSystem::ADDICTION)
            return PipboyInventoryData::GetItemIconID(arspEffect->QDisplacementSpell(), 0);
        return PipboyInventoryData::GetItemIconID(pSpell, 0);
    }
    return PipboyInventoryData::II_NONE;
}

}  // namespace nsPipboyStatsData

void PipboyStatsData::DoClearSink() {
    BSTEventSink<ConditionBoyEvent> *sinkB = this ? this : 0;
    if (&BSTGlobalEvent::EventSource<ConditionBoyEvent>::QInstance())
        BSTGlobalEvent::EventSource<ConditionBoyEvent>::QInstance().UnregisterSink(sinkB);
    if (pPlayer) {
        pPlayer->BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::UnregisterSink(this ? this : 0);
        pPlayer->UnregisterInventoryEventSink(this ? this : 0);
    }
    PlayerActiveEffectChanged::UnregisterSink(this ? this : 0);
    ActorItemEquipped::UnregisterSink(this ? this : 0);
    BGSInventoryItemEvent::UnregisterSink(this ? this : 0);
}

void PipboyStatsData::UpdateEntry(const ActorValueInfo &arActorValue) {
    const BSFixedString &key = GetKeyByActorValue(arActorValue);
    if (operator!=(key, DefaultConditionKeySC)) {
        float fValue = pPlayer->GetActorValue(arActorValue);
        PipboyPrimitiveValue<float> *member = rPlayerStatsObject.GetMember<PipboyPrimitiveValue<float>>(key);
        *member = fValue;
    }
}

PipboyStatsData::PopulateActiveEffectsFunctor::PopulateActiveEffectsFunctor(PipboyStatsData &arStatsData) : rStatsData(arStatsData) {}

BSEventNotifyControl PipboyStatsData::ProcessEvent(const ActorValueEvents::ActorValueChangedEvent &arActorValueChangedEvent,
                                                   BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *apTEventSource) {
    LockDataGroup();
    UpdateEntry(arActorValueChangedEvent.rActorValue);
    UnlockDataGroup();
    return Continue;
}
