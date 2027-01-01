#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/cloakeffect.h"
#include "game/magic/cloakeffect.local.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

SettingT<INISettingCollection> fCloakEffectUpdateInterval("fCloakEffectUpdateInterval:General", 0.5f);

CloakEffect::CloakEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect),
                         uiNextTargetCheck(0) {}

void CloakEffect::Start() {}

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
