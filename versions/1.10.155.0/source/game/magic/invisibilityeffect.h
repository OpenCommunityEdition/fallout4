#pragma once
#include "game/magic/valuemodifiereffect.h"

class ActiveEffect;
class Actor;
class BGSLoadFormBuffer;
class EffectItem;
class MagicItem;

class InvisibilityEffect : public ValueModifierEffect {
public:
    InvisibilityEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    ActiveEffect * Copy();
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void CopyData(ActiveEffect *);
    virtual void Update(float afSecondsElapsed);
    virtual void Start();
    virtual void Finish();
};
