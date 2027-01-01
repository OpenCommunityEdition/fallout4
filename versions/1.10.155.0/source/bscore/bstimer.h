#pragma once

class BSTimer {
public:
    BSTimer(unsigned int);
    BSTimer();
    void Update();
    void Update(unsigned int auiTime);
    float QDeltaSeconds() const;
    float GetTimeSeconds() const;
    unsigned __int64 QTimeMS() const;
    unsigned __int64 QStartTimeMS() const;
    void ClampAt(unsigned int aiClamp);
    bool QEnabled() const;
    void SetGlobalTimeMultiplier(float afMult, bool abNow);
    static float QGlobalTimeMultiplier();
    static float QGlobalTimeMultiplierTarget();
    static void UpdateGlobalTimeMultiplier();
    void SetUseGlobalTimeMultiplierTarget(bool abValue);
    bool QUseGlobalTimeMultiplierTarget() const;
    float QRealTimeDeltaSeconds() const;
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
