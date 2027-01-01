#pragma once

class BSPrecisionTimer {
public:
    BSPrecisionTimer(float afTarget);
    BSPrecisionTimer();
    static void Initialize();
    static __int64 GetTimer();
    static float GetFrequency();
    static float GetFrequencyRecip();
    void Reset(float afTargetTime);
    bool Check() const;
    float ElapsedTime() const;
    float RemainingTime() const;
    void Clear();
    bool IsSet() const;
protected:
    static float fFrequencyMS;
    static float fFrequencyMSRecip;
    __int64 iStartTime;  // 0x0
    __int64 iTargetTime;  // 0x8
};

class BSPrecisionTimeStamp {
public:
    BSPrecisionTimeStamp();
    void Reset();
    float ElapsedTime() const;
protected:
    __int64 iTimeStamp;  // 0x0
};

class PeriodicUpdateTimer : public BSPrecisionTimer {
public:
    PeriodicUpdateTimer();
    void Reset(float afTime);
    bool CheckStop(unsigned int auiCount);
private:
    unsigned int uiUpdateCount;  // 0x10
    bool bStopped;  // 0x14
};
