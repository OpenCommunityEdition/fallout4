#pragma once
#include "bsmain/bspointerhandlemanager.h"

template <int T, int U> class BSUntypedPointerHandle;

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
public:
    static void KillSDM();
protected:
    static void WarnForUndestroyedHandles();
};
