#include <math.h>
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxobject.h"
#include "scaleform/gfx/gfx_player.h"

typedef Scaleform::GFx::Value::DisplayInfo GFxDisplayInfo;

BSGFxDisplayObject::BSGFxDisplayObject() : pParentDisplayObject(0) {}

BSGFxDisplayObject::~BSGFxDisplayObject() {
    if (pParentDisplayObject)
        pParentDisplayObject->RemoveChild(*this);
}

bool CloseToFloatDouble(float afA, double adB) {
    return fabsf(afA - static_cast<float>(adB)) <= 0.0001f;
}

void BSGFxDisplayObjectScopedUpdate::SetX(float x) {
    float stored = BeginningDisplayInfo.GetX();
    float difference = x - stored;
    float magnitude = fabsf(difference);
    if (magnitude > 0.0001f)
        DisplayInfoUpdate.SetX(x);
}

void BSGFxDisplayObjectScopedUpdate::SetY(float y) {
    float stored = BeginningDisplayInfo.GetY();
    float difference = y - stored;
    float magnitude = fabsf(difference);
    if (magnitude > 0.0001f)
        DisplayInfoUpdate.SetY(y);
}

void BSGFxDisplayObjectScopedUpdate::SetVisible(bool visible) {
    if (visible != BeginningDisplayInfo.GetVisible())
        DisplayInfoUpdate.SetVisible(visible);
}

float BSGFxDisplayObjectScopedUpdate::ModifyX(float fDelta) {
    BSASSERT(487, IsOkayToSetDisplayInfoValue(GFxDisplayInfo::V_x), "");
    const float newX = static_cast<float>(BeginningDisplayInfo.GetX()) + fDelta;
    SetX(newX);
    return newX;
}

float BSGFxDisplayObjectScopedUpdate::ModifyY(float fDelta) {
    BSASSERT(495, IsOkayToSetDisplayInfoValue(GFxDisplayInfo::V_y), "");
    const float newY = static_cast<float>(BeginningDisplayInfo.GetY()) + fDelta;
    SetY(newY);
    return newY;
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
