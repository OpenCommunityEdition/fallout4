#pragma once

class BSTimer {
public:
    BSTimer(unsigned int);
    BSTimer();
    void Update();
    void Update(unsigned int auiTime);
    float QDeltaSeconds() const { return fDelta; }
    float GetTimeSeconds() const;
    unsigned __int64 QTimeMS() const { return uiLastTime; }
    unsigned __int64 QStartTimeMS() const;
    void ClampAt(unsigned int aiClamp);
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
    unsigned int GetHighPrecisionTickCount() const;
    unsigned __int64 GetHighPrecisionTickCountMicroseconds() const;
protected:
    void Init(unsigned int auiTime);
    __int64 GetHighPrecisionTime() const;
    static float fGlobalTimeMultiplier;
    static float fGlobalTimeMultiplierTarget;
    static unsigned __int64 uiFrequency;
    __int64 iHighPrecisionInitTime;  // 0x0
    float fClamp;  // 0x8
    float fClampRemainder;  // 0xc
    float fDelta;  // 0x10
    float fRealTimeDelta;  // 0x14
    unsigned __int64 uiLastTime;  // 0x18
    unsigned __int64 uiFirstTime;  // 0x20
    unsigned __int64 uiDisabledLastTime;  // 0x28
    unsigned __int64 uiDisabledFirstTime;  // 0x30
    unsigned int uiDisableCounter;  // 0x38
    bool bUseGlobalTimeMultiplierTarget;  // 0x3c
};
