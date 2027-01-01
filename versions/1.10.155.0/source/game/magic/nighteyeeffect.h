#pragma once
#include "game/magic/valuemodifiereffect.h"

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;

class NightEyeEffect : public ValueModifierEffect {
public:
    NightEyeEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static void ApplyVisualEffect();
protected:
    virtual void Update(float afSecondsElapsed);
    virtual void Start();
    virtual void Finish();
};
