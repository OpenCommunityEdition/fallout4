#pragma once
#include "game/magic/valuemodifiereffect.h"

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;

class DarknessEffect : public ValueModifierEffect {
public:
    DarknessEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    ActiveEffect * Copy();
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
protected:
    void CopyData(ActiveEffect *);
    virtual void Start();
    virtual void Finish();
};
