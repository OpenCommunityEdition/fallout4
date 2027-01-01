#pragma once
#include "game/magic/magictarget.h"

class ActiveEffect;
class EffectItem;

namespace {

struct CloakEffectCallbackFunctor : public MagicTarget::IPostCreationModification {
    CloakEffectCallbackFunctor(EffectItem *, EffectItem *);
    virtual void ModifyActiveEffect(ActiveEffect *);
    EffectItem *pCurr;
    EffectItem *pCostliest;
};

}  // namespace
