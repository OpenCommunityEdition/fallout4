#pragma once
#include "game/magic/valuemodifiereffect.h"

class ActiveEffect;
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EffectItem;
class MagicItem;

class AccumulatingValueModifierEffect : public ValueModifierEffect {
public:
    AccumulatingValueModifierEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    static ActiveEffect *Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void SetMaximumMagnitude(float afMaximumMagnitude) { fMaximumMagnitude = afMaximumMagnitude; }
    float QMaximumMagnitude() const { return fMaximumMagnitude; }
    void BeginHold();
    virtual void Start();
    virtual void Finish();
protected:
    virtual bool ShouldModifyOnStart() const;
    virtual bool ShouldModifyOnUpdate() const;
    virtual void ModifyOnUpdate(float afSecondsElapsed);
    virtual void ModifyOnFinish(Actor *, Actor *, float);
private:
    float fAccumulatedMagnitude;
    float fMaximumMagnitude;
    float fHoldTimer;
};
