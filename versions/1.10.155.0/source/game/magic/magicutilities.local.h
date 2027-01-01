#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"

class ActiveEffect;
class ActorValueInfo;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace {

struct CountActorValueEffects {
    CountActorValueEffects(const ActorValueInfo &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &);
    const ActorValueInfo *pActorValue;
    bool bFound;
};

}  // namespace
