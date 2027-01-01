#pragma once
#include "game/magic/magictarget.h"

class ActiveEffect;
class EffectItem;

namespace `anonymous-namespace' {

struct CloakEffectCallbackFunctor : public MagicTarget::IPostCreationModification {
    CloakEffectCallbackFunctor(EffectItem *, EffectItem *);
    virtual void ModifyActiveEffect(ActiveEffect *);
    EffectItem * pCurr;  // 0x8
    EffectItem * pCostliest;  // 0x10
};

}  // namespace `anonymous-namespace'
