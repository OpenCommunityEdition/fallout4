#pragma once
#include "game/magic/activeeffect.h"

class Actor;
class EffectItem;
class MagicItem;
namespace ActiveEffectFactory { struct CheckTargetArgs; }

class StaggerEffect : public ActiveEffect {
public:
    StaggerEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs & arArgs);
protected:
    virtual void Start();
};
