#include <math.h>
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxobject.h"
#include "scaleform/gfx/gfx_player.h"

BSGFxDisplayObject::BSGFxDisplayObject() : pParentDisplayObject(0) {}

bool CloseToFloatDouble(float afA, double adB) {
    return fabsf(afA - static_cast<float>(adB)) <= 0.0001f;
}

bool BSGFxDisplayObject::GotoAndPlay(const char *frame) {
    return pObjectInterface->GotoAndPlay(const_cast<char *>(mValue.pString), frame, false);
}

bool BSGFxDisplayObject::GotoAndPlayI(unsigned int frame) {
    return pObjectInterface->GotoAndPlay(const_cast<char *>(mValue.pString), frame, false);
}

bool BSGFxDisplayObject::GotoAndStop(const char *frame) {
    return pObjectInterface->GotoAndPlay(const_cast<char *>(mValue.pString), frame, true);
}

bool BSGFxDisplayObject::GotoAndStopI(unsigned int frame) {
    return pObjectInterface->GotoAndPlay(const_cast<char *>(mValue.pString), frame, true);
}
