#pragma once
#include "bscore/bstevent.h"
#include "game/magic/dualvaluemodifiereffect.h"

class ActiveEffect;
class Actor;
class ActorValueInfo;
class BGSLoadFormBuffer;
class EffectItem;
class EnchantmentItem;
class MagicCaster;
class MagicItem;
struct ActorInventoryEvent;
template <class T> class BSTEventSource;

class EnhanceWeaponEffect : public DualValueModifierEffect, public BSTEventSink<ActorInventoryEvent> {
public:
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    EnhanceWeaponEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual BSEventNotifyControl ProcessEvent(const ActorInventoryEvent &, BSTEventSource<ActorInventoryEvent> *);
    static bool CheckCast(MagicCaster *, MagicItem *, EffectItem *, unsigned int &);
    virtual float GetSecondaryAVWeight() const;
    virtual const ActorValueInfo * GetAdditionalActorValue() const;
    static const char * GetNoWeaponString();
    static const char * GetWeaponEnchantedString();
private:
    EnchantmentItem * GetAssociatedEnchantment();
    void SetActorValues(const ActorValueInfo * apPrimary, const ActorValueInfo * apSecondary);
    bool SetWeaponEnchantment();
    void ClearWeaponEnchantment();
    const ActorValueInfo * pSecondaryActorValue;  // 0xc0
};
