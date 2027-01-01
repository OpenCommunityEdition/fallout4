#pragma once
#include "game/magic/activeeffect.h"

class Actor;
class EffectItem;
class MagicItem;

class EtherealizationEffect : public ActiveEffect {
public:
    EtherealizationEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
protected:
    virtual void Update(float afSecondsElapsed);
    virtual void Start();
    virtual void Finish();
};
