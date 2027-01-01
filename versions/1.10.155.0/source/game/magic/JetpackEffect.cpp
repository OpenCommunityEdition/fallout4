#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmenu/ui.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/jetpackeffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

ActiveEffect *JetpackEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new JetpackEffect(apCaster, apSpell, apEffect);
}

void JetpackEffect::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    ActiveEffect::Revert(apLoadGameBuffer);
    Finish();
}

BSEventNotifyControl JetpackEffect::ProcessEvent(const MenuModeChangeEvent &arMenuModeChangeEvent,
                                                 BSTEventSource<MenuModeChangeEvent> *apTEventSource) {
    if (arMenuModeChangeEvent.QEnteringMenuMode() && bJetpackThrustActive)
        JetpackStop();
    return Continue;
}
