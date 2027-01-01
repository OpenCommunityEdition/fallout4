#pragma once
#include "bscore/bscoretypes.h"
#include "shared/magic/magicitemtraversalfunctor.h"

class EffectItem;
class Projectile;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

struct DestroyHandle {
    BSContainer::ForEachResult operator()(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> >);
};

class ApplyTypedDamageFunctor : public MagicItemTraversalFunctor {
public:
    ApplyTypedDamageFunctor(TESObjectREFR *);
    virtual BSContainer::ForEachResult operator()(EffectItem *);
protected:
    TESObjectREFR * pTarget;  // 0x10
};

}  // namespace `anonymous-namespace'
