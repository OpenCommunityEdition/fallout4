#pragma once
#include "bscore/bscoretypes.h"

class BSTimer {
public:
    BSTimer(unsigned int);
    BSTimer() { Init(0); }
    void Update() { Update(static_cast<unsigned int>(GetHighPrecisionTickCount())); }
    void Update(unsigned int auiTime);
    float QDeltaSeconds() const { return fDelta; }
    float GetTimeSeconds() const { return uiLastTime * 0.001f; }
    unsigned __int64 QTimeMS() const { return uiLastTime; }
    unsigned __int64 QStartTimeMS() const { return uiFirstTime; }
    void ClampAt(unsigned int aiClamp) { fClamp = aiClamp ? 1000.0f / aiClamp : 0.0f; }
    bool QEnabled() const { return uiDisableCounter == 0; }
    void SetGlobalTimeMultiplier(float afMult, bool abNow);
    static float QGlobalTimeMultiplier() { return fGlobalTimeMultiplier; }
    static float QGlobalTimeMultiplierTarget() { return fGlobalTimeMultiplierTarget; }
    static void UpdateGlobalTimeMultiplier();
    void SetUseGlobalTimeMultiplierTarget(bool abValue) { bUseGlobalTimeMultiplierTarget = abValue; }
    bool QUseGlobalTimeMultiplierTarget() const { return bUseGlobalTimeMultiplierTarget; }
    float QRealTimeDeltaSeconds() const { return fRealTimeDelta; }
    void Enable();
    void Disable();
    unsigned int GetHighPrecisionTickCount() const {
        return static_cast<unsigned int>((GetHighPrecisionTime() - iHighPrecisionInitTime) * 1000 / uiFrequency);
    }

    unsigned __int64 GetHighPrecisionTickCountMicroseconds() const {
        return (GetHighPrecisionTime() - iHighPrecisionInitTime) * 1000000 / uiFrequency;
    }

protected:
    void Init(unsigned int auiTime);
    __int64 GetHighPrecisionTime() const;
    static float fGlobalTimeMultiplier;
    static float fGlobalTimeMultiplierTarget;
    static unsigned __int64 uiFrequency;
    __int64 iHighPrecisionInitTime;
    float fClamp;
    float fClampRemainder;
    float fDelta;
    float fRealTimeDelta;
    unsigned __int64 uiLastTime;
    unsigned __int64 uiFirstTime;
    unsigned __int64 uiDisabledLastTime;
    unsigned __int64 uiDisabledFirstTime;
    unsigned int uiDisableCounter;
    bool bUseGlobalTimeMultiplierTarget;
};
