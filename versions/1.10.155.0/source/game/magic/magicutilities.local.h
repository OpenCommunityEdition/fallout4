#pragma once
#include "bscore/bscoretypes.h"

class ActiveEffect;
class ActorValueInfo;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

struct CountActorValueEffects {
    CountActorValueEffects(const ActorValueInfo &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
    const ActorValueInfo * pActorValue;  // 0x0
    bool bFound;  // 0x8
};

}  // namespace `anonymous-namespace'
