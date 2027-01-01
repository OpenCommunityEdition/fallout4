#pragma once
#include "bsmain/bspointerhandle.h"

class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

struct InitParams {
    InitParams(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, bool);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurnitureRef;  // 0x0
    bool Sleeping;  // 0x4
};

}  // namespace `anonymous-namespace'

namespace nsSleepWaitMenu {

enum SWF_CODE_FUNCS {
    SCF_ACCEPT_BUTTON_PRESS,
    SCF_CANCEL_BUTTON_PRESS,
};

}  // namespace nsSleepWaitMenu
