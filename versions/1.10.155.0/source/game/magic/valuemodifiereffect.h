#pragma once
#include "game/magic/activeeffect.h"

class Actor;
class ActorValueInfo;
class EffectItem;
class MagicItem;
class MagicTarget;
namespace ActiveEffectFactory { struct CheckTargetArgs; }

class ValueModifierEffect : public ActiveEffect {
protected:
    virtual bool ShouldModifyOnStart() const;
    virtual void ModifyOnStart();
    virtual bool ShouldModifyOnUpdate() const;
    virtual void ModifyOnUpdate(float afSecondsElapsed);
    virtual bool ShouldModifyOnFinish() const;
    virtual void ModifyOnFinish(Actor * apCaster, Actor * apTarget, float afMagnitude);
    virtual void ModifyActorValue(Actor * apActor, float afModifier, const ActorValueInfo * apOverrideActorValue);
public:
    ValueModifierEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect, const ActorValueInfo & arActorValue);
    ValueModifierEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual void ClearTargetImpl();
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs & arArgs);
    const ActorValueInfo & QActorValue() const { return *pWhichActorValue; }
    virtual bool IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();
    virtual void OnAdd(MagicTarget * apOriginalTarget);
    bool IsZeroDurationException() const;
    virtual bool GetAllowMultipleCastingSourceStacking() const;
protected:
    Actor * GetTarget();
    virtual void Start();
    virtual void Update(float afSecondsElapsed);
    virtual void Finish();
    virtual bool CheckCustomSkillUseConditions() const;
    virtual float GetCustomSkillUseMagnitudeMultiplier(float afSecondsElapsed) const;
    float CheckAdjustNoNegativeMagnitude(float afMagnitude, Actor * apTarget);
    void SetActorValue(const ActorValueInfo * apActorValue) { pWhichActorValue = apActorValue; }
private:
    const ActorValueInfo * pWhichActorValue;  // 0x98
    float fLastAVDelta;  // 0xa0
};
