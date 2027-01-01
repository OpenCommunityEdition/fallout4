#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

class FinishFrenzyFunctor {
public:
    FinishFrenzyFunctor(Actor *);
    bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &);
private:
    NiPointer<Actor> spTargetActor;  // 0x0
};

}  // namespace `anonymous-namespace'
