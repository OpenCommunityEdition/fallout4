#pragma once
#include "game/magic/activeeffect.h"

class Actor;
class EffectItem;
class MagicItem;
namespace ActiveEffectFactory { struct CheckTargetArgs; }

class SoulTrapEffect : public ActiveEffect {
public:
    SoulTrapEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {}
    static ActiveEffect *Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs &arArgs);
protected:
    virtual void Update(float);
    virtual void Finish();
private:
    void TrapSoul();
};
