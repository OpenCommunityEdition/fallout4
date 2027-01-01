#include "bsaudio/bssoundhandle.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsdevices/bsinputevent.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bsmenu/ui.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/jetpackeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/valuemodifiereffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Magic\\JetpackEffect.cpp"

namespace {

ActiveEffectFactory::AutoAERegistrar JetpackRegistrar(EffectArchetypes::JETPACK, JetpackEffect::Instantiate, 0,
    ActiveEffect::CheckTargetActorsOnly);

}  // namespace

JetpackEffect::JetpackEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster, apSpell, apEffect),
                             fVelocityModAccumulated(0.0f), fJetpackActiveTime(0.0f), bJetpackThrustActive(false),
                             JetpackThrustSound(BSSoundHandle::NullHandle) {}

void JetpackEffect::Update(float afSecondsElapsed) {
    bhkCharacterController *pcon = GetTarget() ? GetTarget()->GetCharController() : 0;
    BSInputEventQueue::QInstance().StartInputProcessing(*this);
    if (!pcon)
        return;
    if (pcon->GetState() == hknpCharacterState::HK_CHARACTER_USER_STATE_1) {
        UpdateJetpack(afSecondsElapsed);
        return;
    }
    if (!pcon->GetState() && 0.0f < fJetpackActiveTime) {
        if (bJetpackThrustActive)
            JetpackStop();
        fJetpackActiveTime = 0.0f;
    }
}

ActiveEffect *JetpackEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, BS_FILE, 128);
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

void JetpackEffect::RegisterHandlers() {
    MagicTarget *pMagicTarget = QTarget();
    if (pMagicTarget) {
        Actor *ptargetActor = pMagicTarget->GetTargetAsActor();
        if (ptargetActor && ptargetActor->QIsPlayer())
            UI::QInstance().BSTEventSource<MenuModeChangeEvent>::RegisterSink(this);
    }
}
