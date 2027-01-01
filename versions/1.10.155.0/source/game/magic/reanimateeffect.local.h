#pragma once
#include "game/magic/commandeffect.h"

class ActiveEffect;
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EffectItem;
class MagicItem;
namespace ActiveEffectFactory { struct CheckTargetArgs; }

class ReanimateEffect : public CommandEffect {
public:
    ReanimateEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect, bool abPermanent);
    virtual void Update(float afSecondsElapsed);
    static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs & arArgs);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static ActiveEffect * InstantiatePermanent(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual bool ShouldDispelOnDeath() const;
protected:
    virtual void Start();
    virtual void Finish();
private:
    bool bGettingUp;  // 0xa0
    bool bPermanent;  // 0xa1
};
