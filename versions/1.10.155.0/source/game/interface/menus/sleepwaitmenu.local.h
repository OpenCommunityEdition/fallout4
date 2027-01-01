#pragma once
#include "bsmain/bspointerhandle.h"

class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

struct InitParams {
    InitParams(BSPointerHandle<TESObjectREFR>, bool);
    BSPointerHandle<TESObjectREFR> hFurnitureRef;
    bool Sleeping;
};

}  // namespace

namespace nsSleepWaitMenu {

enum SWF_CODE_FUNCS {
    SCF_ACCEPT_BUTTON_PRESS,
    SCF_CANCEL_BUTTON_PRESS,
};

}  // namespace nsSleepWaitMenu
