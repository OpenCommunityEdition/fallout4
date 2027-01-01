#include "bscore/bstevent.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/interface/pipboystatsdata.h"
#include "game/magic/activeeffect.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

PipboyStatsData::PopulateActiveEffectsFunctor::PopulateActiveEffectsFunctor(PipboyStatsData &arStatsData) : rStatsData(arStatsData) {}

BSEventNotifyControl PipboyStatsData::ProcessEvent(const ActorValueEvents::ActorValueChangedEvent &arActorValueChangedEvent,
                                                   BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *apTEventSource) {
    LockDataGroup();
    UpdateEntry(arActorValueChangedEvent.rActorValue);
    UnlockDataGroup();
    return Continue;
}
