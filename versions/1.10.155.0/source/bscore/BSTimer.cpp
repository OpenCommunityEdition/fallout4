#include "bscore/bstimer.h"

BSTimer appTimer;

void BSTimer::SetGlobalTimeMultiplier(float afMult, bool abNow) {
    if (bUseGlobalTimeMultiplierTarget) {
        fGlobalTimeMultiplierTarget = afMult;
        if (abNow) {
            float current = fGlobalTimeMultiplier;
            fDelta = (current > 0.0f ? afMult / current : 0.0f) * fDelta;
            fGlobalTimeMultiplier = fGlobalTimeMultiplierTarget;
        }
    } else {
        fGlobalTimeMultiplierTarget = afMult;
        float fValue = fGlobalTimeMultiplier;
        if (afMult != fValue) {
            fDelta /= fValue;
            fGlobalTimeMultiplier = afMult;
            fDelta = afMult * fDelta;
        }
    }
}

void BSTimer::UpdateGlobalTimeMultiplier() {
    float fmultChange = fGlobalTimeMultiplier;
    float target = fGlobalTimeMultiplierTarget;
    if (fmultChange != target) {
        float scaledStep = fmultChange * 0.02f;
        float step;
        if (scaledStep < 0.02f)
            step = 0.02f;
        else
            step = scaledStep;
        if (fmultChange < target) {
            fmultChange += step;
            if (fmultChange < target)
                fGlobalTimeMultiplier = fmultChange;
            else
                fGlobalTimeMultiplier = target;
        } else {
            fmultChange -= step;
            if (fmultChange > target)
                fGlobalTimeMultiplier = fmultChange;
            else
                fGlobalTimeMultiplier = target;
        }
    }
}

void BSTimer::Update(unsigned int auiTime) {
    unsigned __int64 uiscaleTime = auiTime - uiFirstTime;
    if (QEnabled()) {
        if (fClamp != 0.0f) {
            float fTime = fClamp + fClampRemainder;
            unsigned int uiMS = static_cast<__int64>(fTime);
            fDelta = fClamp * 0.001f;
            fClampRemainder = fTime - uiMS;
            uiscaleTime = uiLastTime + uiMS;
        } else {
            unsigned __int64 uidelta = uiscaleTime - uiLastTime;
            if (uidelta > 166) {
                uidelta = 166;
            } else if (uidelta < 8)
                uidelta = 8;
            fDelta = uidelta * 0.001f;
        }
        uiLastTime = uiscaleTime;
        fRealTimeDelta = fDelta;
        fDelta *= fGlobalTimeMultiplier;
    } else {
        fDelta = 0.0f;
        fRealTimeDelta = 0.0f;
    }
}

void BSTimer::Enable() {
    if (uiDisableCounter) {
        --uiDisableCounter;
        if (!uiDisableCounter) {
            unsigned int ticks = GetHighPrecisionTickCount();
            uiLastTime = ticks - uiDisabledLastTime;
            uiFirstTime = ticks - uiDisabledFirstTime;
        }
    }
}

void BSTimer::Disable() {
    unsigned int count = uiDisableCounter;
    uiDisableCounter = count + 1;
    if (!count) {
        unsigned int ms = static_cast<unsigned __int64>(GetHighPrecisionTickCount());
        uiDisabledLastTime = ms - uiLastTime;
        uiDisabledFirstTime = ms - uiFirstTime;
    }
}
