#include <windows.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/cloakeffect.h"
#include "game/magic/cloakeffect.local.h"
#include "game/magic/magictarget.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> fCloakEffectUpdateInterval("fCloakEffectUpdateInterval:General", 0.5f);

namespace {

ActiveEffectFactory::AutoAERegistrar cloakRegistrar(EffectArchetypes::CLOAK, CloakEffect::Instantiate, 0, 0);

}  // namespace

CloakEffect::CloakEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect),
                         uiNextTargetCheck(0) {}

ActiveEffect *CloakEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new CloakEffect(apCaster, apSpell, apEffect);
}

void CloakEffect::Start() {}

void CloakEffect::Update(float afSecondsElapsed) {
    if (GetTickCount64() >= uiNextTargetCheck)
        FindTargets(afSecondsElapsed);
}

namespace {

CloakEffectCallbackFunctor::CloakEffectCallbackFunctor(EffectItem *apCurr, EffectItem *apCostliest) : pCurr(apCurr),
                                                       pCostliest(apCostliest) {}

void CloakEffectCallbackFunctor::ModifyActiveEffect(ActiveEffect *apEffect) {
    if (apEffect) {
        if (pCurr != pCostliest)
            apEffect->EnableAudioVisuals(false);
        apEffect->Adjust(1.0f, false);
    }
}

}  // namespace
