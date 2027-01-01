#pragma once
#include "game/magic/activeeffect.h"

class Actor;
class EffectItem;
class MagicItem;

class CommandSummonedEffect : public ActiveEffect {
public:
    CommandSummonedEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
protected:
    virtual void Start();
};
