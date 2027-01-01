#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsdevices/bsinputevent.h"
#include "bsdevices/pc/bspckeyboarddevice.h"

void BSPCKeyboardDevice::Initialize() {
    ClearInputState();
}

void BSPCKeyboardDevice::Shutdown() {}

void BSPCKeyboardDevice::ProcessWinPCCharInput(unsigned __int64 awParam, __int64 alParam) {
    BSInputEventQueue::QInstance().AddCharEvent(static_cast<unsigned int>(awParam));
}

void BSPCKeyboardDevice::ClearInputState() {
    memset(pPrevKeyboardStateA, 0, 256);
    memset(pCurrKeyboardStateA, 0, 256);
}
