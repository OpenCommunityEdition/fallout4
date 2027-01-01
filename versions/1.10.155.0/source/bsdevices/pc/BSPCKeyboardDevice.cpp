#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/newoverloads.h"
#include "bsdevices/bsinputdevice.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/pc/bspckeyboarddevice.h"

void BSPCKeyboardDevice::Initialize() {
    ClearInputState();
}

void BSPCKeyboardDevice::Shutdown() {}

void BSPCKeyboardDevice::Poll(float afPollDelta) {
    for (unsigned int uikeyCt = 0; uikeyCt < 256; ++uikeyCt) {
        if (uikeyCt == 9 && (pCurrKeyboardStateA[164] || pCurrKeyboardStateA[165] || pCurrKeyboardStateA[160] || pCurrKeyboardStateA[161]))
            continue;
        bool prev = pPrevKeyboardStateA[uikeyCt];
        if (prev || pCurrKeyboardStateA[uikeyCt] != prev)
            CreateButtonEvent(uikeyCt, afPollDelta, prev, pCurrKeyboardStateA[uikeyCt]);
    }
    ourMemcpy(pPrevKeyboardStateA, pCurrKeyboardStateA, 256);
}

void BSPCKeyboardDevice::ProcessWinPCCharInput(unsigned __int64 awParam, __int64 alParam) {
    BSInputEventQueue::QInstance().AddCharEvent(static_cast<unsigned int>(awParam));
}

void BSPCKeyboardDevice::ClearInputState() {
    memset(pPrevKeyboardStateA, 0, 256);
    memset(pCurrKeyboardStateA, 0, 256);
}
