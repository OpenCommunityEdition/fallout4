#pragma once
#include "bsmain/bspointerhandle.h"

class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

struct InitParams {
    InitParams(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, bool);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurnitureRef;
    bool Sleeping;
};

}  // namespace

namespace nsSleepWaitMenu {

enum SWF_CODE_FUNCS {
    SCF_ACCEPT_BUTTON_PRESS,
    SCF_CANCEL_BUTTON_PRESS,
};

}  // namespace nsSleepWaitMenu
