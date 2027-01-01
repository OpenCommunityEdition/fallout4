#pragma once
#include "game/magic/valuemodifiereffect.h"

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;
class MagicTarget;

class DamageEffect : public ValueModifierEffect {
public:
    DamageEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual void AdjustForPerks(Actor * apCaster, MagicTarget * apTarget);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
};
