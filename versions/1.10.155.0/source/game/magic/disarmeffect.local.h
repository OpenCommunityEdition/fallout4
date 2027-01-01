#pragma once
#include "game/magic/staggereffect.h"

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;
namespace ActiveEffectFactory { struct CheckTargetArgs; }

class DisarmEffect : public StaggerEffect {
public:
    DisarmEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs & arArgs);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
protected:
    virtual void Start();
    virtual void Update(float);
};
