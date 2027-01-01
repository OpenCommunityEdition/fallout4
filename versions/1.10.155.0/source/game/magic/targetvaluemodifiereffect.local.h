#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

class FinishFrenzyFunctor {
public:
    FinishFrenzyFunctor(Actor *);
    bool operator()(const BSPointerHandle<Actor> &);
private:
    NiPointer<Actor> spTargetActor;
};

}  // namespace
