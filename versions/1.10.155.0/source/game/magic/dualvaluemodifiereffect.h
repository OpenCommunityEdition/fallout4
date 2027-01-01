#pragma once
#include "game/magic/valuemodifiereffect.h"

class ActiveEffect;
class Actor;
class ActorValueInfo;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EffectItem;
class MagicItem;
class MagicTarget;

class DualValueModifierEffect : public ValueModifierEffect {
public:
    virtual const ActorValueInfo * GetAdditionalActorValue() const;
    virtual float GetSecondaryAVWeight() const;
    DualValueModifierEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual void AdjustForPerks(Actor * apCaster, MagicTarget * apTarget);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    float GetSecondaryMagnitude() const;
    virtual bool IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();
protected:
    virtual void ModifyActorValue(Actor * apActor, float afModifier, const ActorValueInfo * apOverrideActorValue);
    const ActorValueInfo * pSecondaryActorValue;  // 0xa8
    float fSecondaryAVWeight;  // 0xb0
};
