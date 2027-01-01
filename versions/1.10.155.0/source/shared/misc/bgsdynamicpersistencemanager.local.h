#pragma once
#include "bsmain/bspointerhandle.h"

class Actor;
class TESForm;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

struct QueuedDemote {
    QueuedDemote();
    QueuedDemote(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, TESForm *);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    TESForm * pOwner;  // 0x8
};

}  // namespace `anonymous-namespace'
