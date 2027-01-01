#include <math.h>
#include "bscore/bstsingleton.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectsetting.h"

namespace {

ActiveEffectFactory::AutoAERegistrar valueModifierRegistrar(EffectArchetypes::VALUE_MODIFIER, ValueModifierEffect::Instantiate, 0,
    ValueModifierEffect::CheckTarget);

}  // namespace

void ValueModifierEffect::OnAdd(MagicTarget *apOriginalTarget) {
    const ActorValueInfo *pWhichActorValue2 = pWhichActorValue;
    EffectSetting *pEffectSetting = QEffectSetting();
    bool bShouldNegateMagnitude = pEffectSetting->ShouldNegateMagnitude(*pWhichActorValue2);
    if (bShouldNegateMagnitude) {
        float fMagnitude2 = GetMagnitude();
        SetMagnitude(-fMagnitude2);
    }
    ActiveEffect::OnAdd(apOriginalTarget);
}

void ValueModifierEffect::ModifyOnStart() {
    float magnitude = GetMagnitude();
    if (!IsFlagSet(0x80) && QTarget()) {
        Actor *actor = QTarget()->GetTargetAsActor();
        if (actor && !(pWhichActorValue->QType() & 0xFFFFFFFD) && pWhichActorValue != &ActorValue::QHEALTH()) {
            if (magnitude <= 0.0f) {
                float fValue = actor->GetActorValue(*pWhichActorValue) + magnitude;
                if (fValue < 0.0f)
                    magnitude -= fValue;
            }
        }
    }
    SetMagnitude(magnitude);
    ModifyActorValue(QTarget() ? QTarget()->GetTargetAsActor() : 0, GetMagnitude(), 0);
    if (QTarget())
        QTarget()->AdjustResistedEffects(*pWhichActorValue);
}

void ValueModifierEffect::Start() {
    if (ShouldModifyOnStart())
        ModifyOnStart();
}

void ValueModifierEffect::ModifyOnUpdate(float afSecondsElapsed) {
    Actor *rsi;
    if (QTarget())
        rsi = QTarget()->GetTargetAsActor();
    else
        rsi = 0;
    ModifyActorValue(rsi, GetMagnitude() * afSecondsElapsed, 0);
}

void ValueModifierEffect::Update(float afSecondsElapsed) {
    if (ShouldModifyOnUpdate())
        ModifyOnUpdate(afSecondsElapsed);
    DoStandardCustomSkillUsage(afSecondsElapsed);
}

float ValueModifierEffect::GetCustomSkillUseMagnitudeMultiplier(float afSecondsElapsed) const {
    if (0.0f != fLastAVDelta) {
        float fMagnitude2 = GetMagnitude();
        float fValue = ShouldModifyOnUpdate() ? fMagnitude2 * afSecondsElapsed : fMagnitude2;
        if (fValue != 0.0f) {
            float fLastAVDelta2 = fLastAVDelta;
            if (fabsf(fLastAVDelta2 / fValue) > 1.0f)
                return 1.0f;
            if (fabsf(fLastAVDelta2 / fValue) < 0.0f)
                return 0.0f;
            return fabsf(fLastAVDelta2 / fValue);
        }
        return 1.0f;
    }
    return 0.0f;
}

Actor *ValueModifierEffect::GetTarget() {
    if (QTarget())
        return QTarget()->GetTargetAsActor();
    return 0;
}

bool ValueModifierEffect::GetAllowMultipleCastingSourceStacking() const {
    return true;
}
