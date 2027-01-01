#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/magic/activeeffect.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EffectItem;
class MagicItem;
class MagicTarget;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class CommandEffect : public ActiveEffect {
public:
    CommandEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual ~CommandEffect();
    virtual void ClearTargetImpl();
    virtual void OnAdd(MagicTarget * apOriginalTarget);
    virtual TESObjectREFR * GetVisualsTarget() const;
    virtual void Update(float);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QCommandedActor() const;
protected:
    virtual void Start();
    virtual void Finish();
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCommandedActor;  // 0x98
};
