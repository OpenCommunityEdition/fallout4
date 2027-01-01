#include <math.h>
#include "bscore/bsrandom.h"
#include "bscore/bstimer.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/misc/oldscreeneffectcontrol.h"

namespace BSNoise1D { float Noise(float afX); }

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

void OldScreenEffectControl::Update() {
    float fseconds = appTimer.QRealTimeDeltaSeconds();
    fTime += fseconds;
    if (fBurstState > 0.0f)
        fBurstState -= fseconds * fBurstFadeRate;
    if (fBurstState < 0.0f)
        fBurstState = 0.0f;
    if (fVScanDelay <= 0.0f) {
        fVScanDelay = BSRandom::Float(fVScanDelayMin, fVScanDelayMax);
        fVScanState = -0.5f;
    }
    if (fVScanState >= -0.5f) {
        fVScanState += fseconds * fVScanRate;
        if (fVScanState > 1.5f)
            fVScanState = -1.0f;
    } else {
        fVScanDelay -= fseconds;
    }
    fFlickerDelay -= fseconds;
    if (fFlickerDelay <= 0.0f) {
        bFlickering = !bFlickering;
        fFlickerDelay = bFlickering ? BSRandom::Float(fFlickerMinDuration, fFlickerMaxDuration) : BSRandom::Float(fFlickerMinDelay,
            fFlickerMaxDelay);
        if (!bFlickering && BSRandom::Float0To1() < 0.15f)
            TriggerBurst(0.25f, 2.0f);
    }
    if (fShudderState >= 0.0f)
        fShudderState += fseconds * 64.0f;
    if (fShudderState >= fShudderLength)
        fShudderState = -1.0f;
    if (fVHoldState > 0.0f) {
        fVHoldState -= fseconds * fVHoldRate;
        if (fVHoldState <= 0.0f) {
            fShudderState = 0.0f;
            fShudderScale = 0.2f;
            fShudderLength = 16.0f;
            fVHoldState = 0.0f;
        }
    }
    fBurstAmount = fBurstState * 4.0f;
    float fVHold = fmodf(fVHoldState, 1.0f);
    if (fShudderState >= 0.0f)
        fVHold -= sinf(fShudderState) * (fShudderLength - fShudderState) / fShudderLength * fShudderScale;
    NiPoint2 offset(0.0f, fVHold);
    UVOffset = offset;
    fBrightness = 1.0f + BSNoise1D::Noise(fPulseRate * fTime) * fPulseIntensity;
    if (bFlickering)
        fBrightness += BSNoise1D::Noise(fFlickerFrequency * fTime) + fFlickerBrightness;
}
