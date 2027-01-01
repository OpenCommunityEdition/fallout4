#pragma once
#include "bscore/bscoretypes.h"
#include "game/magic/scripteffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class ActiveEffect;
class Actor;
class BGSExplosion;
class EffectItem;
class Explosion;
class MagicItem;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;
namespace ActiveEffectFactory { struct CheckTargetArgs; }

class FindExplosionFunctor {
public:
    FindExplosionFunctor(BGSExplosion *apExplosionBase, TESObjectREFR *apOwner);
    BSContainer::ForEachResult operator()(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5> > ahExplosion);
    Explosion *QFoundExplosion() const;
private:
    BGSExplosion *pExplosionBase;
    NiPointer<TESObjectREFR> spOwner;
    NiPointer<Explosion> spFoundExplosion;
};

class ScriptedRefEffect : public ScriptEffect {
public:
    ScriptedRefEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    static ActiveEffect *Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs &arArgs);
};
