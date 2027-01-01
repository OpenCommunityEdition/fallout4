#pragma once
#include "game/magic/activeeffect.h"

class Actor;
class EffectItem;
class MagicItem;
namespace ActiveEffectFactory { class AutoAERegistrar; struct CheckTargetArgs; }

class DetectLifeEffect : public ActiveEffect {
public:
    DetectLifeEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs & arArgs);
    virtual void Update(float afSecondsElapsed);
protected:
    virtual bool CheckCustomSkillUseConditions() const;
    static ActiveEffectFactory::AutoAERegistrar Registrar;
};
