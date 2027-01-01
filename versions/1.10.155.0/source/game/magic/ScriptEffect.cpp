#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/ai/combat/explosion.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/scripteffect.h"
#include "game/magic/scripteffect.local.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/world/tesobjectrefr.h"

ScriptEffect::ScriptEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {
    pScript = apEffect->GetScript();
    pEffectLocals = 0;
}

ScriptEffect::~ScriptEffect() {
    ClearTarget();
}

void ScriptEffect::ClearTargetImpl() {
    ScriptLocals *pEffectLocals2 = pEffectLocals;
    delete pEffectLocals2;
    ActiveEffect::ClearTargetImpl();
}

void ScriptEffect::Start() {
    if (pScript && QTarget()) {
        ScriptLocals *pCloneLocals = pScript->CloneLocals();
        pEffectLocals = pCloneLocals;
        pScript->RunScriptEffectStart(QTarget()->GetTargetStatsObject(), pCloneLocals);
    }
}

void ScriptEffect::Update(float afSecondsElapsed) {
    if (pScript && QTarget())
        pScript->RunScriptEffectUpdate(QTarget()->GetTargetStatsObject(), pEffectLocals, afSecondsElapsed);
}

FindExplosionFunctor::FindExplosionFunctor(BGSExplosion *apExplosionBase, TESObjectREFR *apOwner) : pExplosionBase(apExplosionBase),
                                           spOwner(apOwner) {}

Explosion *FindExplosionFunctor::QFoundExplosion() const {
    return spFoundExplosion;
}
