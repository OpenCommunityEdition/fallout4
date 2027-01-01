#pragma once
#include "game/magic/valuemodifiereffect.h"

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;

class AbsorbEffect : public ValueModifierEffect {
public:
    AbsorbEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    ActiveEffect * Copy();
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
protected:
    virtual void ModifyOnStart();
    virtual void ModifyOnUpdate(float afSecondsElapsed);
    virtual void ModifyOnFinish(Actor * apCaster, Actor * apTarget, float afMagnitude);
};
