#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoremath.h"
#include "bscore/bstevent.h"
#include "game/magic/scripteffect.h"

class ActiveEffect;
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EffectItem;
class MagicItem;
class MenuOpenCloseEvent;
template <class T> class BSTEventSource;

class SlowTimeEffect : public ScriptEffect, public BSTEventSink<MenuOpenCloseEvent> {
public:
    SlowTimeEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual ~SlowTimeEffect();
    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);
    virtual void Update(float afSecondsElapsed);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static const char * GetNoRecastString();
protected:
    virtual void Start();
    virtual void Finish();
private:
    BSSoundHandle ActiveSound;  // 0xb0
    BSTAtomicValue<unsigned int> CurrUpdateStatus;  // 0xb8
    bool ShouldBlockEffect;  // 0xbc
};
