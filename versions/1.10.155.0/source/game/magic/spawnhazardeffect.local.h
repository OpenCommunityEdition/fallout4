#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/magic/activeeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class ActorCause;
class EffectItem;
class Hazard;
class MagicItem;
template <int T, int U> class BSUntypedPointerHandle;

class SpawnHazardEffect : public ActiveEffect {
public:
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    SpawnHazardEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual ~SpawnHazardEffect();
    virtual void Start();
    virtual void HandleQueuedStart();
    void SpawnHazard();
    virtual void Finish();
private:
    NiPointer<ActorCause> spActorCause;  // 0x98
    BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > hHazard;  // 0xa0
};
