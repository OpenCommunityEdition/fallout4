#include <math.h>
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/ai/actorvalue.h"
#include "shared/magic/effectsetting.h"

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

void ValueModifierEffect::Start() {
    if (ShouldModifyOnStart())
        ModifyOnStart();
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
