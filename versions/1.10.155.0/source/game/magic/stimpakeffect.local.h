#pragma once
#include "game/magic/dualvaluemodifiereffect.h"

class ActiveEffect;
class Actor;
class ActorValueInfo;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EffectItem;
class MagicItem;
namespace ActiveEffectFactory { class AutoAERegistrar; }

class StimpakEffect : public DualValueModifierEffect {
public:
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual const ActorValueInfo * GetAdditionalActorValue() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    StimpakEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual void Start();
    virtual void Finish();
    virtual void ModifyActorValue(Actor * apActor, float afModifier, const ActorValueInfo * apOverrideActorValue);
public:
    static ActiveEffectFactory::AutoAERegistrar stimpakRegistrar;
protected:
    bool EssentialTeammate;  // 0xb8
};
