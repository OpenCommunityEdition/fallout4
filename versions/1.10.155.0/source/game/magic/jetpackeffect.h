#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstevent.h"
#include "bsdevices/bsinputevent.h"
#include "game/magic/valuemodifiereffect.h"

class ActiveEffect;
class Actor;
class BGSLoadFormBuffer;
class ButtonEvent;
class EffectItem;
class InputEvent;
class MagicItem;
class MenuModeChangeEvent;
template <class T> class BSTEventSource;

class JetpackEffect : public ValueModifierEffect, public BSInputEventSingleUser, public BSTEventSink<MenuModeChangeEvent> {
public:
    JetpackEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    ActiveEffect * Copy();
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual BSEventNotifyControl ProcessEvent(const MenuModeChangeEvent &, BSTEventSource<MenuModeChangeEvent> *);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    void JetpackStart();
    void JetpackStop();
protected:
    void CopyData(ActiveEffect *);
    virtual void Update(float afSecondsElapsed);
    virtual void Start();
    virtual void Finish();
private:
    float GetNormalizedActorValue();
    void RegisterHandlers();
    void UnregisterHandlers();
    void UpdateJetpack(float & afTimeDelta);
    float fVelocityModAccumulated;  // 0xd0
    float fJetpackActiveTime;  // 0xd4
    bool bJetpackThrustActive;  // 0xd8
    BSSoundHandle JetpackThrustSound;  // 0xdc
};
