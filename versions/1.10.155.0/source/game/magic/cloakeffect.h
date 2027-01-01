#pragma once
#include "game/magic/activeeffect.h"

class Actor;
class EffectItem;
class MagicItem;

class CloakEffect : public ActiveEffect {
public:
    CloakEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
protected:
    virtual void Start();
    virtual void Update(float afSecondsElapsed);
    void FindTargets(float afSecondsElapsed);
private:
    unsigned __int64 uiNextTargetCheck;  // 0x98
};
