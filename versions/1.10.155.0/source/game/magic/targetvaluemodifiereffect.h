#pragma once
#include "game/magic/valuemodifiereffect.h"

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;
namespace ActiveEffectFactory { struct CheckTargetArgs; }

class TargetValueModifierEffect : public ValueModifierEffect {
public:
    virtual float GetTargetValue() const = 0;

    TargetValueModifierEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect)
        : ValueModifierEffect(apCaster, apSpell, apEffect) {}

    static ActiveEffect *Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs &arArgs);
    virtual bool GetAllowMultipleCastingSourceStacking() const;
protected:
    virtual void Start();
};

class RallyEffect : public TargetValueModifierEffect {
public:
    RallyEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : TargetValueModifierEffect(apCaster, apSpell, apEffect) {}
    virtual float GetTargetValue() const;
};

class DemoralizeEffect : public TargetValueModifierEffect {
public:
    DemoralizeEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : TargetValueModifierEffect(apCaster, apSpell, apEffect) {}
    virtual float GetTargetValue() const;
};

class TurnUndeadEffect : public DemoralizeEffect {
public:
    TurnUndeadEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : DemoralizeEffect(apCaster, apSpell, apEffect) {}
    static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs &arArgs);
};

class BanishEffect : public DemoralizeEffect {
public:
    BanishEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : DemoralizeEffect(apCaster, apSpell, apEffect) {}
protected:
    virtual void Start();
};

class CalmEffect : public TargetValueModifierEffect {
public:
    CalmEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : TargetValueModifierEffect(apCaster, apSpell, apEffect) {}
    virtual float GetTargetValue() const;
protected:
    virtual void Start();
};

class FrenzyEffect : public TargetValueModifierEffect {
public:
    FrenzyEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : TargetValueModifierEffect(apCaster, apSpell, apEffect) {}
    virtual float GetTargetValue() const;
protected:
    virtual void Start();
    virtual void Finish();
};
