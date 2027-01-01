#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/misc/oldscreeneffectcontrol.h"

OldScreenEffectControl::OldScreenEffectControl() {
    NiPoint2 kZERO = NiPoint2::ZERO;
    fBrightness = 1.0f;
    fVScanState = -1.0f;
    UVOffset = kZERO;
    fVScanRate = 2.0f;
    fBurstAmount = 0.0f;
    fBurstState = 0.0f;
    fBurstFadeRate = 0.0f;
    fShudderScale = 0.0f;
    fShudderLength = 0.0f;
    fVHoldRate = 0.0f;
    fTime = 0.0f;
    bFlickering = false;
    fPulseIntensity = 0.5f;
    fPulseRate = 0.5f;
    fFlickerMinDelay = 5.0f;
    fFlickerMaxDelay = 15.0f;
    fFlickerMinDuration = 0.1f;
    fFlickerMaxDuration = 0.6f;
    fFlickerFrequency = 22.0f;
    fFlickerBrightness = -0.1f;
    fVScanDelayMin = 1.0f;
    fVScanDelayMax = 5.0f;
    bDoScanlines = true;
    fShudderState = -1.0f;
    fVScanDelay = 1.0f;
    fFlickerDelay = 5.0f;
    fVHoldState = 0.0f;
}
